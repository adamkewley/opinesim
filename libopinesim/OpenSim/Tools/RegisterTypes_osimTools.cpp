/* -------------------------------------------------------------------------- *
 *                   OpenSim:  RegisterTypes_osimTools.cpp                    *
 * -------------------------------------------------------------------------- *
 * The OpenSim API is a toolkit for musculoskeletal modeling and simulation.  *
 * See http://opensim.stanford.edu and the NOTICE file for more information.  *
 * OpenSim is developed at Stanford University and supported by the US        *
 * National Institutes of Health (U54 GM072970, R24 HD065690) and by DARPA    *
 * through the Warrior Web program.                                           *
 *                                                                            *
 * Copyright (c) 2005-2017 Stanford University and the Authors                *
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
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#include "RegisterTypes_osimTools.h"

#include <OpenSim/Common/Logger.h>
#include <OpenSim/Common/Object.h>
#include <OpenSim/Tools/AnalyzeTool.h>
#include <OpenSim/Tools/CMC.h>
#include <OpenSim/Tools/CMC_Joint.h>
#include <OpenSim/Tools/CMC_Point.h>
#include <OpenSim/Tools/CMC_TaskSet.h>
#include <OpenSim/Tools/CMCTool.h>
#include <OpenSim/Tools/CorrectionController.h>
#include <OpenSim/Tools/ForwardTool.h>
#include <OpenSim/Tools/GenericModelMaker.h>
#include <OpenSim/Tools/IKCoordinateTask.h>
#include <OpenSim/Tools/IKMarkerTask.h>
#include <OpenSim/Tools/IKTaskSet.h>
#include <OpenSim/Tools/IMUInverseKinematicsTool.h>
#include <OpenSim/Tools/InverseDynamicsTool.h>
#include <OpenSim/Tools/InverseKinematicsTool.h>
#include <OpenSim/Tools/MarkerPair.h>
#include <OpenSim/Tools/MarkerPairSet.h>
#include <OpenSim/Tools/MarkerPlacer.h>
#include <OpenSim/Tools/Measurement.h>
#include <OpenSim/Tools/MeasurementSet.h>
#include <OpenSim/Tools/ModelScaler.h>
#include <OpenSim/Tools/MuscleStateTrackingTask.h>
#include <OpenSim/Tools/RRATool.h>
#include <OpenSim/Tools/ScaleTool.h>
#include <OpenSim/Tools/SMC_Joint.h>

#include <exception>
#include <iostream>
#include <string>

using namespace std;
using namespace OpenSim;

/**
 * The purpose of this routine is to register all class types exported by
 * the osimTools library.
 */
OPINESIM_API void RegisterTypes_osimTools()
{
  try {

    Object::registerType( ScaleTool() );
    Object::registerType( CMCTool() );
    Object::registerType( RRATool() );
    Object::registerType( ForwardTool() );
    Object::registerType( AnalyzeTool() );

    Object::registerType( GenericModelMaker() );
    Object::registerType( IKCoordinateTask() );
    Object::registerType( IKMarkerTask() );
    Object::registerType( IKTaskSet() );
    Object::registerType( MarkerPair() );
    Object::registerType( MarkerPairSet() );
    Object::registerType( MarkerPlacer() );
    Object::registerType( Measurement() );
    Object::registerType( MeasurementSet() );
    Object::registerType( ModelScaler() );

    Object::registerType( CorrectionController() );
    Object::registerType( CMC() );
    Object::registerType( CMC_Joint() );
    Object::registerType( CMC_Point() );
    Object::registerType( MuscleStateTrackingTask() );
    Object::registerType( CMC_TaskSet() );

    Object::registerType( SMC_Joint() );
    Object::registerType( OrientationWeightSet());
    Object::registerType( InverseKinematicsTool() );
    Object::registerType( IMUInverseKinematicsTool());
    Object::registerType( InverseDynamicsTool() );
    // Old versions
    Object::renameType("rdCMC_Joint",   "CMC_Joint");
    Object::renameType("rdCMC_Point",   "CMC_Point");
    Object::renameType("rdCMC_TaskSet", "CMC_TaskSet");
    Object::renameType("IKTool", "InverseKinematicsTool");

  } catch (const std::exception& e) {
    log_error("Error during osimTools Object registration: {}.", e.what());
    log_error("");
  }
}
