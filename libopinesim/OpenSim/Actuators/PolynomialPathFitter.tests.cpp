/* -------------------------------------------------------------------------- *
*                 OpenSim:  testPolynomialPathFitter.cpp                      *
 * -------------------------------------------------------------------------- *
 * The OpenSim API is a toolkit for musculoskeletal modeling and simulation.  *
 * See http://opensim.stanford.edu and the NOTICE file for more information.  *
 * OpenSim is developed at Stanford University and supported by the US        *
 * National Institutes of Health (U54 GM072970, R24 HD065690) and by DARPA    *
 * through the Warrior Web program.                                           *
 *                                                                            *
 * Copyright (c) 2005-2023 Stanford University and the Authors                *
 * Author(s): Nicholas Bianco                                                 *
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

#include "PolynomialPathFitter.h"

#include <OpenSim/Actuators/DeGrooteFregly2016Muscle.h>
#include <OpenSim/Common/CommonUtilities.h>
#include <OpenSim/Simulation/SimbodyEngine/SliderJoint.h>

#include <gtest/gtest.h>
#include <libopinesim/opinesim_init.h>
#include <libopinesim/tests/opinesim_test_helpers.h>
#include <SimTKcommon/Testing.h>

using namespace OpenSim;

// HELPER FUNCTIONS
namespace
{
    ModelProcessor createHangingMuscleModel()
    {
        Model model;
        model.setName("hanging_muscle");
        model.set_gravity(SimTK::Vec3(9.81, 0, 0));
        auto* body = new Body("body", 0.5, SimTK::Vec3(0), SimTK::Inertia(0));
        model.addComponent(body);

        auto* joint = new SliderJoint("joint", model.getGround(), *body);
        auto& coord = joint->updCoordinate(SliderJoint::Coord::TranslationX);
        coord.setName("height");
        model.addComponent(joint);

        auto* actu = new DeGrooteFregly2016Muscle();
        actu->setName("muscle");
        actu->addNewPathPoint("origin", model.updGround(), SimTK::Vec3(0));
        actu->addNewPathPoint("insertion", *body, SimTK::Vec3(0));
        model.addForce(actu);
        model.finalizeConnections();
        ModelProcessor processor(model);

        return processor;
    }

    TableProcessor createCoordinatesTable(bool correctLabel, bool addMetaData)
    {
        SimTK::Vector column = SimTK::Test::randVector(100);
        std::vector<double> times;
        times.reserve(column.size());
        for (int i = 0; i < column.size(); ++i) {
            times.push_back(i * 0.01);
        }

        TimeSeriesTable table(times);
        std::string label = correctLabel ? "/joint/height/value" : "wrong";
        table.appendColumn(label, column);
        if (addMetaData) {
            table.addTableMetaData<std::string>("inDegrees", "no");
        }
        TableProcessor processor(table);

        return processor;
    }
}

TEST(PolynomialPathFitter, noModel)
{
    opine::init();
    PolynomialPathFitter fitter;
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "No source model.");
}

TEST(PolynomialPathFitter, noCoordinatesTable)
{
    opine::init();
    PolynomialPathFitter fitter;
    fitter.setModel(createHangingMuscleModel());
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "No source table.");
}

TEST(PolynomialPathFitter, missingMetadata)
{
    opine::init();
    PolynomialPathFitter fitter;
    fitter.setModel(createHangingMuscleModel());
    fitter.setCoordinateValues(createCoordinatesTable(true, false));
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "Table does not have 'inDegrees' metadata.");
}

TEST(PolynomialPathFitter, missingCoordinateData)
{
    opine::init();
    PolynomialPathFitter fitter;
    fitter.setModel(createHangingMuscleModel());
    fitter.setCoordinateValues(createCoordinatesTable(false, true));
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "Expected the coordinate values table to contain a column");
}

TEST(PolynomialPathFitter, numberOfThreads)
{
    opine::init();
    PolynomialPathFitter fitter;
    fitter.setModel(createHangingMuscleModel());
    fitter.setCoordinateValues(createCoordinatesTable(true, true));
    fitter.setNumParallelThreads(-1);
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "Expected 'num_parallel_threads' to be");
}

TEST(PolynomialPathFitter, numberOfSamplesPerFrame)
{
    opine::init();
    PolynomialPathFitter fitter;
    fitter.setModel(createHangingMuscleModel());
    fitter.setCoordinateValues(createCoordinatesTable(true, true));
    fitter.setNumSamplesPerFrame(-1);
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "Expected 'num_samples_per_frame' to be a non-zero integer");
}

TEST(PolynomialPathFitter, latinHypercubeAlgorithm)
{
    opine::init();
    PolynomialPathFitter fitter;
    fitter.setModel(createHangingMuscleModel());
    fitter.setCoordinateValues(createCoordinatesTable(true, true));
    fitter.setLatinHypercubeAlgorithm("wrong");
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "Property 'latin_hypercube_algorithm' has invalid value");
}

TEST(PolynomialPathFitter, maximumPolynomialOrder)
{
    opine::init();
    PolynomialPathFitter fitter;
    fitter.setModel(createHangingMuscleModel());
    fitter.setCoordinateValues(createCoordinatesTable(true, true));
    fitter.setMaximumPolynomialOrder(10);
    OPINESIM_THROWS_WITH_SUBSTR(fitter.run(), "Expected 'maximum_polynomial_order' to be at most 9");
}
