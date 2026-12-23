/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#define LOG_TAG "datashare_proxy_test"

#include "datashare_proxy.h"

#include <gtest/gtest.h>

#include "accesstoken_kit.h"
#include "data_ability_observer_interface.h"
#include "datashare_connection.h"
#include "datashare_errno.h"
#include "datashare_helper.h"
#include "datashare_itypes_utils.h"
#include "datashare_log.h"
#include "extension_manager_proxy.h"
#include "general_controller.h"
#include "general_controller_provider_impl.h"
#include "general_controller_service_impl.h"

namespace OHOS {
namespace DataShare {
using namespace testing::ext;
using namespace OHOS::AAFwk;
class DataShareProxyTest : public testing::Test {
public:
    static void SetUpTestCase(void);
    static void TearDownTestCase(void);
    void SetUp();
    void TearDown();
};

class RemoteObjectTest : public IRemoteObject {
public:
    explicit RemoteObjectTest(std::u16string descriptor) : IRemoteObject(descriptor) {}
    ~RemoteObjectTest() {}
    
    int32_t GetObjectRefCount()
    {
        return 0;
    }
    int SendRequest(uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option)
    {
        return 0;
    }
    bool AddDeathRecipient(const sptr<DeathRecipient> &recipient)
    {
        return true;
    }
    bool RemoveDeathRecipient(const sptr<DeathRecipient> &recipient)
    {
        return true;
    }
    int Dump(int fd, const std::vector<std::u16string> &args)
    {
        return 0;
    }
};

class IDataAbilityObserverTest : public DataAbilityObserverStub {
public:
    IDataAbilityObserverTest() {}
    ~IDataAbilityObserverTest()
    {}

    void OnChange()
    {
        GTEST_LOG_(INFO) << "OnChange enter";
    }
};

class NotifyChangeRemoteMock : public IRemoteObject {
public:
    explicit NotifyChangeRemoteMock(std::u16string descriptor) : IRemoteObject(descriptor) {}
    ~NotifyChangeRemoteMock() {}

    int32_t GetObjectRefCount()
    {
        return 0;
    }
    int SendRequest(uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option)
    {
        lastCode_ = code;
        lastFlags_ = option.GetFlags();
        lastInterfaceToken_ = data.ReadInterfaceToken();
        Uri uri("");
        ITypesUtil::Unmarshal(data, uri);
        lastUri_ = uri.ToString();
        callCount_++;
        return sendResult_;
    }
    bool AddDeathRecipient(const sptr<DeathRecipient> &recipient)
    {
        return true;
    }
    bool RemoveDeathRecipient(const sptr<DeathRecipient> &recipient)
    {
        return true;
    }
    int Dump(int fd, const std::vector<std::u16string> &args)
    {
        return 0;
    }

    void SetSendResult(int32_t sendResult)
    {
        sendResult_ = sendResult;
    }

    int32_t GetCallCount() const
    {
        return callCount_;
    }

    uint32_t GetLastCode() const
    {
        return lastCode_;
    }

    int32_t GetLastFlags() const
    {
        return lastFlags_;
    }

    std::u16string GetLastInterfaceToken() const
    {
        return lastInterfaceToken_;
    }

    std::string GetLastUri() const
    {
        return lastUri_;
    }

private:
    int32_t sendResult_ = 0;
    int32_t callCount_ = 0;
    uint32_t lastCode_ = 0;
    int32_t lastFlags_ = 0;
    std::u16string lastInterfaceToken_;
    std::string lastUri_;
};

std::string DATA_SHARE_URI = "datashare:///com.acts.datasharetest";

void DataShareProxyTest::SetUpTestCase(void) {}
void DataShareProxyTest::TearDownTestCase(void) {}
void DataShareProxyTest::SetUp(void) {}
void DataShareProxyTest::TearDown(void) {}

/**
 * @tc.name: DataShareProxy_RegisterObserverExtProvider_Test_001
 * @tc.desc: Verify the basic functionality of the RegisterObserverExtProvider method in DataShareProxy,
 *           including successful object initialization and correct return of the success code (E_OK = 0).
 * @tc.type: FUNC
 * @tc.precon:
    1. The test environment supports instantiation of DataShareConnection, DataShareProxy, IRemoteObject
       (RemoteObjectTest), and IDataAbilityObserverTest without initialization errors.
    2. Predefined constants are valid: DATA_SHARE_URI (test URI), tokenString (u"OHOS.DataShare.IDataShare"),
       and E_OK (0) is correctly defined as the success code.
    3. The DataShareConnection class allows assignment of the 'dataShareProxy_' member and provides the
       GetDataShareProxy method to retrieve the proxy instance.
 * @tc.step:
    1. Create an IRemoteObject instance (token) using RemoteObjectTest with the predefined tokenString.
    2. Create a DataShareConnection instance using the test URI (DATA_SHARE_URI) and the 'token' from step 1.
    3. Initialize a DataShareProxy instance (tokenProxy) with 'token', assign it to the 'dataShareProxy_'
       member of the DataShareConnection.
    4. Call DataShareConnection::GetDataShareProxy with DATA_SHARE_URI and 'token' to get the proxy instance,
       then verify it is not nullptr.
    5. Create an IDataAbilityObserverTest instance (dataObserver) and verify it is not nullptr.
    6. Call RegisterObserverExtProvider on the proxy with DATA_SHARE_URI, dataObserver, 'true', and {false},
       then record the return code.
 * @tc.expect:
    1. All created objects (token, DataShareConnection, tokenProxy, proxy, dataObserver) are not nullptr.
    2. The RegisterObserverExtProvider method returns 0 (E_OK), indicating successful execution.
 */
HWTEST_F(DataShareProxyTest, DataShareProxy_RegisterObserverExtProvider_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareProxy_RegisterObserverExtProvider_Test_001::Start");

    Uri uri(DATA_SHARE_URI);
    std::u16string tokenString = u"OHOS.DataShare.IDataShare";
    sptr<IRemoteObject> token = new (std::nothrow) RemoteObjectTest(tokenString);
    ASSERT_NE(token, nullptr);
    std::shared_ptr<DataShare::DataShareConnection> connection =
        std::make_shared<DataShare::DataShareConnection>(uri, token);
    ASSERT_NE(connection, nullptr);

    // get proxy not null
    std::shared_ptr<DataShareProxy> tokenProxy = std::make_shared<DataShareProxy>(token);
    ASSERT_NE(tokenProxy, nullptr);

    connection->dataShareProxy_ = tokenProxy;
    ASSERT_NE(connection->dataShareProxy_, nullptr);
    auto proxy = connection->GetDataShareProxy(uri, token);
    ASSERT_NE(proxy, nullptr);

    // Observer not null
    sptr<IDataAbilityObserverTest> dataObserver = new (std::nothrow) IDataAbilityObserverTest();
    ASSERT_NE(dataObserver, nullptr);
    // datashare_stub returns default 0(E_OK)
    int ret = proxy->RegisterObserverExtProvider(uri, dataObserver, true, { false });
    EXPECT_EQ(ret, 0);

    LOG_INFO("DataShareProxy_RegisterObserverExtProvider_Test_001::End");
}

/**
 * @tc.name: DataShareProxy_UnregisterObserverExtProvider_Test_001
 * @tc.desc: Verify the basic functionality of the UnregisterObserverExtProvider method in DataShareProxy,
 *           including successful object initialization and correct return of the success code (E_OK = 0).
 * @tc.type: FUNC
 * @tc.precon:
    1. The test environment supports instantiation of DataShareConnection, DataShareProxy, IRemoteObject
       (RemoteObjectTest), and IDataAbilityObserverTest without initialization errors.
    2. Predefined constants are valid: DATA_SHARE_URI (test URI), tokenString (u"OHOS.DataShare.IDataShare"),
       and E_OK (0) is correctly defined as the success code.
    3. The DataShareConnection class allows assignment of 'dataShareProxy_' and provides GetDataShareProxy
       to retrieve the proxy instance.
 * @tc.step:
    1. Create an IRemoteObject instance (token) using RemoteObjectTest with the predefined tokenString.
    2. Create a DataShareConnection instance using DATA_SHARE_URI and the 'token' from step 1.
    3. Initialize a DataShareProxy instance (tokenProxy) with 'token', assign it to
       DataShareConnection::dataShareProxy_.
    4. Call GetDataShareProxy with DATA_SHARE_URI and 'token' to get the proxy instance, verify it is not nullptr.
    5. Create an IDataAbilityObserverTest instance (dataObserver) and verify it is not nullptr.
    6. Call UnregisterObserverExtProvider on the proxy with DATA_SHARE_URI and dataObserver, then record the return
       code.
 * @tc.expect:
    1. All created objects (token, DataShareConnection, tokenProxy, proxy, dataObserver) are not nullptr.
    2. The UnregisterObserverExtProvider method returns 0 (E_OK), indicating successful execution.
 */
HWTEST_F(DataShareProxyTest, DataShareProxy_UnregisterObserverExtProvider_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareProxy_UnregisterObserverExtProvider_Test_001::Start");

    Uri uri(DATA_SHARE_URI);
    std::u16string tokenString = u"OHOS.DataShare.IDataShare";
    sptr<IRemoteObject> token = new (std::nothrow) RemoteObjectTest(tokenString);
    ASSERT_NE(token, nullptr);
    std::shared_ptr<DataShare::DataShareConnection> connection =
        std::make_shared<DataShare::DataShareConnection>(uri, token);
    ASSERT_NE(connection, nullptr);

    // get proxy not null
    std::shared_ptr<DataShareProxy> tokenProxy = std::make_shared<DataShareProxy>(token);
    ASSERT_NE(tokenProxy, nullptr);
    connection->dataShareProxy_ = tokenProxy;
    auto proxy = connection->GetDataShareProxy(uri, token);
    ASSERT_NE(proxy, nullptr);

    // observer  not null
    sptr<IDataAbilityObserverTest> dataObserver = new (std::nothrow) IDataAbilityObserverTest();
    ASSERT_NE(dataObserver, nullptr);
    // datashare_stub returns default 0(E_OK)
    int ret = proxy->UnregisterObserverExtProvider(uri, dataObserver);
    EXPECT_EQ(ret, 0);

    LOG_INFO("DataShareProxy_UnregisterObserverExtProvider_Test_001::End");
}

/**
 * @tc.name: DataShareProxy_NotifyChangeExtProvider_Test_001
 * @tc.desc: Verify the basic functionality of the NotifyChangeExtProvider method in DataShareProxy,
 *           including successful object initialization, ChangeInfo creation, and correct return of E_OK (0).
 * @tc.type: FUNC
 * @tc.precon:
    1. The test environment supports instantiation of DataShareConnection, DataShareProxy, IRemoteObject
       (RemoteObjectTest), and ChangeInfo without initialization errors.
    2. Predefined constants are valid: DATA_SHARE_URI (test URI), tokenString (u"OHOS.DataShare.IDataShare"),
       and E_OK (0) is correctly defined as the success code.
    3. The ChangeInfo class supports setting ChangeType (INSERT) and a URI list, and DataShareConnection
       provides GetDataShareProxy to retrieve the proxy.
 * @tc.step:
    1. Create an IRemoteObject instance (token) using RemoteObjectTest with the predefined tokenString.
    2. Create a DataShareConnection instance using DATA_SHARE_URI and the 'token' from step 1.
    3. Initialize a DataShareProxy instance (tokenProxy) with 'token', assign it to
       DataShareConnection::dataShareProxy_.
    4. Call GetDataShareProxy with DATA_SHARE_URI and 'token' to get the proxy instance, verify it is not nullptr.
    5. Create a ChangeInfo instance: set ChangeType to INSERT and URI list to {DATA_SHARE_URI}.
    6. Call NotifyChangeExtProvider on the proxy with the created ChangeInfo, then record the return code.
 * @tc.expect:
    1. All created objects (token, DataShareConnection, tokenProxy, proxy, ChangeInfo) are valid (non-null where
       applicable).
    2. The NotifyChangeExtProvider method returns 0 (E_OK), indicating successful execution.
 */
HWTEST_F(DataShareProxyTest, DataShareProxy_NotifyChangeExtProvider_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareProxy_NotifyChangeExtProvider_Test_001::Start");

    Uri uri(DATA_SHARE_URI);
    std::u16string tokenString = u"OHOS.DataShare.IDataShare";
    sptr<IRemoteObject> token = new (std::nothrow) RemoteObjectTest(tokenString);
    ASSERT_NE(token, nullptr);
    std::shared_ptr<DataShare::DataShareConnection> connection =
        std::make_shared<DataShare::DataShareConnection>(uri, token);
    ASSERT_NE(connection, nullptr);

    // get proxy not null
    std::shared_ptr<DataShareProxy> tokenProxy = std::make_shared<DataShareProxy>(token);
    ASSERT_NE(tokenProxy, nullptr);
    connection->dataShareProxy_ = tokenProxy;
    auto proxy = connection->GetDataShareProxy(uri, token);
    ASSERT_NE(proxy, nullptr);

    ChangeInfo changeInfo = { ChangeInfo::ChangeType::INSERT, { uri } };
    // datashare_stub returns default 0(E_OK)
    int ret = proxy->NotifyChangeExtProvider(changeInfo);
    EXPECT_EQ(ret, 0);

    LOG_INFO("DataShareProxy_NotifyChangeExtProvider_Test_001::End");
}

/**
 * @tc.name: DataShareProxy_NotifyChange_Test_001
 * @tc.desc: Verify DataShareProxy::NotifyChange sends the CMD_NOTIFY_CHANGE request asynchronously: the
 *           MessageOption flags equal TF_ASYNC (no waiting for reply), the interface token and Uri are correctly
 *           marshalled, and the method returns true on a successful send.
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. NotifyChangeRemoteMock records the request code, option flags, interface token, and marshalled Uri of each
       SendRequest call and returns a configurable result (0 by default).
    2. DataShareProxy can be constructed directly from a NotifyChangeRemoteMock remote object.
 * @tc.step:
    1. Create a NotifyChangeRemoteMock instance and a DataShareProxy bound to it.
    2. Call NotifyChange with DATA_SHARE_URI.
    3. Check the return value, then check the code, flags, interface token and Uri recorded by the mock.
 * @tc.expect:
    1. NotifyChange returns true and SendRequest was called exactly once.
    2. The request code is CMD_NOTIFY_CHANGE.
    3. The option flags equal MessageOption::TF_ASYNC (asynchronous transaction, no reply expected).
    4. The interface token equals DataShareProxy::GetDescriptor() and the Uri round-trips to DATA_SHARE_URI.
 */
HWTEST_F(DataShareProxyTest, DataShareProxy_NotifyChange_Test_001, TestSize.Level0)
{
    LOG_INFO("DataShareProxy_NotifyChange_Test_001::Start");

    Uri uri(DATA_SHARE_URI);
    std::u16string tokenString = u"OHOS.DataShare.IDataShare";
    sptr<NotifyChangeRemoteMock> remote = new (std::nothrow) NotifyChangeRemoteMock(tokenString);
    ASSERT_NE(remote, nullptr);
    std::shared_ptr<DataShareProxy> tokenProxy = std::make_shared<DataShareProxy>(remote);
    ASSERT_NE(tokenProxy, nullptr);

    bool ret = tokenProxy->NotifyChange(uri);
    EXPECT_TRUE(ret);
    EXPECT_EQ(remote->GetCallCount(), 1);
    EXPECT_EQ(remote->GetLastCode(),
        static_cast<uint32_t>(DistributedShare::DataShare::IDataShareInterfaceCode::CMD_NOTIFY_CHANGE));
    EXPECT_EQ(remote->GetLastFlags(), static_cast<int32_t>(MessageOption::TF_ASYNC));
    EXPECT_EQ(remote->GetLastInterfaceToken(), DataShareProxy::GetDescriptor());
    EXPECT_EQ(remote->GetLastUri(), DATA_SHARE_URI);

    LOG_INFO("DataShareProxy_NotifyChange_Test_001::End");
}

/**
 * @tc.name: DataShareProxy_NotifyChange_Test_002
 * @tc.desc: Verify DataShareProxy::NotifyChange returns false when SendRequest fails with a non-zero result,
 *           even in asynchronous mode.
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. NotifyChangeRemoteMock can be configured to return a non-zero (failure) result from SendRequest.
    2. DataShareProxy can be constructed directly from a NotifyChangeRemoteMock remote object.
 * @tc.step:
    1. Create a NotifyChangeRemoteMock instance, configure its SendRequest result to 1, and create a
       DataShareProxy bound to it.
    2. Call NotifyChange with DATA_SHARE_URI and check the return value.
    3. Check that SendRequest was still invoked once with TF_ASYNC flags.
 * @tc.expect:
    1. NotifyChange returns false.
    2. The mock recorded exactly one call with flags equal to MessageOption::TF_ASYNC.
 */
HWTEST_F(DataShareProxyTest, DataShareProxy_NotifyChange_Test_002, TestSize.Level0)
{
    LOG_INFO("DataShareProxy_NotifyChange_Test_002::Start");

    Uri uri(DATA_SHARE_URI);
    std::u16string tokenString = u"OHOS.DataShare.IDataShare";
    sptr<NotifyChangeRemoteMock> remote = new (std::nothrow) NotifyChangeRemoteMock(tokenString);
    ASSERT_NE(remote, nullptr);
    remote->SetSendResult(1);
    std::shared_ptr<DataShareProxy> tokenProxy = std::make_shared<DataShareProxy>(remote);
    ASSERT_NE(tokenProxy, nullptr);

    bool ret = tokenProxy->NotifyChange(uri);
    EXPECT_FALSE(ret);
    EXPECT_EQ(remote->GetCallCount(), 1);
    EXPECT_EQ(remote->GetLastFlags(), static_cast<int32_t>(MessageOption::TF_ASYNC));

    LOG_INFO("DataShareProxy_NotifyChange_Test_002::End");
}

/**
 * @tc.name: DataShareProxy_NotifyChange_Test_003
 * @tc.desc: Verify GeneralControllerProviderImpl::NotifyChange forwards to DataShareProxy::NotifyChange and the
 *           request reaches the remote object asynchronously with TF_ASYNC flags.
 * @tc.type: FUNC
 * @tc.require: NA
 * @tc.precon:
    1. NotifyChangeRemoteMock records the request code and option flags of each SendRequest call.
    2. DataShareConnection exposes the dataShareProxy_ member and GetDataShareProxy returns the stored proxy.
    3. GeneralControllerProviderImpl can be constructed with (connection, uri, token) and its NotifyChange
       delegates to the DataShareProxy stored in the connection.
 * @tc.step:
    1. Create a NotifyChangeRemoteMock, a DataShareConnection bound to it, and store a DataShareProxy of the
       mock into the connection.
    2. Create a GeneralControllerProviderImpl with the connection, DATA_SHARE_URI and the mock remote.
    3. Call NotifyChange with DATA_SHARE_URI, then check the request recorded by the mock.
 * @tc.expect:
    1. SendRequest was called exactly once with code CMD_NOTIFY_CHANGE.
    2. The option flags equal MessageOption::TF_ASYNC (asynchronous transaction).
 */
HWTEST_F(DataShareProxyTest, DataShareProxy_NotifyChange_Test_003, TestSize.Level0)
{
    LOG_INFO("DataShareProxy_NotifyChange_Test_003::Start");

    Uri uri(DATA_SHARE_URI);
    std::u16string tokenString = u"OHOS.DataShare.IDataShare";
    sptr<NotifyChangeRemoteMock> remote = new (std::nothrow) NotifyChangeRemoteMock(tokenString);
    ASSERT_NE(remote, nullptr);
    std::shared_ptr<DataShare::DataShareConnection> connection =
        std::make_shared<DataShare::DataShareConnection>(uri, remote);
    ASSERT_NE(connection, nullptr);
    std::shared_ptr<DataShareProxy> tokenProxy = std::make_shared<DataShareProxy>(remote);
    ASSERT_NE(tokenProxy, nullptr);
    connection->dataShareProxy_ = tokenProxy;

    auto generalCtl = std::make_shared<GeneralControllerProviderImpl>(connection, uri, remote);
    ASSERT_NE(generalCtl, nullptr);
    generalCtl->NotifyChange(uri);
    EXPECT_EQ(remote->GetCallCount(), 1);
    EXPECT_EQ(remote->GetLastCode(),
        static_cast<uint32_t>(DistributedShare::DataShare::IDataShareInterfaceCode::CMD_NOTIFY_CHANGE));
    EXPECT_EQ(remote->GetLastFlags(), static_cast<int32_t>(MessageOption::TF_ASYNC));

    LOG_INFO("DataShareProxy_NotifyChange_Test_003::End");
}
}
}