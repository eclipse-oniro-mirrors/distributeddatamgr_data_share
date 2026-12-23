/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "datashare_uv_queue_test"

#include "datashare_uv_queue.h"

#include <gtest/gtest.h>

#include <chrono>
#include <cstdint>
#include <functional>

#include "datashare_log.h"

namespace OHOS {
namespace DataShare {
using namespace testing::ext;
using Clock = std::chrono::steady_clock;

constexpr int64_t CHECK_TIMEOUT_MILLISECOND = 2000;
constexpr int64_t TIMEOUT_TOLERANCE_MILLISECOND = 600;
constexpr int64_t DELAY_MILLISECOND = 20;
constexpr int64_t DELAY_TOLERANCE_MILLISECOND = 380;
constexpr int64_t IMMEDIATE_LIMIT_MILLISECOND = 100;
constexpr int64_t CALLS_UPPER_BOUND = 2100;
constexpr int64_t TRUE_AFTER_CALLS = 5;
constexpr int64_t IMMEDIATE_TRUE_TOTAL_CALLS = 2;
constexpr int64_t TRUE_AFTER_CALLS_TOTAL_CALLS = 6;

class DataShareUvQueueTest : public testing::Test {
public:
    static void SetUpTestCase(void)
    {
    }
    static void TearDownTestCase(void)
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
};

static int64_t ElapsedMilliseconds(const Clock::time_point &start)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - start).count();
}

/**
 * @tc.name: DataShareUvQueue_CheckFuncAndExec_NullFunc_Test_001
 * @tc.desc: Verify CheckFuncAndExec returns immediately without calling retFunc when an empty function is given.
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. DataShareUvQueue can be instantiated with the default constructor (no napi_env required by
       CheckFuncAndExec).
 * @tc.step:
    1. Create a DataShareUvQueue instance with the default constructor.
    2. Call CheckFuncAndExec with a null BoolFunc and measure the elapsed time with a steady clock.
 * @tc.expect:
    1. CheckFuncAndExec returns in less than 100 milliseconds.
 */
HWTEST_F(DataShareUvQueueTest, DataShareUvQueue_CheckFuncAndExec_NullFunc_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_NullFunc_Test_001::Start");

    DataShareUvQueue uvQueue;
    auto start = Clock::now();
    uvQueue.CheckFuncAndExec(nullptr);
    EXPECT_LT(ElapsedMilliseconds(start), IMMEDIATE_LIMIT_MILLISECOND);

    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_NullFunc_Test_001::End");
}

/**
 * @tc.name: DataShareUvQueue_CheckFuncAndExec_ImmediateTrue_Test_001
 * @tc.desc: Verify CheckFuncAndExec returns promptly when retFunc returns true on the first call, and retFunc is
 *           invoked exactly twice (once in the while condition and once in the final result check).
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. DataShareUvQueue can be instantiated with the default constructor.
    2. A retFunc that counts invocations and always returns true can be created.
 * @tc.step:
    1. Create a DataShareUvQueue instance.
    2. Call CheckFuncAndExec with a retFunc that always returns true and counts invocations.
    3. Record the elapsed time and the invocation count.
 * @tc.expect:
    1. CheckFuncAndExec returns in less than 100 milliseconds.
    2. retFunc is invoked exactly 2 times.
 */
HWTEST_F(DataShareUvQueueTest, DataShareUvQueue_CheckFuncAndExec_ImmediateTrue_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_ImmediateTrue_Test_001::Start");

    DataShareUvQueue uvQueue;
    int64_t calls = 0;
    auto retFunc = [&calls]() {
        calls++;
        return true;
    };
    auto start = Clock::now();
    uvQueue.CheckFuncAndExec(retFunc);
    EXPECT_LT(ElapsedMilliseconds(start), IMMEDIATE_LIMIT_MILLISECOND);
    EXPECT_EQ(calls, IMMEDIATE_TRUE_TOTAL_CALLS);

    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_ImmediateTrue_Test_001::End");
}

/**
 * @tc.name: DataShareUvQueue_CheckFuncAndExec_TrueAfterNCalls_Test_001
 * @tc.desc: Verify CheckFuncAndExec polls about once per millisecond and exits as soon as retFunc returns true,
 *           with the final result check invoking retFunc once more.
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. DataShareUvQueue can be instantiated with the default constructor.
    2. A retFunc that counts invocations and returns true from the 5th invocation can be created.
 * @tc.step:
    1. Create a DataShareUvQueue instance.
    2. Call CheckFuncAndExec with a retFunc that returns true after being invoked 5 times.
    3. Record the elapsed time and the invocation count.
 * @tc.expect:
    1. CheckFuncAndExec returns in less than 100 milliseconds (about 4 sleep intervals of 1 millisecond).
    2. retFunc is invoked exactly 6 times (5 in the while condition, 1 in the final result check).
 */
HWTEST_F(DataShareUvQueueTest, DataShareUvQueue_CheckFuncAndExec_TrueAfterNCalls_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_TrueAfterNCalls_Test_001::Start");

    DataShareUvQueue uvQueue;
    int64_t calls = 0;
    auto retFunc = [&calls]() {
        calls++;
        return calls >= TRUE_AFTER_CALLS;
    };
    auto start = Clock::now();
    uvQueue.CheckFuncAndExec(retFunc);
    EXPECT_LT(ElapsedMilliseconds(start), IMMEDIATE_LIMIT_MILLISECOND);
    EXPECT_EQ(calls, TRUE_AFTER_CALLS_TOTAL_CALLS);

    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_TrueAfterNCalls_Test_001::End");
}

/**
 * @tc.name: DataShareUvQueue_CheckFuncAndExec_DelayedTrue_Test_001
 * @tc.desc: Verify CheckFuncAndExec exits as soon as retFunc returns true within the 2 second deadline, instead of
 *           waiting for the whole timeout.
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. DataShareUvQueue can be instantiated with the default constructor.
    2. A retFunc that returns true only after 20 milliseconds have elapsed can be created with a steady clock.
 * @tc.step:
    1. Create a DataShareUvQueue instance.
    2. Call CheckFuncAndExec with a retFunc that returns true after 20 milliseconds.
    3. Record the elapsed time and the invocation count.
 * @tc.expect:
    1. The elapsed time is at least 20 milliseconds and less than 400 milliseconds (far below the 2 second
       deadline).
    2. retFunc is invoked more than once and no more than 2100 times.
 */
HWTEST_F(DataShareUvQueueTest, DataShareUvQueue_CheckFuncAndExec_DelayedTrue_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_DelayedTrue_Test_001::Start");

    DataShareUvQueue uvQueue;
    int64_t calls = 0;
    auto start = Clock::now();
    auto retFunc = [&calls, &start]() {
        calls++;
        return ElapsedMilliseconds(start) >= DELAY_MILLISECOND;
    };
    uvQueue.CheckFuncAndExec(retFunc);
    int64_t elapsed = ElapsedMilliseconds(start);
    EXPECT_GE(elapsed, DELAY_MILLISECOND);
    EXPECT_LT(elapsed, DELAY_MILLISECOND + DELAY_TOLERANCE_MILLISECOND);
    EXPECT_GT(calls, 1);
    EXPECT_LE(calls, CALLS_UPPER_BOUND);

    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_DelayedTrue_Test_001::End");
}

/**
 * @tc.name: DataShareUvQueue_CheckFuncAndExec_Timeout_Test_001
 * @tc.desc: Verify CheckFuncAndExec bounded by the absolute steady clock deadline when retFunc never returns
 *           true: the total wall time stays close to 2 seconds even if each wakeup is delayed, and the polling
 *           interval is about 1 millisecond.
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. DataShareUvQueue can be instantiated with the default constructor.
    2. A retFunc that always returns false can be created.
 * @tc.step:
    1. Create a DataShareUvQueue instance.
    2. Call CheckFuncAndExec with a retFunc that always returns false.
    3. Record the elapsed time and the invocation count.
 * @tc.expect:
    1. The elapsed time is at least 2000 milliseconds (the deadline is fully honored).
    2. The elapsed time is less than 2600 milliseconds (the deadline is wall-clock bounded and never inflated
       by accumulated wakeup latency).
    3. retFunc is invoked at least once and no more than 2100 times (one poll per millisecond at most).
 */
HWTEST_F(DataShareUvQueueTest, DataShareUvQueue_CheckFuncAndExec_Timeout_Test_001, TestSize.Level1)
{
    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_Timeout_Test_001::Start");

    DataShareUvQueue uvQueue;
    int64_t calls = 0;
    auto retFunc = [&calls]() {
        calls++;
        return false;
    };
    auto start = Clock::now();
    uvQueue.CheckFuncAndExec(retFunc);
    int64_t elapsed = ElapsedMilliseconds(start);
    EXPECT_GE(elapsed, CHECK_TIMEOUT_MILLISECOND);
    EXPECT_LT(elapsed, CHECK_TIMEOUT_MILLISECOND + TIMEOUT_TOLERANCE_MILLISECOND);
    EXPECT_GT(calls, 0);
    EXPECT_LE(calls, CALLS_UPPER_BOUND);

    LOG_INFO("DataShareUvQueue_CheckFuncAndExec_Timeout_Test_001::End");
}
} // namespace DataShare
} // namespace OHOS
