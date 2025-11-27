/* -------------------------------------------------------------------------- *
 *                     OpenSim:  SimulationUtilities.cpp                      *
 * -------------------------------------------------------------------------- *
 * The OpenSim API is a toolkit for musculoskeletal modeling and simulation.  *
 * See http://opensim.stanford.edu and the NOTICE file for more information.  *
 * OpenSim is developed at Stanford University and supported by the US        *
 * National Institutes of Health (U54 GM072970, R24 HD065690) and by DARPA    *
 * through the Warrior Web program.                                           *
 *                                                                            *
 * Copyright (c) 2005-2018 Stanford University and the Authors                *
 * Author(s): OpenSim Team                                                    *
 *                                                                            *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may    *
 * not use this file except in compliance with the License. You may obtain a  *
 * copy of the License at http://www.apache.org/licenses/LICENSE-2.0.         *
 *                                                                            *
 * Unless required by applicable law or agreed to in writing, software        *
 * distributed under the License is distributed on an "AS IS" BASIS,          *
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   *
 * See the License for the specific language governing permissions and        *
 * limitations under the License.                                             *
 * -------------------------------------------------------------------------- */

#include "SimulationUtilities.h"

#include <OpenSim/Common/CommonUtilities.h>
#include <OpenSim/Common/GCVSplineSet.h>
#include <OpenSim/Common/Logger.h>
#include <OpenSim/Common/TableUtilities.h>
#include <OpenSim/Simulation/Manager/Manager.h>
#include <OpenSim/Simulation/Model/Model.h>
#include <OpenSim/Simulation/SimbodyEngine/CoordinateCouplerConstraint.h>

#include <simbody/internal/Visualizer_InputListener.h>

#include <regex>

using namespace OpenSim;

namespace
{
    /// Calculate the requested outputs using the model in the problem and the
    /// provided states and controls tables.
    /// The controls table is used to set the model's controls vector.
    /// We assume the states and controls tables contain the same time points.
    /// The output paths can be regular expressions. For example,
    /// ".*activation" gives the activation of all muscles.
    ///
    /// The output paths must correspond to outputs that match the type provided in
    /// the template argument, otherwise they are not included in the report.
    ///
    /// Controls missing from the controls table are given a value of 0.
    ///
    /// If you analysis depends on the values of discrete variables in the state,
    /// you may provide those values via the optional argument
    /// "discreteVariablesTable". This table should contain column labels with the
    /// following format: <path_to_component>/<discrete_var_name>. For example,
    /// "/forceset/muscle/implicitderiv_normalized_tendon_force".
    ///
    /// @note The provided trajectory is not modified to satisfy kinematic
    /// constraints, but SimTK::Motions in the Model (e.g., PositionMotion) are
    /// applied. Therefore, this function expects that you've provided a trajectory
    /// that already satisfies kinematic constraints. If your provided trajectory
    /// does not satisfy kinematic constraints, many outputs will be incorrect.
    /// For example, in a model with a patella whose location is determined by a
    /// CoordinateCouplerConstraint, the length of a muscle that crosses the patella
    /// will be incorrect.
    /// @ingroup simulationutil
    template <typename T>
    TimeSeriesTable_<T> analyze(Model model, const TimeSeriesTable& statesTable,
        const TimeSeriesTable& controlsTable,
        const std::vector<std::string>& outputPaths,
        const TimeSeriesTable& discreteVariablesTable = {}) {

        // Initialize the system so we can access the outputs.
        model.initSystem();

        // Create the reporter object to which we'll add the output data to create
        // the report.
        auto* reporter = new TableReporter_<T>();

        // Convenience function for populating the reporter.
        auto populateReporter = [](const std::vector<std::string>& outputPaths,
            const AbstractOutput& output, TableReporter_<T>* reporter) {
                auto thisOutputPath = output.getPathName();
                for (const auto& outputPathArg : outputPaths) {
                    if (std::regex_match(
                        thisOutputPath, std::regex(outputPathArg))) {
                        // Make sure the output type agrees with the template.
                        if (dynamic_cast<const Output<T>*>(&output)) {
                            log_debug("Adding output {} of type {}.",
                                output.getPathName(), output.getTypeName());
                            reporter->addToReport(output);
                        } else {
                            log_warn("Ignoring output {} of type {}.",
                                output.getPathName(), output.getTypeName());
                        }
                    }
                }
            };

        // Loop through all the outputs for all components in the model, and if
        // the output path matches one provided in the argument and the output type
        // agrees with the template argument type, add it to the report.
        for (const auto& comp : model.getComponentList()) {
            for (const auto& outputName : comp.getOutputNames()) {
                const auto& output = comp.getOutput(outputName);
                populateReporter(outputPaths, output, reporter);
            }
        }

        // Check if any output paths match outputs of the top-level model.
        for (const auto& outputName : model.getOutputNames()) {
            const auto& output = model.getOutput(outputName);
            populateReporter(outputPaths, output, reporter);
        }

        // Add the reporter to the model.
        model.addComponent(reporter);
        model.initSystem();

        const auto statesTraj =
            StatesTrajectory::createFromStatesTable(model, statesTable);

        const std::vector<std::string>& controlNames =
            controlsTable.getColumnLabels();
        const std::unordered_map<std::string, int> controlMap =
            createSystemControlIndexMap(model);
        // This vector will be populated and passed to Model::setControls(), so we
        // construct it with size equal to the model's control vector and initialize
        // it with zeros.
        SimTK::Vector controls((int)controlMap.size(), 0.0);

        OPENSIM_THROW_IF(
            statesTable.getNumRows() != controlsTable.getNumRows(),
            Exception,
            std::format("Expected statesTable and controlsTable to contain the same number of rows, but statesTable contains {} rows and controlsTable contains {} rows.", statesTable.getNumRows(), controlsTable.getNumRows())
        );

        // If the table for discrete variables was provided, get references
        // to the components associated with each discrete variable.
        std::vector<std::pair<std::string, SimTK::ReferencePtr<const Component>>>
            discreteComponentRefs;
        if (discreteVariablesTable.getNumColumns()) {
            OPENSIM_THROW_IF(
                discreteVariablesTable.getNumRows() != statesTable.getNumRows(),
                Exception,
                std::format("Expected discreteVariablesTable to contain the same number of rows as statesTable and controlsTable, but discreteVariablesTable contains {} rows and statesTable contains {} rows.", discreteVariablesTable.getNumRows(), statesTable.getNumRows())
            );

            // The labels for each discrete variable are in the following format:
            //      <path_to_component>/<discrete_var_name>
            // We can use ComponentPath to split up the component path from the
            // discrete variable name.
            for (const auto& label : discreteVariablesTable.getColumnLabels()) {
                ComponentPath discreteVarPath(label);
                const std::string& discreteVarName =
                    discreteVarPath.getComponentName();
                const std::string& componentPath =
                    discreteVarPath.getParentPathString();
                const auto& component = model.getComponent(componentPath);
                discreteComponentRefs.emplace_back(discreteVarName, &component);
            }
        }

        // Loop through the states trajectory to create the report.
        for (int itime = 0; itime < (int)statesTraj.getSize(); ++itime) {
            // Get the current state.
            auto state = statesTraj[itime];

            // Enforce any SimTK::Motion's included in the model.
            model.getSystem().prescribe(state);

            // Create a SimTK::Vector of the control values for the current state.
            const auto& controlsRow = controlsTable.getRowAtIndex(itime);
            for (int ic = 0; ic < (int)controlNames.size(); ++ic) {
                controls[controlMap.at(controlNames[ic])] = controlsRow[ic];
            }

            // Set the controls on the state object.
            model.realizeVelocity(state);
            model.setControls(state, controls);

            // Apply discrete variables to the state.
            if (discreteVariablesTable.getNumColumns()) {
                const auto& labels = discreteVariablesTable.getColumnLabels();
                for (int idv = 0; idv < (int)labels.size(); ++idv) {
                    const auto& label = labels[idv];
                    const auto& discreteCol =
                        discreteVariablesTable.getDependentColumn(label);
                    const auto& component = discreteComponentRefs[idv].second.getRef();
                    component.setDiscreteVariableValue(state,
                        discreteComponentRefs[idv].first, discreteCol[itime]);
                }
            }

            // Generate report results for the current state.
            model.realizeReport(state);
        }

        return reporter->getTable();
    }
}

SimTK::State OpenSim::simulate(Model& model,
    const SimTK::State& initialState,
    double finalTime,
    bool saveStatesFile)
{
    // Returned state begins as a copy of the initial state
    SimTK::State state = initialState;

    bool simulateOnce = true;

    // Ensure the final time is in the future.
    const double initialTime = initialState.getTime();
    if (finalTime <= initialTime) {
        log_error("The final time must be in the future (current time is {}) simulation aborted.",
            initialTime);
        return state;
    }

    // Configure the visualizer.
    if (model.getUseVisualizer()) {
        SimTK::Visualizer& viz = model.updVisualizer().updSimbodyVisualizer();

        SimTK::DecorativeText help("Press any key to start a new simulation; "
            "ESC to quit.");
        help.setIsScreenText(true);
        viz.addDecoration(SimTK::MobilizedBodyIndex(0), SimTK::Vec3(0), help);

        viz.setShowSimTime(true);
        viz.drawFrameNow(state);
        log_cout("A visualizer window has opened.");

        // if visualizing enable replay
        simulateOnce = false;
    }

    // Simulate until the user presses ESC (or enters 'q' if visualization has
    // been disabled).
    do {
        if (model.getUseVisualizer()) {
            // Get a key press.
            auto& silo = model.updVisualizer().updInputSilo();
            silo.clear(); // Ignore any previous key presses.
            unsigned key, modifiers;
            silo.waitForKeyHit(key, modifiers);
            if (key == SimTK::Visualizer::InputListener::KeyEsc) { break; }
        }

        // reset the state to the initial state
        state = initialState;
        // Set up manager and simulate.
        Manager manager(model);
        state.setTime(initialTime);
        manager.initialize(state);
        state = manager.integrate(finalTime);

        // Save the states to a storage file (if requested).
        if (saveStatesFile) {
            manager.getStateStorage().print(model.getName() + "_states.sto");
        }
    } while (!simulateOnce);

    return state;
}

void OpenSim::updateStateLabels40(const Model& model,
                                  std::vector<std::string>& labels) {

    TableUtilities::checkNonUniqueLabels(labels);

    const Array<std::string> stateNames = model.getStateVariableNames();
    for (int isv = 0; isv < stateNames.size(); ++isv) {
        int i = TableUtilities::findStateLabelIndex(labels, stateNames[isv]);
        if (i == -1) continue;
        labels[i] = stateNames[isv];
    }
}

std::unique_ptr<Storage>
OpenSim::updatePre40KinematicsStorageFor40MotionType(const Model& pre40Model,
        const Storage &kinematics)
{
    // There is no issue if the kinematics are in internal values (i.e. not
    // converted to degrees)
    if(!kinematics.isInDegrees()) return nullptr;

    if (pre40Model.getDocumentFileVersion() >= 30415) {
        throw Exception("updateKinematicsStorageForUpdatedModel has no updates "
            "to make because the model '" + pre40Model.getName() + "'is up-to-date.\n"
            "If input motion files were generated with this model version, "
            "nothing further must be done. Otherwise, provide the original model "
            "file used to generate the motion files and try again.");
    }

    std::vector<const Coordinate*> problemCoords;
    auto coordinates = pre40Model.getComponentList<Coordinate>();
    for (auto& coord : coordinates) {
        const Coordinate::MotionType oldMotionType =
                coord.getUserSpecifiedMotionTypePriorTo40();
        const Coordinate::MotionType motionType = coord.getMotionType();

        if ((oldMotionType != Coordinate::MotionType::Undefined) &&
            (oldMotionType != motionType)) {
            problemCoords.push_back(&coord);
        }
    }

    if (problemCoords.size() == 0)
        return nullptr;

    std::unique_ptr<Storage> updatedKinematics(kinematics.clone());
    // Cycle the inconsistent Coordinates
    for (const auto& coord : problemCoords) {
        // Get the corresponding column of data and if in degrees
        // undo the radians to degrees conversion on that column.
        int ix = updatedKinematics->getStateIndex(coord->getName());

        if (ix < 0) {
            log_warn("updateKinematicsStorageForUpdatedModel(): motion '{}' "
                     "does not contain inconsistent coordinate '{}'.)",
                    kinematics.getName(), coord->getName());
        }
        else {
            // convert this column back to internal values by undoing the
            // 180/pi conversion to degrees
            updatedKinematics->multiplyColumn(ix, SimTK_DTR);
        }
    }
    return updatedKinematics;
}


void OpenSim::updatePre40KinematicsFilesFor40MotionType(const Model& model,
        const std::vector<std::string>& filePaths,
        std::string suffix)
{
    // Cycle through the data files
    for (const auto& filePath : filePaths) {
        Storage motion(filePath);
        auto updatedMotion =
            updatePre40KinematicsStorageFor40MotionType(model, motion);

        if (updatedMotion == nullptr) {
            continue; // no update was required, move on to next file
        }

        std::string outFilePath = filePath;
        if (suffix.size()) {
            auto back = filePath.rfind(".");
            outFilePath = filePath.substr(0, back) + suffix +
                            filePath.substr(back);
        }
        log_info("Writing converted motion '{}' to '{}'.", filePath,
                outFilePath);

        updatedMotion->print(outFilePath);
    }
}

void OpenSim::updateSocketConnecteesBySearch(Model& model)
{
    int numSocketsUpdated = 0;
    for (auto& comp : model.updComponentList()) {
        const auto socketNames = comp.getSocketNames();
        for (size_t i = 0; i < socketNames.size(); ++i) {
            auto& socket = comp.updSocket(socketNames[i]);
            try {
                socket.finalizeConnection(model);
            } catch (const ComponentNotFoundOnSpecifiedPath&) {
                const ComponentPath path(socket.getConnecteePath());
                if (path.getNumPathLevels() >= 1) {
                    const Component* found =
                        model.findComponent(path.getComponentName());
                    if (found) {
                        socket.connect(*found);
                        socket.finalizeConnection(model);
                        numSocketsUpdated += 1;
                    } else {
                        log_warn("Socket '{}' in Component {} needs updating "
                                "but a connectee with the specified name "
                                "could not be found.",
                                socketNames[i], comp.getAbsolutePathString());
                    }
                }
            } catch (const std::exception& e) {
                log_warn("Caught exception when processing Socket {} in {} at "
                         "{} : {}.",
                        socketNames[i], comp.getConcreteClassName(),
                        comp.getAbsolutePathString(), e.what());
            }
        }
    }
    if (numSocketsUpdated) {
        log_info("OpenSim::updateSocketConnecteesBySearch(): updated {} "
                 "Sockets in Model '{}'.)",
                numSocketsUpdated, model.getName());
    } else {
        log_info("OpenSim::updateSocketConnecteesBySearch(): no Sockets "
                 "updated in Model '{}'.",
                model.getName());
    }
}

std::vector<std::string> OpenSim::createStateVariableNamesInSystemOrder(
        const Model& model) {
    std::unordered_map<int, int> yIndexMap;
    return createStateVariableNamesInSystemOrder(model, yIndexMap);
}

std::vector<std::string> OpenSim::createStateVariableNamesInSystemOrder(
        const Model& model, std::unordered_map<int, int>& yIndexMap) {
    yIndexMap.clear();
    std::vector<std::string> svNamesInSysOrder;
    auto s = model.getWorkingState();
    const auto svNames = model.getStateVariableNames();
    s.updY() = 0;
    std::vector<int> yIndices;
    for (int iy = 0; iy < s.getNY(); ++iy) {
        s.updY()[iy] = SimTK::NaN;
        const auto svValues = model.getStateVariableValues(s);
        for (int isv = 0; isv < svNames.size(); ++isv) {
            if (SimTK::isNaN(svValues[isv])) {
                svNamesInSysOrder.push_back(svNames[isv]);
                yIndices.emplace_back(iy);
                s.updY()[iy] = 0;
                break;
            }
        }
        if (SimTK::isNaN(s.updY()[iy])) {
            // If we reach here, this is an unused slot for a quaternion.
            s.updY()[iy] = 0;
        }
    }
    int count = 0;
    for (const auto& iy : yIndices) {
        yIndexMap.emplace(std::make_pair(count, iy));
        ++count;
    }
    SimTK_ASSERT2_ALWAYS((size_t)svNames.size() == svNamesInSysOrder.size(),
            "Expected to get %i state names but found %i.", svNames.size(),
            svNamesInSysOrder.size());
    return svNamesInSysOrder;
}

std::unordered_map<std::string, int> OpenSim::createSystemYIndexMap(
        const Model& model) {
    std::unordered_map<std::string, int> sysYIndices;
    auto s = model.getWorkingState();
    const auto svNames = model.getStateVariableNames();
    s.updY() = 0;
    for (int iy = 0; iy < s.getNY(); ++iy) {
        s.updY()[iy] = SimTK::NaN;
        const auto svValues = model.getStateVariableValues(s);
        for (int isv = 0; isv < svNames.size(); ++isv) {
            if (SimTK::isNaN(svValues[isv])) {
                sysYIndices[svNames[isv]] = iy;
                s.updY()[iy] = 0;
                break;
            }
        }
        if (SimTK::isNaN(s.updY()[iy])) {
            // If we reach here, this is an unused slot for a quaternion.
            s.updY()[iy] = 0;
        }
    }
    SimTK_ASSERT2_ALWAYS(svNames.size() == (int)sysYIndices.size(),
            "Expected to find %i state indices but found %i.", svNames.size(),
            sysYIndices.size());
    return sysYIndices;
}

std::vector<std::string> OpenSim::createControlNamesFromModel(
        const Model& model, std::vector<int>& modelControlIndices) {
    std::vector<std::string> controlNames;

    // Loop through all actuators and create control names. For scalar
    // actuators, use the actuator name for the control name. For non-scalar
    // actuators, use the actuator name with a control index appended for the
    // control name.
    int count = 0;
    modelControlIndices.clear();
    for (const auto& actu : model.getComponentList<Actuator>()) {
        if (!actu.get_appliesForce()) {
            count += actu.numControls();
            continue;
        }
        std::string actuPath = actu.getAbsolutePathString();
        if (actu.numControls() == 1) {
            controlNames.push_back(actuPath);
            modelControlIndices.push_back(count);
            count++;
        } else {
            for (int i = 0; i < actu.numControls(); ++i) {
                controlNames.push_back(actuPath + "_" + std::to_string(i));
                modelControlIndices.push_back(count);
                count++;
            }
        }
    }

    return controlNames;
}

std::vector<std::string> OpenSim::createControlNamesFromModel(
        const Model& model) {
    std::vector<int> modelControlIndices;
    return createControlNamesFromModel(model, modelControlIndices);
}

std::unordered_map<std::string, int> OpenSim::createSystemControlIndexMap(
        const Model& model) {
    // We often assume that control indices in the state are in the same order
    // as the actuators in the model. However, the control indices are
    // allocated in the order in which addToSystem() is invoked (not
    // necessarily the order used by getComponentList()). So until we can be
    // absolutely sure that the controls are in the same order as actuators,
    // we can run the following check: in order, set an actuator's control
    // signal(s) to NaN and ensure the i-th control is NaN.
    std::unordered_map<std::string, int> controlIndices;
    const SimTK::State state = model.getWorkingState();
    auto modelControls = model.updControls(state);
    int i = 0;
    for (const auto& actu : model.getComponentList<Actuator>()) {
        int nc = actu.numControls();
        SimTK::Vector origControls(nc);
        SimTK::Vector nan(nc, SimTK::NaN);
        actu.getControls(modelControls, origControls);
        actu.setControls(nan, modelControls);
        std::string actuPath = actu.getAbsolutePathString();
        for (int j = 0; j < nc; ++j) {
            OPENSIM_THROW_IF(!SimTK::isNaN(modelControls[i]), Exception,
                    "Internal error: actuators are not in the "
                    "expected order. Submit a bug report.");
            if (nc == 1) {
                controlIndices[actuPath] = i;
            } else {
                controlIndices[std::format("{}_{}", actuPath, j)] = i;
            }
            ++i;
        }
        actu.setControls(origControls, modelControls);
    }
    return controlIndices;
}

void OpenSim::checkOrderSystemControls(const Model& model) {
    createSystemControlIndexMap(model);
}

void OpenSim::checkLabelsMatchModelStates(const Model& model,
        const std::vector<std::string>& labels) {
    const auto modelStateNames = model.getStateVariableNames();
    for (const auto& label : labels) {
        OPENSIM_THROW_IF(
            modelStateNames.rfindIndex(label) == -1,
            Exception,
            std::format("Expected the provided labels to match the model state names, but label {} does not correspond to any model state.", label)
        );
    }
}

TimeSeriesTableVec3 OpenSim::createSyntheticIMUAccelerationSignals(
        const Model& model,
        const TimeSeriesTable& statesTable, const TimeSeriesTable& controlsTable,
        const std::vector<std::string>& framePaths) {
    std::vector<std::string> outputPaths;

    ComponentPath path;
    for (const auto& framePath : framePaths) {
        OPENSIM_THROW_IF(
            path.isLegalPathElement(framePath),
            Exception,
            std::format("Provided frame path '{}' contains invalid characters.", framePath)
        );
        OPENSIM_THROW_IF(
            not model.hasComponent<PhysicalFrame>(framePath),
            Exception,
            std::format("Expected provided frame path '{}' to point to component of type PhysicalFrame, but no such component was found.", framePath)
        );
        outputPaths.push_back(framePath + "\\|linear_acceleration");
    }
    TimeSeriesTableVec3 accelTableEffort = analyze<SimTK::Vec3>(
            model, statesTable, controlsTable, outputPaths);

    // Create synthetic IMU signals by extracting the gravitational acceleration
    // vector from the solution accelerations and expressing them in the model
    // frames.
    const auto& statesTraj =
            StatesTrajectory::createFromStatesTable(model, statesTable);
    const auto& ground = model.getGround();
    const auto& gravity = model.getGravity();
    const auto& timeVec = accelTableEffort.getIndependentColumn();
    TimeSeriesTableVec3 accelTableIMU(timeVec);
    for (const auto& framePath : framePaths) {
        std::string label = framePath + "|linear_acceleration";
        const auto& col = accelTableEffort.getDependentColumn(label);
        const auto& frame = model.getComponent<PhysicalFrame>(framePath);
        SimTK::Vector_<SimTK::Vec3> colIMU(col.size());
        for (int i = 0; i < (int)timeVec.size(); ++i) {
            const auto& state = statesTraj.get(i);
            model.realizeAcceleration(state);
            SimTK::Vec3 accelIMU = ground.expressVectorInAnotherFrame(
                    state, col[i] - gravity, frame);
            colIMU[i] = accelIMU;
        }
        accelTableIMU.appendColumn(label, colIMU);
    }
    accelTableIMU.setColumnLabels(framePaths);

    return accelTableIMU;
}

void OpenSim::appendCoupledCoordinateValues(TimeSeriesTable& table,
        const Model& model, bool overwriteExistingColumns) {

    const CoordinateSet& coordinateSet = model.getCoordinateSet();
    const auto& couplerConstraints =
            model.getComponentList<CoordinateCouplerConstraint>();
    for (const auto& couplerConstraint : couplerConstraints) {

        // Get the dependent coordinate and check if the table already contains
        // values for it. If so, skip this constraint (unless we are
        // overwriting existing columns).
        const Coordinate& coordinate = coordinateSet.get(
                couplerConstraint.getDependentCoordinateName());
        const std::string& coupledCoordinatePath =
                std::format("{}/value", coordinate.getAbsolutePathString());
        if (table.hasColumn(coupledCoordinatePath)) {
            if (overwriteExistingColumns) {
                table.removeColumn(coupledCoordinatePath);
            } else {
                continue;
            }
        }

        // Get the paths to the independent coordinate values.
        const Array<std::string>& independentCoordinateNames =
                couplerConstraint.getIndependentCoordinateNames();
        std::vector<std::string> independentCoordinatePaths;
        for (int i = 0; i < independentCoordinateNames.getSize(); ++i) {
            const Coordinate& independentCoordinate = coordinateSet.get(
                    independentCoordinateNames[i]);
            independentCoordinatePaths.push_back(
                    std::format("{}/value",
                        independentCoordinate.getAbsolutePathString()));
            OPENSIM_THROW_IF(
                not table.hasColumn(independentCoordinatePaths.back()),
                Exception,
                std::format("Expected the coordinates table to contain a column with label '{}', but it does not.", independentCoordinatePaths.back())
            );
        }

        // Compute the dependent coordinate values from the function in the
        // CoordinateCouplerConstraint.
        SimTK::Vector independentValues(
                (int)independentCoordinatePaths.size(), 0.0);
        SimTK::Vector newColumn((int)table.getNumRows());
        const Function& function = couplerConstraint.getFunction();
        for (int irow = 0; irow < (int)table.getNumRows(); ++irow) {
            int ival = 0;
            for (const auto& independentCoordinatePath :
                    independentCoordinatePaths) {
                independentValues[ival++] =
                        table.getDependentColumn(independentCoordinatePath)[irow];
            }
            newColumn[irow] = function.calcValue(independentValues);
        }

        // Append the new column to the table.
        table.appendColumn(coupledCoordinatePath, newColumn);
    }
}

void OpenSim::appendCoordinateValueDerivativesAsSpeeds(TimeSeriesTable& table,
        const Model& model, bool overwriteExistingColumns) {

    auto splines = GCVSplineSet(table);
    const auto& labels = table.getColumnLabels();
    const auto& times = table.getIndependentColumn();
    for (int i = 0; i < splines.getSize(); ++i) {
        auto* spline = splines.getGCVSpline(i);
        std::string valuePath = labels[i];

        // Check that the current coordinate exists in the model. If so,
        // generate the model path for the coordinate speed.
        std::string speedPath;
        if (valuePath.substr(valuePath.size() - 6) == "/value") {
            valuePath = valuePath.substr(0, valuePath.size() - 6);
            if (!model.hasComponent<Coordinate>(valuePath)) {
                continue;
            }
            speedPath = std::format("{}/speed", valuePath);
        } else {
            continue;
        }

        // Check if the table already contains values for the speed. If so,
        // skip this coordinate (unless we are overwriting existing columns).
        if (table.hasColumn(speedPath)) {
            if (overwriteExistingColumns) {
                table.removeColumn(speedPath);
            } else {
                continue;
            }
        }

        // Compute the speed values from the spline.
        SimTK::Vector speed((int)times.size());
        for (int j = 0; j < (int)times.size(); ++j) {
            speed[j] = spline->calcDerivative({0}, SimTK::Vector(1, times[j]));
        }
        table.appendColumn(speedPath, speed);
    }

}
