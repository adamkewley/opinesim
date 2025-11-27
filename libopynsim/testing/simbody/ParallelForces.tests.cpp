/* -------------------------------------------------------------------------- *
 *                               Simbody(tm)                                  *
 * -------------------------------------------------------------------------- *
 * This is part of the SimTK biosimulation toolkit originating from           *
 * Simbios, the NIH National Center for Physics-Based Simulation of           *
 * Biological Structures at Stanford, funded under the NIH Roadmap for        *
 * Medical Research, grant U54 GM072970. See https://simtk.org/home/simbody.  *
 *                                                                            *
 * Portions copyright (c) 2007-15 Stanford University and the Authors.        *
 * Authors: Thomas Lau                                                    *
 * Contributors:                                                              *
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


#include <simbody/internal/Force_Custom.h>
#include <simbody/internal/GeneralForceSubsystem.h>
#include <simbody/internal/MultibodySystem.h>
#include <simbody/internal/SimbodyMatterSubsystem.h>
#include <SimTKcommon/internal/BigMatrix.h>
#include <SimTKcommon/internal/common.h>
#include <SimTKcommon/internal/SpatialAlgebra.h>
#include <SimTKcommon/internal/State.h>
#include <SimTKcommon/internal/Vector_.h>

#include <gtest/gtest.h>

#include <time.h>
#include <chrono>
#include <thread>
#include <iostream>

using namespace SimTK;
using namespace std;

namespace
{
    class ParallelForceImpl : public Force::Custom::Implementation {
    public:
        ParallelForceImpl() {}
        bool shouldBeParallelIfPossible() const override{
          return true;
        }
        void calcForce(const State& state, Vector_<SpatialVec>& bodyForces,
              Vector_<Vec3>& particleForces, Vector& mobilityForces) const override{
             std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        Real calcPotentialEnergy(const State& state) const override{
            return 0.0;
        }
    };

    class NonParallelForceImpl : public Force::Custom::Implementation {
    public:
        NonParallelForceImpl() {}
        bool shouldBeParallelIfPossible() const override{
          return false;
        }
        void calcForce(const State& state, Vector_<SpatialVec>& bodyForces,
              Vector_<Vec3>& particleForces, Vector& mobilityForces) const override{
             std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        Real calcPotentialEnergy(const State& state) const override{
            return 0.0;
        }
    };
}

TEST(ParallelForces, parallelWorks)
{
    ASSERT_GT(std::thread::hardware_concurrency(), 1) << "this test only works on multithreaded systems";

    MultibodySystem system;
    SimbodyMatterSubsystem matter(system);
    GeneralForceSubsystem forces(system);

    for(int x = 0; x < 50; x++)
      Force::Custom custom(forces, new ParallelForceImpl());

    system.realizeTopology();
    State state = system.getDefaultState();
    system.realize(state, Stage::Dynamics);
}

TEST(ParallelForces, nonParallelWorks)
{
    MultibodySystem system;
    SimbodyMatterSubsystem matter(system);
    GeneralForceSubsystem forces(system);

    for(int x = 0; x < 50; x++)
      Force::Custom custom(forces, new NonParallelForceImpl());

    system.realizeTopology();
    State state = system.getDefaultState();
    system.realize(state, Stage::Dynamics);
}
