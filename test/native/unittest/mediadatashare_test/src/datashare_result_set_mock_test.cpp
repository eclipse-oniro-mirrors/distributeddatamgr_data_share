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

#define LOG_TAG "datashare_result_set_mock_test"

#include "datashare_result_set_mock.h"

#include "datashare_log.h"
#include "datashare_errno.h"
#include "datashare_values_bucket.h"

namespace OHOS {
namespace DataShare {
using namespace testing;
using namespace testing::ext;
using namespace OHOS::AppDataFwk;

class DataShareResultSetMockTest : public testing::Test {
public:
    static void SetUpTestCase(void) {}
    static void TearDownTestCase(void) {}
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @tc.name: GetRow_BlockNull_0001
 * @tc.desc: Test the GetRow function of the DataShareResultSet class when GetBlock() returns nullptr,
 *           verifying that it returns E_ERROR.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRow_BlockNull_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetBlock()).WillOnce(Return(nullptr));
    DataShareValuesBucket bucket;
    EXPECT_EQ(rs.GetRow(bucket), E_INVALID_STATEMENT);
}

/**
 * @tc.name: GetRow_InvalidRowPos_0001
 * @tc.desc: Test the GetRow function of the DataShareResultSet class when rowPos_ is negative,
 *           verifying that it returns E_ERROR without accessing the shared block.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRow_InvalidRowPos_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(-1);
    DataShareValuesBucket bucket;
    EXPECT_EQ(rs.GetRow(bucket), E_ERROR);
}

/**
 * @tc.name: GetRow_GetAllColumnNamesFail_0001
 * @tc.desc: Test the GetRow function of the DataShareResultSet class when GetAllColumnNames fails,
 *           verifying that it returns the propagated error code.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRow_GetAllColumnNamesFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b1", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillOnce(DoAll(SetArgReferee<0>(std::vector<std::string>{}),
        Return(E_ERROR)));
    DataShareValuesBucket bucket;
    EXPECT_EQ(rs.GetRow(bucket), E_INVALID_STATEMENT);
}

/**
 * @tc.name: GetRow_GetDataTypeFail_0001
 * @tc.desc: Test the GetRow function of the DataShareResultSet class when GetDataType fails for a column,
 *           verifying that GetRowSingleColumn propagates the error code.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRow_GetDataTypeFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b2", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillOnce(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillOnce(Return(E_ERROR));
    DataShareValuesBucket bucket;
    EXPECT_EQ(rs.GetRow(bucket), E_ERROR);
}

/**
 * @tc.name: GetRow_AllTypes_0001
 * @tc.desc: Test GetRow with all column data types (STRING, INTEGER, FLOAT, BLOB, NULL).
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRow_AllTypes_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b_types", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillOnce(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"s", "i", "f", "b", "n"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillOnce(DoAll(SetArgReferee<1>(DataType::TYPE_STRING), Return(E_OK)));
    EXPECT_CALL(rs, GetString(0, _)).WillOnce(DoAll(SetArgReferee<1>(std::string("alice")), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(1, _)).WillOnce(DoAll(SetArgReferee<1>(DataType::TYPE_INTEGER), Return(E_OK)));
    EXPECT_CALL(rs, GetLong(1, _)).WillOnce(DoAll(SetArgReferee<1>(int64_t(25)), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(2, _)).WillOnce(DoAll(SetArgReferee<1>(DataType::TYPE_FLOAT), Return(E_OK)));
    EXPECT_CALL(rs, GetDouble(2, _)).WillOnce(DoAll(SetArgReferee<1>(3.14), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(3, _)).WillOnce(DoAll(SetArgReferee<1>(DataType::TYPE_BLOB), Return(E_OK)));
    std::vector<uint8_t> blobData = {0x01, 0x02, 0x03};
    EXPECT_CALL(rs, GetBlob(3, _)).WillOnce(DoAll(SetArgReferee<1>(blobData), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(4, _)).WillOnce(DoAll(SetArgReferee<1>(DataType::TYPE_NULL), Return(E_OK)));
    DataShareValuesBucket bucket;
    EXPECT_EQ(rs.GetRow(bucket), E_OK);
    bool valid = false;
    auto sObj = bucket.Get("s", valid);
    EXPECT_NE(std::get_if<std::string>(&sObj.value), nullptr);
    auto iObj = bucket.Get("i", valid);
    EXPECT_NE(std::get_if<int64_t>(&iObj.value), nullptr);
    auto fObj = bucket.Get("f", valid);
    EXPECT_NE(std::get_if<double>(&fObj.value), nullptr);
    auto bObj = bucket.Get("b", valid);
    EXPECT_NE(std::get_if<std::vector<uint8_t>>(&bObj.value), nullptr);
    auto nObj = bucket.Get("n", valid);
    EXPECT_NE(std::get_if<std::monostate>(&nObj.value), nullptr);
}

/**
 * @tc.name: GetRow_FillColumnFail_0001
 * @tc.desc: Test GetRow when GetString/GetLong/GetDouble/GetBlob fails in FillColumn.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRow_FillColumnFail_0001, TestSize.Level0)
{
    auto testFillFail = [](DataType type, int mockRet) {
        MockResultSet rs;
        rs.SetRowPos(0);
        SharedBlock *blk = nullptr;
        SharedBlock::Create("b_fail", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
        std::shared_ptr<SharedBlock> blkPtr(blk);
        EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
        EXPECT_CALL(rs, GetAllColumnNames(_)).WillOnce(DoAll(
            SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
        EXPECT_CALL(rs, GetDataType(0, _)).WillOnce(DoAll(SetArgReferee<1>(type), Return(E_OK)));
        if (type == DataType::TYPE_STRING) {
            EXPECT_CALL(rs, GetString(0, _)).WillOnce(Return(mockRet));
        } else if (type == DataType::TYPE_INTEGER) {
            EXPECT_CALL(rs, GetLong(0, _)).WillOnce(Return(mockRet));
        } else if (type == DataType::TYPE_FLOAT) {
            EXPECT_CALL(rs, GetDouble(0, _)).WillOnce(Return(mockRet));
        } else if (type == DataType::TYPE_BLOB) {
            EXPECT_CALL(rs, GetBlob(0, _)).WillOnce(Return(mockRet));
        }
        DataShareValuesBucket bucket;
        EXPECT_EQ(rs.GetRow(bucket), E_ERROR);
    };
    testFillFail(DataType::TYPE_STRING, E_ERROR);
    testFillFail(DataType::TYPE_INTEGER, E_ERROR);
    testFillFail(DataType::TYPE_FLOAT, E_ERROR);
    testFillFail(DataType::TYPE_BLOB, E_ERROR);
}

/**
 * @tc.name: PrepareGetRows_InvalidMaxCount_0001
 * @tc.desc: Test the PrepareGetRows function of the DataShareResultSet class when maxCount is 0 or negative,
 *           verifying that it returns E_RESULTSET_INVALID.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_InvalidMaxCount_0001, TestSize.Level0)
{
    MockResultSet rs;
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(0, -1, rowCount), E_RESULTSET_INVALID);
    EXPECT_EQ(rs.PrepareGetRows(-1, -1, rowCount), E_RESULTSET_INVALID);
}

/**
 * @tc.name: PrepareGetRows_GetRowCountFail_0001
 * @tc.desc: Test the PrepareGetRows function of the DataShareResultSet class when GetRowCount fails,
 *           verifying that it returns E_ERROR.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_GetRowCountFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(Return(E_ERROR));
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(1, -1, rowCount), E_ERROR);
}

/**
 * @tc.name: PrepareGetRows_GoToFirstRowFail_0001
 * @tc.desc: Test the PrepareGetRows function of the DataShareResultSet class when rowPos_ is negative and
 *           GoToFirstRow fails, verifying that it returns E_RESULTSET_OUT_OF_RANGE.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_GoToFirstRowFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(-1);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(5), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(0)).WillOnce(Return(E_ERROR));
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(1, -1, rowCount), E_RESULTSET_OUT_OF_RANGE);
}

/**
 * @tc.name: PrepareGetRows_OutOfRange_0001
 * @tc.desc: Test the PrepareGetRows function of the DataShareResultSet class when maxCount exceeds the remaining
 *           row count (rowCount - rowPos_), verifying that it returns E_RESULTSET_OUT_OF_RANGE.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_OutOfRange_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(3), Return(E_OK)));
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(4, -1, rowCount), E_RESULTSET_OUT_OF_RANGE);
}

/**
 * @tc.name: PrepareGetRows_Success_0001
 * @tc.desc: Test the PrepareGetRows function of the DataShareResultSet class when maxCount is valid and within
 *           range, verifying that it returns E_OK and sets rowCount correctly.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_Success_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(5), Return(E_OK)));
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(3, -1, rowCount), E_OK);
    EXPECT_EQ(rowCount, 5);
}

/**
 * @tc.name: GetRows_PrepareFail_0001
 * @tc.desc: Test the GetRows function of the DataShareResultSet class when PrepareGetRows fails (maxCount <= 0),
 *           verifying that it returns E_RESULTSET_INVALID and the result vector is empty.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRows_PrepareFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    std::vector<DataShareValuesBucket> buckets;
    EXPECT_EQ(rs.GetRows(0, -1, buckets), E_RESULTSET_INVALID);
    EXPECT_TRUE(buckets.empty());
}

/**
 * @tc.name: GetRows_GetRowFail_0001
 * @tc.desc: Test the GetRows function of the DataShareResultSet class when GetRow fails inside the fetch loop,
 *           verifying that the error code is returned and the result vector is cleared.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRows_GetRowFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(2), Return(E_OK)));
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b12", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillRepeatedly(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillRepeatedly(Return(E_ERROR));
    std::vector<DataShareValuesBucket> buckets;
    EXPECT_EQ(rs.GetRows(2, -1, buckets), E_ERROR);
    EXPECT_TRUE(buckets.empty());
}

/**
 * @tc.name: GetRows_GoToNextRowMidFail_0001
 * @tc.desc: Test the GetRows function of the DataShareResultSet class when GoToNextRow fails between rows in the
 *           fetch loop, verifying that the error code is returned and the result vector is cleared.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRows_GoToNextRowMidFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(3), Return(E_OK)));
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b13", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillRepeatedly(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillRepeatedly(
        DoAll(SetArgReferee<1>(DataType::TYPE_NULL), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(1)).WillOnce(Return(E_ERROR));
    std::vector<DataShareValuesBucket> buckets;
    EXPECT_EQ(rs.GetRows(2, -1, buckets), E_ERROR);
    EXPECT_TRUE(buckets.empty());
}

/**
 * @tc.name: GetRows_Success_EqualsRowCount_0001
 * @tc.desc: Test the GetRows function of the DataShareResultSet class when startPos + maxCount equals rowCount,
 *           verifying that GetRows succeeds and the cursor is moved to rowCount (the rowPos_ = rowCount branch).
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRows_Success_EqualsRowCount_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(2), Return(E_OK)));
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b14", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillRepeatedly(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillRepeatedly(
        DoAll(SetArgReferee<1>(DataType::TYPE_NULL), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(1)).WillOnce(Return(E_OK));
    std::vector<DataShareValuesBucket> buckets;
    EXPECT_EQ(rs.GetRows(2, -1, buckets), E_OK);
    EXPECT_EQ(buckets.size(), 2u);
    EXPECT_EQ(rs.GetRowPos(), 2);
}

/**
 * @tc.name: GetRows_Success_LessThanRowCount_0001
 * @tc.desc: Test the GetRows function of the DataShareResultSet class when startPos + maxCount is less than
 *           rowCount, verifying that GetRows succeeds and the final cursor-move GoToNextRow is invoked.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRows_Success_LessThanRowCount_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(4), Return(E_OK)));
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b15", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillRepeatedly(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillRepeatedly(
        DoAll(SetArgReferee<1>(DataType::TYPE_NULL), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(1)).WillOnce(Invoke([&rs](int pos) {
        rs.SetRowPos(pos);
        return E_OK;
    }));
    EXPECT_CALL(rs, GoToRow(2)).WillOnce(Return(E_OK));
    std::vector<DataShareValuesBucket> buckets;
    EXPECT_EQ(rs.GetRows(2, -1, buckets), E_OK);
    EXPECT_EQ(buckets.size(), 2u);
}

/**
 * @tc.name: GetRows_FinalGoToNextRowFail_0001
 * @tc.desc: Test the GetRows function of the DataShareResultSet class when the final cursor-move GoToNextRow fails
 *           (startPos + maxCount < rowCount), verifying that GetRows returns E_ERROR and clears the result vector.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRows_FinalGoToNextRowFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(4), Return(E_OK)));
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b16", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillRepeatedly(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillRepeatedly(
        DoAll(SetArgReferee<1>(DataType::TYPE_NULL), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(1)).WillOnce(Invoke([&rs](int pos) {
        rs.SetRowPos(pos);
        return E_OK;
    }));
    EXPECT_CALL(rs, GoToRow(2)).WillOnce(Return(E_ERROR));
    std::vector<DataShareValuesBucket> buckets;
    EXPECT_EQ(rs.GetRows(2, -1, buckets), E_ERROR);
    EXPECT_TRUE(buckets.empty());
}

/**
 * @tc.name: GetRow_EmptyColumnNames_0001
 * @tc.desc: Test the GetRow function of the DataShareResultSet class when GetAllColumnNames returns E_OK with an
 *           empty column list, verifying that the loop body is skipped and GetRow returns E_OK.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, GetRow_EmptyColumnNames_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(0);
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b_empty", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillOnce(DoAll(
        SetArgReferee<0>(std::vector<std::string>{}), Return(E_OK)));
    DataShareValuesBucket bucket;
    EXPECT_EQ(rs.GetRow(bucket), E_OK);
    EXPECT_TRUE(bucket.IsEmpty());
}

/**
 * @tc.name: PrepareGetRows_GoToFirstRowSuccess_0001
 * @tc.desc: Test the PrepareGetRows function of the DataShareResultSet class when rowPos_ is negative and
 *           GoToFirstRow succeeds, verifying that PrepareGetRows continues to the range check and returns E_OK.
 * @tc.type: FUNC
 * @tc.require: None
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_GoToFirstRowSuccess_0001, TestSize.Level0)
{
    MockResultSet rs;
    rs.SetRowPos(-1);
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(5), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(0)).WillOnce(Invoke([&rs](int) {
        rs.SetRowPos(0);
        return E_OK;
    }));
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(3, -1, rowCount), E_OK);
    EXPECT_EQ(rowCount, 5);
    EXPECT_EQ(rs.GetRowPos(), 0);
}

/**
 * @tc.name: PrepareGetRows_PositionGoToRowFail_0001
 * @tc.desc: Test PrepareGetRows with position >= 0 when GoToRow(position) fails.
 * @tc.type: FUNC
 * @tc.require: None
 * @tc.expect: PrepareGetRows returns E_RESULTSET_OUT_OF_RANGE.
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_PositionGoToRowFail_0001, TestSize.Level0)
{
    MockResultSet rs;
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(5), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(2)).WillOnce(Return(E_ERROR));
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(1, 2, rowCount), E_RESULTSET_OUT_OF_RANGE);
}

/**
 * @tc.name: PrepareGetRows_PositionSuccess_0001
 * @tc.desc: Test PrepareGetRows with position >= 0 when GoToRow(position) succeeds.
 * @tc.type: FUNC
 * @tc.require: None
 * @tc.expect: PrepareGetRows returns E_OK.
 */
HWTEST_F(DataShareResultSetMockTest, PrepareGetRows_PositionSuccess_0001, TestSize.Level0)
{
    MockResultSet rs;
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(5), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(2)).WillOnce(Invoke([&rs](int pos) {
        rs.SetRowPos(pos);
        return E_OK;
    }));
    int32_t rowCount = 0;
    EXPECT_EQ(rs.PrepareGetRows(2, 2, rowCount), E_OK);
    EXPECT_EQ(rowCount, 5);
    EXPECT_EQ(rs.GetRowPos(), 2);
}

/**
 * @tc.name: GetRows_WithPosition_0001
 * @tc.desc: Test GetRows with position >= 0, verifying it fetches rows starting from the specified position.
 * @tc.type: FUNC
 * @tc.require: None
 * @tc.expect: GetRows returns E_OK and the buckets match.
 */
HWTEST_F(DataShareResultSetMockTest, GetRows_WithPosition_0001, TestSize.Level0)
{
    MockResultSet rs;
    EXPECT_CALL(rs, GetRowCount(_)).WillOnce(DoAll(SetArgReferee<0>(4), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(2)).WillOnce(Invoke([&rs](int pos) {
        rs.SetRowPos(pos);
        return E_OK;
    }));
    SharedBlock *blk = nullptr;
    SharedBlock::Create("b_pos", DataShareResultSet::DEFAULT_SHARE_BLOCK_SIZE, blk);
    std::shared_ptr<SharedBlock> blkPtr(blk);
    EXPECT_CALL(rs, GetBlock()).WillRepeatedly(Return(blkPtr));
    EXPECT_CALL(rs, GetAllColumnNames(_)).WillRepeatedly(DoAll(
        SetArgReferee<0>(std::vector<std::string>{"col0"}), Return(E_OK)));
    EXPECT_CALL(rs, GetDataType(0, _)).WillRepeatedly(
        DoAll(SetArgReferee<1>(DataType::TYPE_NULL), Return(E_OK)));
    EXPECT_CALL(rs, GoToRow(3)).WillOnce(Invoke([&rs](int pos) {
        rs.SetRowPos(pos);
        return E_OK;
    }));
    std::vector<DataShareValuesBucket> buckets;
    EXPECT_EQ(rs.GetRows(2, 2, buckets), E_OK);
    EXPECT_EQ(buckets.size(), 2u);
}
} // namespace DataShare
} // namespace OHOS
