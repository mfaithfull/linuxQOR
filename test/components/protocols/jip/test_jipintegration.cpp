// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/error/errorbase.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/platform/platform.h"
#include "src/framework/io/network/sockets.h"
#include "src/framework/io/filesystem/filesystem.h"
#include "src/components/io/network/server/netserver.h"
#include "src/components/protocols/jip/jipprotocol.h"
#include "src/components/protocols/jip/jipresponsefilter.h"

#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/array.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/_null.h"

#include <thread>
#include <chrono>
#include <string>
#include <cstring>

using namespace qor;
using namespace qor::io;
using namespace qor::io::network;
using namespace qor::io::network::sockets;
using namespace qor::io::network::components;
using namespace qor::components::protocols::jip;

namespace jsonmodel = qor::data::model::json;

struct JipIntegrationSuite{};

//The example's handlers, rebuilt here because the test cannot link the
//example executable: echo returns params verbatim, add sums numeric params.

static void AppendMember(ref_of<jsonmodel::Object>::type object,
                         const char* name,
                         const polymorphic<jsonmodel::ValueModel>& value)
{
    ref_of<jsonmodel::Member>::type member = new_ref<jsonmodel::Member>();
    member->SetName(name);
    member->GetValue().SetValue(value);
    object->m_members.push_back(member);
}

static jsonmodel::Value* FindMember(const jsonmodel::Object& object, const char* name)
{
    for(auto& member : object.m_members)
    {
        if(member->GetName() == name)
        {
            return &member->GetValue();
        }
    }
    return nullptr;
}

class TestEchoHandler : public IJipHandler
{
public:

    virtual void Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response) override
    {
        ref_of<jsonmodel::Object>::type responseObject = new_ref<jsonmodel::Object>();
        jsonmodel::String version;
        version.SetValue("2.0");
        AppendMember(responseObject, "jsonrpc", polymorphic<jsonmodel::ValueModel>(version));

        jsonmodel::Value* paramsValue = nullptr;
        jsonmodel::Value* idValue = nullptr;
        auto requestValue = Request->GetValue();
        if(requestValue.IsNotNull())
        {
            auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
            if(requestObject != nullptr)
            {
                paramsValue = FindMember(*requestObject, "params");
                idValue = FindMember(*requestObject, "id");
            }
        }

        if(paramsValue != nullptr)
        {
            AppendMember(responseObject, "result", paramsValue->GetValue());
        }
        else
        {
            jsonmodel::_Null nullValue;
            AppendMember(responseObject, "result", polymorphic<jsonmodel::ValueModel>(nullValue));
        }

        if(idValue != nullptr)
        {
            AppendMember(responseObject, "id", idValue->GetValue());
        }

        ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
        responseValue->SetValue(polymorphic<jsonmodel::ValueModel>(*responseObject));
        Response->SetValue(responseValue);
    }
};

class TestAddHandler : public IJipHandler
{
public:

    virtual void Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response) override
    {
        ref_of<jsonmodel::Object>::type responseObject = new_ref<jsonmodel::Object>();
        jsonmodel::String version;
        version.SetValue("2.0");
        AppendMember(responseObject, "jsonrpc", polymorphic<jsonmodel::ValueModel>(version));

        jsonmodel::Value* paramsValue = nullptr;
        jsonmodel::Value* idValue = nullptr;
        auto requestValue = Request->GetValue();
        if(requestValue.IsNotNull())
        {
            auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
            if(requestObject != nullptr)
            {
                paramsValue = FindMember(*requestObject, "params");
                idValue = FindMember(*requestObject, "id");
            }
        }

        auto paramsArray = paramsValue != nullptr
            ? dynamic_cast<jsonmodel::Array*>(paramsValue->GetValue().operator->())
            : nullptr;
        if(paramsArray == nullptr)
        {
            throw JipRpcError(-32602, "Invalid params");
        }

        double sum = 0.0;
        for(auto& element : paramsArray->m_values)
        {
            auto number = dynamic_cast<jsonmodel::Number*>(element->GetValue().operator->());
            if(number == nullptr)
            {
                throw JipRpcError(-32602, "Invalid params");
            }
            sum += number->GetValue();
        }

        jsonmodel::Number result;
        result.SetValue(sum);
        AppendMember(responseObject, "result", polymorphic<jsonmodel::ValueModel>(result));

        if(idValue != nullptr)
        {
            AppendMember(responseObject, "id", idValue->GetValue());
        }

        ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
        responseValue->SetValue(polymorphic<jsonmodel::ValueModel>(*responseObject));
        Response->SetValue(responseValue);
    }
};

//One built-in jip server for the whole suite: NetworkServer's accept has no
//quit path and the async::Service session pool is a process singleton, so a
//server per case would exhaust sessions and pile up detached accept threads.
//Fixed loopback port: NetworkServer takes the port in its ctor and reports no
//bound port (httpclient IntegrationTest local decision).
class TestJipServer
{
public:

    explicit TestJipServer(unsigned port) : m_port(port)
    {
        if(ThePlatform(qor_shared)->GetSubsystem<Sockets>().IsNull())
        {
            ThePlatform(qor_shared)->AddSubsystem<Sockets>();
        }
        if(ThePlatform(qor_shared)->GetSubsystem<FileSystem>().IsNull())
        {
            ThePlatform(qor_shared)->AddSubsystem<FileSystem>();
        }

        auto protocol = new_ref<JipProtocol>();
        protocol->AddMethod("echo", new_ref<TestEchoHandler>());
        protocol->AddMethod("add", new_ref<TestAddHandler>());

        m_server = new_ref<NetworkServer>(port, protocol);
        std::thread([this]()
        {
            qor_pp_fcontext;
            DefaultErrorHandler errorHandler;
            DefaultLogHandler logHandler(qor::log::Level::Debug);
            logHandler.Forward(false).WriteToStandardOutput(false);
            m_server->Run();
        }).detach();

        WaitUntilListening();
    }

    unsigned Port() const
    {
        return m_port;
    }

private:

    //Poll a loopback connect until the listen backlog answers; a refused
    //connect (bind/listen not up yet) escalates as a flyer on winqor.
    bool WaitUntilListening() const
    {
        auto sockets = ThePlatform(qor_shared)->GetSubsystem<Sockets>();
        if(sockets.IsNull())
        {
            return false;
        }
        for(int attempt = 0; attempt < 100; ++attempt)
        {
            auto probe = sockets->CreateSocket(eAddressFamily::AF_INet, eType::Sock_Stream, eProtocol::IPProto_TCP, ref_of<qor::io::async::Context::Session>::type());
            if(probe.IsNull())
            {
                return false;
            }
            Address address;
            address.sa_family = eAddressFamily::AF_INet;
            address.SetIPV4Address(127, 0, 0, 1);
            address.SetPort(static_cast<unsigned short>(m_port));
            bool connected = false;
            try
            {
                connected = probe->Connect(address) == 0;
            }
            catch(qor::ErrorBase&)
            {
                connected = false;
            }
            if(connected)
            {
                return true;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        return false;
    }

    ref_of<NetworkServer>::type m_server;
    unsigned m_port;
};

static TestJipServer& SharedServer()
{
    static TestJipServer server(18090);
    return server;
}

//A raw client socket on the loopback port: no client facade yet (D89), so the
//test speaks bytes and parses them with the client response filter.
static ref_of<Socket>::type ConnectClient()
{
    auto sockets = ThePlatform(qor_shared)->GetSubsystem<Sockets>();
    if(sockets.IsNull())
    {
        return ref_of<Socket>::type();
    }
    auto client = sockets->CreateSocket(eAddressFamily::AF_INet, eType::Sock_Stream, eProtocol::IPProto_TCP, ref_of<qor::io::async::Context::Session>::type());
    if(client.IsNull())
    {
        return ref_of<Socket>::type();
    }
    //2 s read window: the 30 s session idle timeout is far too long for a
    //test, and the notification case needs a bounded wait for silence.
    client->SetRecvTimeout(2, 0);
    Address address;
    address.sa_family = eAddressFamily::AF_INet;
    address.SetIPV4Address(127, 0, 0, 1);
    address.SetPort(static_cast<unsigned short>(SharedServer().Port()));
    if(client->Connect(address) != 0)
    {
        return ref_of<Socket>::type();
    }
    return client;
}

static bool SendAll(const ref_of<Socket>::type& client, const std::string& text)
{
    size_t sent = 0;
    while(sent < text.size())
    {
        int32_t written = client->Send(text.data() + sent, static_cast<int32_t>(text.size() - sent));
        if(written <= 0)
        {
            return false;
        }
        sent += static_cast<size_t>(written);
    }
    return true;
}

//Receive until the filter completes one JSON value (or the read times out).
static ref_of<JipResponse>::type ReadOneResponse(const ref_of<Socket>::type& client, JipResponseFilter& filter)
{
    char buffer[4096];
    for(;;)
    {
        int32_t count = client->Receive(buffer, sizeof(buffer), 0);
        if(count <= 0)
        {
            return ref_of<JipResponse>::type();
        }
        size_t n = static_cast<size_t>(count);
        byte* space = filter.WriteRequest(n);
        if(space == nullptr)
        {
            return ref_of<JipResponse>::type();
        }
        memcpy(space, buffer, n);
        filter.WriteAcknowledge(n);
        if(filter.IsComplete())
        {
            return filter.GetLastResponse();
        }
    }
}

static double NumberMember(const jsonmodel::Object& object, const char* name, bool& found)
{
    found = false;
    jsonmodel::Value* value = FindMember(object, name);
    if(value == nullptr)
    {
        return 0.0;
    }
    auto number = dynamic_cast<jsonmodel::Number*>(value->GetValue().operator->());
    if(number == nullptr)
    {
        return 0.0;
    }
    found = true;
    return number->GetValue();
}

qor_pp_test_suite_case(JipIntegrationSuite, addRequestOverLoopbackReturnsSum)
{
    auto client = ConnectClient();
    qor_pp_assert_that(client.IsNotNull()).isTrue();
    if(client.IsNull()) return;

    qor_pp_assert_that(SendAll(client, R"({"jsonrpc":"2.0","method":"add","params":[2,3],"id":1})")).isTrue();

    JipResponseFilter filter;
    auto response = ReadOneResponse(client, filter);
    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    auto responseValue = response->GetValue();
    qor_pp_assert_that(responseValue.IsNotNull()).isTrue();
    if(responseValue.IsNull()) return;
    auto responseObject = dynamic_cast<jsonmodel::Object*>(responseValue->GetValue().operator->());
    qor_pp_assert_that(responseObject != nullptr).isTrue();
    if(responseObject == nullptr) return;

    bool found = false;
    double result = NumberMember(*responseObject, "result", found);
    qor_pp_assert_that(found).isTrue();
    qor_pp_assert_that(result == 5.0).isTrue();

    double id = NumberMember(*responseObject, "id", found);
    qor_pp_assert_that(found).isTrue();
    qor_pp_assert_that(id == 1.0).isTrue();
}

qor_pp_test_suite_case(JipIntegrationSuite, secondRequestOnSameConnectionIsPumped)
{
    auto client = ConnectClient();
    qor_pp_assert_that(client.IsNotNull()).isTrue();
    if(client.IsNull()) return;

    qor_pp_assert_that(SendAll(client, R"({"jsonrpc":"2.0","method":"add","params":[2,3],"id":1})")).isTrue();

    JipResponseFilter filter;
    auto first = ReadOneResponse(client, filter);
    qor_pp_assert_that(first.IsNotNull()).isTrue();

    //Keep-alive pumping: the session must stay up and answer the next
    //request on the same connection, and the filter re-arms for it.
    qor_pp_assert_that(SendAll(client, R"({"jsonrpc":"2.0","method":"add","params":[10,20],"id":2})")).isTrue();

    auto second = ReadOneResponse(client, filter);
    qor_pp_assert_that(second.IsNotNull()).isTrue();
    if(second.IsNull()) return;

    auto responseValue = second->GetValue();
    qor_pp_assert_that(responseValue.IsNotNull()).isTrue();
    if(responseValue.IsNull()) return;
    auto responseObject = dynamic_cast<jsonmodel::Object*>(responseValue->GetValue().operator->());
    qor_pp_assert_that(responseObject != nullptr).isTrue();
    if(responseObject == nullptr) return;

    bool found = false;
    double result = NumberMember(*responseObject, "result", found);
    qor_pp_assert_that(found).isTrue();
    qor_pp_assert_that(result == 30.0).isTrue();

    double id = NumberMember(*responseObject, "id", found);
    qor_pp_assert_that(found).isTrue();
    qor_pp_assert_that(id == 2.0).isTrue();
}

qor_pp_test_suite_case(JipIntegrationSuite, notificationDrawsNoBytesWithinTimeout)
{
    auto client = ConnectClient();
    qor_pp_assert_that(client.IsNotNull()).isTrue();
    if(client.IsNull()) return;

    //A notification (no id) must produce no response bytes: the 2 s recv
    //timeout is the read window, and a timed-out read returns like a closed
    //one.
    qor_pp_assert_that(SendAll(client, R"({"jsonrpc":"2.0","method":"add","params":[1,2]})")).isTrue();

    char buffer[256];
    int32_t count = client->Receive(buffer, sizeof(buffer), 0);
    qor_pp_assert_that(count <= 0).isTrue();
}
