#include "Parallel2DExecutor.h"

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
    class SetFlagTask : public Parallel2DExecutor::Task {
    public:
        SetFlagTask(Array_<Array_<int> >& flags, int& count) : flags(flags), count(count) {
        }
        void execute(int i, int j) override {
            flags[i][j]++;
            localCount++;
        }
        void initialize() override {
            localCount = 0;
        }
        void finish() override {
            count += localCount;
        }
    private:
        Array_<Array_<int> >& flags;
        int& count;
        static thread_local int localCount;
    };

    /*static*/ thread_local int SetFlagTask::localCount = 0;

    void clearFlags(Array_<Array_<int> >& flags) {
        int numFlags = flags.size();
        for (int i = 0; i < numFlags; ++i) {
            flags[i].resize(numFlags);
            for (int j = 0; j < numFlags; ++j)
                flags[i][j] = 0;
        }
    }
}

TEST(Parallel2DExecutor, parallelExecution)
{
    int numFlags = 100;
    Parallel2DExecutor executor(numFlags);
    Array_<Array_<int> > flags(numFlags);
    clearFlags(flags);
    for (int iter = 0; iter < 100; ++iter) {
        int count = 0;
        SetFlagTask task(flags, count);
        executor.execute(task, Parallel2DExecutor::FullMatrix);
        ASSERT(count == numFlags*numFlags);
        for (int i = 0; i < numFlags; ++i)
            for (int j = 0; j < numFlags; ++j)
                ASSERT(flags[i][j] == iter+1);
    }
    clearFlags(flags);
    for (int iter = 0; iter < 100; ++iter) {
        int count = 0;
        SetFlagTask task(flags, count);
        executor.execute(task, Parallel2DExecutor::HalfMatrix);
        ASSERT(count == numFlags*(numFlags-1)/2);
        for (int i = 0; i < numFlags; ++i)
            for (int j = 0; j < numFlags; ++j)
                ASSERT(flags[i][j] == (j < i ? iter+1 : 0));
    }
    clearFlags(flags);
    for (int iter = 0; iter < 100; ++iter) {
        int count = 0;
        SetFlagTask task(flags, count);
        executor.execute(task, Parallel2DExecutor::HalfPlusDiagonal);
        ASSERT(count == numFlags*(numFlags+1)/2);
        for (int i = 0; i < numFlags; ++i)
            for (int j = 0; j < numFlags; ++j)
                ASSERT(flags[i][j] == (j <= i ? iter+1 : 0));
    }
}

TEST(Parallel2DExecutor, singleThreadedExecution)
{
    int numFlags = 100;
    Parallel2DExecutor executor(numFlags, 1);
    Array_<Array_<int> > flags(numFlags);
    int count = 0;
    SetFlagTask task(flags, count);
    clearFlags(flags);
    executor.execute(task, Parallel2DExecutor::FullMatrix);
    ASSERT(count == numFlags*numFlags);
    for (int i = 0; i < numFlags; ++i)
        for (int j = 0; j < numFlags; ++j)
            ASSERT(flags[i][j] == 1);
    count = 0;
    clearFlags(flags);
    executor.execute(task, Parallel2DExecutor::HalfMatrix);
    ASSERT(count == numFlags*(numFlags-1)/2);
    for (int i = 0; i < numFlags; ++i)
        for (int j = 0; j < numFlags; ++j)
            ASSERT(flags[i][j] == (j < i ? 1 : 0));
    count = 0;
    clearFlags(flags);
    executor.execute(task, Parallel2DExecutor::HalfPlusDiagonal);
    ASSERT(count == numFlags*(numFlags+1)/2);
    for (int i = 0; i < numFlags; ++i)
        for (int j = 0; j < numFlags; ++j)
            ASSERT(flags[i][j] == (j <= i ? 1 : 0));
}
