// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/error/errorbase.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/platform/platform.h"
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h"
#include "src/components/io/pipes/server/pipeserver.h"
#include "src/components/protocols/jip/jipprotocol.h"
#include "src/components/protocols/jip/jiphandler.h"
#include "src/components/protocols/jip/jipresponsefilter.h"

#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/array.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/_null.h"

#include "src/platform/os/windows/api_layer/kernel/kernel32.h"

#include <thread>
#include <chrono>
#include <string>
#include <cstring>
#include <atomic>
#include <memory>
#include <iostream>

using namespace qor;
using namespace qor::io;
using namespace qor::io::components;
using namespace qor::components::protocols::jip;

namespace jsonmodel = qor::data::model::json;

struct JipOverPipeSuite{};

//The example's handlers, rebuilt here because the test cannot link the example
//executable: echo returns params verbatim, add sums numeric params. Identical
//to the jip-over-socket integration test so the only variable is the transport.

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

//One built-in pipe jip server for the whole suite: PipeServer's accept loop has
//no quit path and the async::Service session pool is a process singleton, so a
//server per case would exhaust sessions and pile up detached accept threads.
//PipeServer takes the pipe leaf (it prepends \\.\pipe itself in CreateInstance),
//so the leaf must match the leaf the client opens through ConnectToName.
class TestPipeJipServer
{
public:

    TestPipeJipServer(const string_t& leaf, const std::string& relativeLeaf) :
        m_leaf(leaf),
        m_relativeLeaf(relativeLeaf),
        m_fullName(std::string("\\\\.\\pipe\\") + relativeLeaf)
    {
        auto protocol = new_ref<JipProtocol>();
        protocol->AddMethod("echo", new_ref<TestEchoHandler>());
        protocol->AddMethod("add", new_ref<TestAddHandler>());

        m_server = new_ref<PipeServer>(m_leaf, protocol);
        std::thread([this]()
        {
            qor_pp_fcontext;
            DefaultErrorHandler errorHandler;
            DefaultLogHandler logHandler(qor::log::Level::Debug);
            logHandler.Forward(false).WriteToStandardOutput(false);
            m_server->Run();
        }).detach();

        if(!WaitUntilListening())
        {
            std::cerr << "Pipe server did not become available: " << m_relativeLeaf << std::endl;
        }
    }

    ~TestPipeJipServer()
    {
        if(m_server.IsNotNull())
        {
            m_server->Stop();
        }
    }

    const std::string& RelativeLeaf() const
    {
        return m_relativeLeaf;
    }

private:

    //Poll WaitNamedPipe on the full path until the server has created its first
    //instance; before that the name does not exist and the wait fails.
    bool WaitUntilListening() const
    {
        string_t full(m_fullName.begin(), m_fullName.end());
        for(int attempt = 0; attempt < 100; ++attempt)
        {
            if(qor::win::api::Kernel32::WaitNamedPipe(full.data(), 50))
            {
                return true;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        return false;
    }

    ref_of<PipeServer>::type m_server;
    string_t m_leaf;
    std::string m_relativeLeaf;
    std::string m_fullName;
};

static TestPipeJipServer& SharedServer()
{
    static TestPipeJipServer server(L"qortest\\jip", "qortest\\jip");
    return server;
}

//Client over the connector: ConnectToName opens the named pipe through the
//framework factory (the 3 x 500 ms WaitNamedPipe retry lives in the platform
//client open), so a short retry loop covers the window before the server's
//first instance is up.
static bool ConnectClient(PipeConnector& client)
{
    for(int attempt = 0; attempt < 3; ++attempt)
    {
        try
        {
            if(client.ConnectToName(SharedServer().RelativeLeaf()))
            {
                return true;
            }
        }
        catch(...)
        {
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    return false;
}

static bool SendAll(PipeConnector& client, const std::string& text)
{
    try
    {
        size_t sent = 0;
        while(sent < text.size())
        {
            int64_t written = client.Write((byte*)(text.data() + sent), text.size() - sent);
            if(written <= 0)
            {
                return false;
            }
            sent += static_cast<size_t>(written);
        }
        return true;
    }
    catch(...)
    {
        return false;
    }
}

//Read through the connector until the filter completes one JSON value (or the
//read returns 0, i.e. the pipe broke).
static ref_of<JipResponse>::type ReadOneResponse(PipeConnector& client, JipResponseFilter& filter)
{
    char buffer[4096];
    try
    {
        for(;;)
        {
            int64_t count = client.Read((byte*)buffer, sizeof(buffer));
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
    catch(...)
    {
        return ref_of<JipResponse>::type();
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

qor_pp_test_suite_case(JipOverPipeSuite, addRequestOverPipeReturnsSum)
{
    PipeConnector client;
    qor_pp_assert_that(ConnectClient(client)).isTrue();
    if(!client.IsConnected()) return;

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

qor_pp_test_suite_case(JipOverPipeSuite, secondRequestOnSamePipeIsPumped)
{
    PipeConnector client;
    qor_pp_assert_that(ConnectClient(client)).isTrue();
    if(!client.IsConnected()) return;

    qor_pp_assert_that(SendAll(client, R"({"jsonrpc":"2.0","method":"add","params":[2,3],"id":1})")).isTrue();

    JipResponseFilter filter;
    auto first = ReadOneResponse(client, filter);
    qor_pp_assert_that(first.IsNotNull()).isTrue();

    //Keep-alive pumping: the session must stay up and answer the next request
    //on the same pipe, and the filter re-arms for it.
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

qor_pp_test_suite_case(JipOverPipeSuite, notificationDrawsNoBytesWithinTimeout)
{
    //A notification (no id) must produce no response bytes. The connector's
    //Read blocks (the session stays open on keep-alive, so there is no EOF), so
    //a detached reader records any bytes that arrive while the main thread
    //waits a bounded window. The connector is intentionally leaked: the process
    //ends with std::_Exit, and closing the handle under the pending read would
    //be undefined, so it is never disconnected here.
    auto client = new PipeConnector();
    qor_pp_assert_that(ConnectClient(*client)).isTrue();
    if(!client->IsConnected()) return;

    qor_pp_assert_that(SendAll(*client, R"({"jsonrpc":"2.0","method":"add","params":[1,2]})")).isTrue();

    auto arrived = std::make_shared<std::atomic<int>>(0);
    std::thread([client, arrived]()
    {
        char probe[256];
        try
        {
            int64_t n = client->Read((byte*)probe, sizeof(probe));
            if(n > 0)
            {
                arrived->store(static_cast<int>(n));
            }
        }
        catch(...)
        {
        }
    }).detach();

    auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(2000);
    while(std::chrono::steady_clock::now() < deadline)
    {
        if(arrived->load() > 0)
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    qor_pp_assert_that(arrived->load() == 0).isTrue();
}
