/* -------------------------------------------------------------------------- *
 *                        Simbody(tm): SimTKmath                              *
 * -------------------------------------------------------------------------- *
 * This is part of the SimTK biosimulation toolkit originating from           *
 * Simbios, the NIH National Center for Physics-Based Simulation of           *
 * Biological Structures at Stanford, funded under the NIH Roadmap for        *
 * Medical Research, grant U54 GM072970. See https://simtk.org/home/simbody.  *
 *                                                                            *
 * Portions copyright (c) 2006-12 Stanford University and the Authors.        *
 * Authors: Michael Sherman, Peter Eastman                                    *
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

#include <libopinesim/tests/simmath/PendulumSystem.h>
#include <SimTKcommon/internal/EventReporter.h>
#include <simmath/RungeKuttaMersonIntegrator.h>
#include <SimTKcommon/internal/EventHandler.h>
#include <simmath/TimeStepper.h>

#include <gtest/gtest.h>

#define ASSERT(cond) {SimTK_ASSERT_ALWAYS(cond, "Assertion failed");}

using namespace SimTK;

using std::printf;
using std::cout;
using std::endl;

namespace
{
    class ZeroVelocityHandler : public TriggeredEventHandler {
    public:
        mutable int eventCount = 0;
        mutable Real lastEventTime = 0.0;
        ZeroVelocityHandler(PendulumSystem& pendulum) : TriggeredEventHandler(Stage::Velocity), pendulum(pendulum) {
            getTriggerInfo().setTriggerOnFallingSignTransition(false);
        }
        Real getValue(const State& state) const override {
            return state.getU(pendulum.getGuts().getSubsysIndex())[0];
        }
        void handleEvent(State& state, Real accuracy, bool& shouldTerminate) const override {

            // This should be triggered when the pendulum reaches its farthest point in the
            // negative direction: q == -1, u == 0.

            Real q = state.getQ(pendulum.getGuts().getSubsysIndex())[0];
            Real u = state.getU(pendulum.getGuts().getSubsysIndex())[0];
            ASSERT(std::abs(q+1.0) < 0.05);
            ASSERT(std::abs(u) < 0.01);
            ASSERT(state.getTime() > lastEventTime);
            eventCount++;
            lastEventTime = state.getTime();
        }
    private:
        PendulumSystem& pendulum;
    };

    class PeriodicHandler : public ScheduledEventHandler {
    public:
        mutable int eventCount = 0;
        mutable Real lastEventTime = 0.0;
        Real getNextEventTime(const State&, bool includeCurrentTime) const override {
            return lastEventTime+1.5;
        }
        void handleEvent(State& state, Real accuracy, bool& shouldTerminate) const override {

            // This should be triggered every 1.5 time units.

            ASSERT(state.getTime() == lastEventTime+1.5);
            eventCount++;
            lastEventTime = state.getTime();
        }
    };

    class ZeroPositionReporter : public TriggeredEventReporter {
    public:
        mutable int eventCount = 0;
        mutable Real lastEventTime = 0.0;
        ZeroPositionReporter(PendulumSystem& pendulum) : TriggeredEventReporter(Stage::Velocity), pendulum(pendulum) {
        }
        Real getValue(const State& state) const override {
            return state.getQ(pendulum.getGuts().getSubsysIndex())[0];
        }
        void handleEvent(const State& state) const override {

            // This should be triggered when the pendulum crosses q == 0.

            Real q = state.getQ(pendulum.getGuts().getSubsysIndex())[0];
            ASSERT(std::abs(q) < 0.01);
            ASSERT(state.getTime() > lastEventTime);
            eventCount++;
            lastEventTime = state.getTime();
        }
    private:
        PendulumSystem& pendulum;
    };

    class PeriodicReporter : public ScheduledEventReporter {
    public:
        mutable int eventCount = 0;
        mutable Real lastEventTime = 0.5;
        Real getNextEventTime(const State&, bool includeCurrentTime) const override {
            return lastEventTime*2;
        }
        void handleEvent(const State& state) const override {

            // This should be triggered every 1.5 time units.

            ASSERT(state.getTime() == lastEventTime*2);
            eventCount++;
            lastEventTime = state.getTime();
        }
    };
}

TEST(TimeStepper, works)
{
    PendulumSystem sys;
    ZeroVelocityHandler* zeroVelocityHandler = new ZeroVelocityHandler{sys};
    sys.addEventHandler(zeroVelocityHandler);
    PeriodicHandler* periodicHandler = new PeriodicHandler{};
    sys.addEventHandler(periodicHandler);
    ZeroPositionReporter* zeroPositionReporter = new ZeroPositionReporter{sys};
    sys.addEventReporter(zeroPositionReporter);
    PeriodicReporter* periodicReporter = new PeriodicReporter{};
    sys.addEventReporter(periodicReporter);
    sys.realizeTopology();

    RungeKuttaMersonIntegrator integ(sys);

    const Real t0=0;
    const Real qi[] = {1,0}; // (x,y)=(1,0)
    const Real ui[] = {0,0}; // v=0
    const Vector q0(2, qi);
    const Vector u0(2, ui);

    sys.setDefaultMass(10);
    sys.setDefaultTimeAndState(t0, q0, u0);

    integ.setAccuracy(1e-2);
    integ.setConstraintTolerance(1e-4);

    const Real tFinal = 20.003;
    const Real hReport = 1.;

    integ.setFinalTime(tFinal);

    TimeStepper ts(sys);
    ts.setIntegrator(integ);
    ts.initialize(sys.getDefaultState());
    ASSERT(ts.getTime() == 0.0);
    ts.stepTo(10.0);
    ASSERT(ts.getTime() == 10.0);
    ts.stepTo(50.0);
    ASSERT(ts.getTime() == tFinal);
    ASSERT(integ.getTerminationReason() == Integrator::ReachedFinalTime);
    ASSERT(zeroVelocityHandler->eventCount >= 10);
    ASSERT(periodicHandler->eventCount == (int) (ts.getTime()/1.5));
    ASSERT(zeroPositionReporter->eventCount > 10);
    ASSERT(periodicReporter->eventCount == (int) (std::log(ts.getTime())/std::log(2.0))+1);
}
