/* -------------------------------------------------------------------------- *
 *                 OpenSim:  RegisterTypes_osimActuators.cpp                  *
 * -------------------------------------------------------------------------- *
 * The OpenSim API is a toolkit for musculoskeletal modeling and simulation.  *
 * See http://opensim.stanford.edu and the NOTICE file for more information.  *
 * OpenSim is developed at Stanford University and supported by the US        *
 * National Institutes of Health (U54 GM072970, R24 HD065690) and by DARPA    *
 * through the Warrior Web program.                                           *
 *                                                                            *
 * Copyright (c) 2005-2017 Stanford University and the Authors                *
 * Author(s): Frank C. Anderson                                               *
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

#include "RegisterTypes_osimActuators.h"

#include <OpenSim/Actuators/ActivationCoordinateActuator.h>
#include <OpenSim/Actuators/BodyActuator.h>
#include <OpenSim/Actuators/ClutchedPathSpring.h>
#include <OpenSim/Actuators/CoordinateActuator.h>
#include <OpenSim/Actuators/DeGrooteFregly2016Muscle.h>
#include <OpenSim/Actuators/Delp1990Muscle_Deprecated.h>
#include <OpenSim/Actuators/McKibbenActuator.h>
#include <OpenSim/Actuators/Millard2012AccelerationMuscle.h>
#include <OpenSim/Actuators/Millard2012EquilibriumMuscle.h>
#include <OpenSim/Actuators/PointActuator.h>
#include <OpenSim/Actuators/PointToPointActuator.h>
#include <OpenSim/Actuators/PolynomialPathFitter.h>
#include <OpenSim/Actuators/RigidTendonMuscle.h>
#include <OpenSim/Actuators/Schutte1993Muscle_Deprecated.h>
#include <OpenSim/Actuators/SpringGeneralizedForce.h>
#include <OpenSim/Actuators/Thelen2003Muscle.h>
#include <OpenSim/Actuators/Thelen2003Muscle_Deprecated.h>
#include <OpenSim/Actuators/TorqueActuator.h>
#include <OpenSim/Common/Object.h>

#include "ModelOperators.h"

#include <string>
#include <iostream>

// Awaiting new component architecture that supports subcomponents with states.
//#include "ConstantMuscleActivation.h"
//#include "ZerothOrderMuscleActivationDynamics.h"
//#include "FirstOrderMuscleActivationDynamics.h"

using namespace OpenSim;
using namespace std;

//_____________________________________________________________________________
/**
 * The purpose of this routine is to register all class types exported by
 * the Simulation library.
 */
OPINESIM_API void RegisterTypes_osimActuators()
{
  try {

    Object::registerType( CoordinateActuator() );
    Object::registerType( ActivationCoordinateActuator() );
    Object::registerType( PointActuator() );
    Object::registerType( TorqueActuator() );
    Object::registerType( BodyActuator() );
    Object::registerType( PointToPointActuator() );
    Object::registerType( ClutchedPathSpring() );
    Object::registerType( McKibbenActuator() );

    Object::registerType( Thelen2003Muscle() );
    Object::registerType( Thelen2003Muscle_Deprecated() );
    Object::registerType( Schutte1993Muscle_Deprecated() );
    Object::registerType( Delp1990Muscle_Deprecated() );
    Object::registerType( SpringGeneralizedForce() );
    Object::registerType( RigidTendonMuscle() );

    Object::registerType( ActiveForceLengthCurve() );
    Object::registerType( ForceVelocityCurve() );
    Object::registerType( ForceVelocityInverseCurve() );
    Object::registerType( TendonForceLengthCurve() );
    Object::registerType( FiberForceLengthCurve() );
    Object::registerType( FiberCompressiveForceLengthCurve() );
    Object::registerType( FiberCompressiveForceCosPennationCurve() );

    Object::registerType(MuscleFirstOrderActivationDynamicModel());
    Object::registerType(MuscleFixedWidthPennationModel());

    Object::registerType(Millard2012EquilibriumMuscle());
    Object::registerType(Millard2012AccelerationMuscle());
    Object::registerType(DeGrooteFregly2016Muscle());

    Object::registerType(ModelProcessor());
    Object::registerType(ModOpIgnoreActivationDynamics());
    Object::registerType(ModOpIgnoreTendonCompliance());
    Object::registerType(ModOpScaleMaxIsometricForce());
    Object::registerType(ModOpRemoveMuscles());
    Object::registerType(ModOpAddReserves());
    Object::registerType(ModOpAddExternalLoads());
    Object::registerType(ModOpReplaceJointsWithWelds());
    Object::registerType(ModOpReplaceMusclesWithPathActuators());
    Object::registerType(ModOpReplacePathsWithFunctionBasedPaths());
    Object::registerType(PolynomialPathFitterBounds());
    Object::registerType(PolynomialPathFitter());

    //Object::RegisterType( ConstantMuscleActivation() );
    //Object::RegisterType( ZerothOrderMuscleActivationDynamics() );
    //Object::RegisterType( FirstOrderMuscleActivationDynamics() );

    // OLD Versions
    //Associate an instance with old name to help deserialization
    // This has to be done after the new Type is registered
    Object::renameType("GeneralizedForce", "CoordinateActuator");
    Object::renameType("Force", "PointActuator");
    Object::renameType("Torque", "TorqueActuator");
    Object::renameType("Schutte1993Muscle", "Schutte1993Muscle_Deprecated");
    Object::renameType("Delp1990Muscle", "Delp1990Muscle_Deprecated");

    //Object::RenameType("Thelen2003Muscle", "Thelen2003Muscle_Deprecated");

  } catch (const std::exception& e) {
    std::cerr
        << "ERROR during osimActuators Object registration:\n"
        << e.what() << "\n";
  }
}
