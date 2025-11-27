#include "ParallelExecutor.h"

#include <SimTKcommon/Testing.h>

#include <gtest/gtest.h>

#include <iostream>

#define ASSERT(cond) {SimTK_ASSERT_ALWAYS(cond, "Assertion failed");}

using std::cout;
using std::endl;
using namespace SimTK;
using namespace std;

namespace
{
    bool isParallel;

    class SetFlagTask : public ParallelExecutor::Task {
    public:
        SetFlagTask(Array_<int>& flags, int& count) : flags(flags), count(count) {
        }
        void execute(int index) override {
            flags[index]++;
            localCount++;
            ASSERT(ParallelExecutor::isWorkerThread() == isParallel);
        }
        void initialize() override {
            localCount = 0;
            ASSERT(ParallelExecutor::isWorkerThread() == isParallel);
        }
        void finish() override {
            count += localCount;
            ASSERT(ParallelExecutor::isWorkerThread() == isParallel);
        }
    private:
        Array_<int>& flags;
        int& count;
        static thread_local int localCount;
    };

    /*static*/ thread_local int SetFlagTask::localCount = 0;
}

TEST(ParallelExecutor, execution)
{
    const int numFlags = 100;
    Array_<int> flags(numFlags);
    isParallel = (ParallelExecutor::getNumProcessors() > 1);
    ParallelExecutor executor;
    ASSERT(!ParallelExecutor::isWorkerThread());
    for (int i = 0; i < 100; ++i) {
        int count = 0;
        SetFlagTask task(flags, count);
        for (int j = 0; j < numFlags; ++j)
            flags[j] = 0;
        executor.execute(task, numFlags-10);
        ASSERT(count == numFlags-10);
        for (int j = 0; j < numFlags; ++j)
            ASSERT(flags[j] == (j < numFlags-10 ? 1 : 0));
    }
    ASSERT(!ParallelExecutor::isWorkerThread());
}

TEST(ParallelExecutor, singleThreaded)
{
    const int numFlags = 100;
    Array_<int> flags(numFlags);
    isParallel = false;
    ParallelExecutor executor(1); // Specify only a single thread.
    int count = 0;
    SetFlagTask task(flags, count);
    for (int j = 0; j < numFlags; ++j)
        flags[j] = 0;
    executor.execute(task, numFlags-10);
    ASSERT(count == numFlags-10);
    for (int j = 0; j < numFlags; ++j)
        ASSERT(flags[j] == (j < numFlags-10 ? 1 : 0));
}

TEST(ParallelExecutor, resizeThreads)
{
    for(int x = 1; x < 100; ++x)
    {
        ParallelExecutor executor(x);
        SimTK_TEST(executor.getMaxThreads() == x);
    }
}
