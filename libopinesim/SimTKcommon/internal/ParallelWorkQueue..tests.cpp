#include "ParallelWorkQueue.h"

#include <SimTKcommon/internal/Array.h>

#include <gtest/gtest.h>

#include <iostream>

#define ASSERT(cond) {SimTK_ASSERT_ALWAYS(cond, "Assertion failed");}

using std::cout;
using std::endl;
using namespace SimTK;
using namespace std;

namespace
{
    class SetFlagTask : public ParallelWorkQueue::Task {
    public:
        SetFlagTask(Array_<int>& flags, int index) : flags(flags), index(index) {
        }
        void execute() override {
            ASSERT(!flags[index]);
            flags[index] = true;
        }
    private:
        Array_<int>& flags;
        int index;
    };
}

TEST(ParallelWorkQueue, ParallelExecution)
{
    const int numFlags = 500;
    Array_<int> flags(numFlags, false);
    ParallelWorkQueue queue(10);
    for (int i = 0; i < numFlags-10; i++)
        queue.addTask(new SetFlagTask(flags, i));
    queue.flush();
    for (int i = 0; i < numFlags; i++)
        ASSERT(flags[i] == (i < numFlags-10));
}
