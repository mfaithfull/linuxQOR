// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

//A command line JSON-RPC over named pipe client using the QOR SDK: it connects
//to a running httpserver instance over its control pipe and sends it the
//"stop" command, like the client side of the jip-over-pipe tests.

#include "sdk/app.h"
#include "httpctrlapp.h"                                        //Include the declaration of our custom application type
#include "src/framework/app/role/getfeature.h"                  //Needed for GetApplication to retrieve the HttpCtrlApp singleton
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/components/qor/logaggregator/logaggregator.h"   //Declares ImplementsLogAggregatorService for the module_requires below
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/io/async/service.h"                   //Declares ImplementsAsyncIOService for the module_requires below
#include "src/framework/io/filesystem/filesystem.h"           //Declares ImplementsIFileSystem for the module_requires below
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h"
#include "src/components/protocols/jip/jipresponsefilter.h"

#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"

#include <chrono>
#include <cstring>
#include <iostream>
#include <thread>

using namespace qor;
using namespace qor::log;
using namespace qor::io;
using namespace qor::io::components;
using namespace qor::components::protocols::jip;

namespace jsonmodel = qor::data::model::json;

qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(LogAggregatorService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(ICurrentThread)
qor_pp_module_requires(Pipe)

qor_pp_implement_module(HttpCtrlApp::Name)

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

//Connect through the connector: ConnectToName opens the named pipe through the
//framework factory (the platform client open already waits for the name), so
//a short retry loop covers the window before the server's first instance is
//up, as in the jip-over-pipe test client.
static bool ConnectClient(PipeConnector& client, const std::string& leaf)
{
    for(int attempt = 0; attempt < 3; ++attempt)
    {
        try
        {
            if(client.ConnectToName(leaf))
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

//The message of a JSON-RPC error object when present, otherwise its code.
static std::string ErrorText(jsonmodel::Value& errorValue)
{
    auto errorObject = dynamic_cast<jsonmodel::Object*>(errorValue.GetValue().operator->());
    if(errorObject != nullptr)
    {
        jsonmodel::Value* message = FindMember(*errorObject, "message");
        if(message != nullptr)
        {
            auto text = dynamic_cast<jsonmodel::String*>(message->GetValue().operator->());
            if(text != nullptr)
            {
                return text->GetValue();
            }
        }
        jsonmodel::Value* code = FindMember(*errorObject, "code");
        if(code != nullptr)
        {
            auto number = dynamic_cast<jsonmodel::Number*>(code->GetValue().operator->());
            if(number != nullptr)
            {
                return std::to_string(static_cast<long long>(number->GetValue()));
            }
        }
    }
    return std::string("unknown error");
}

//Resolves the continuable errors the platform pipe client open raises on each
//retry attempt: the retry loop below decides failure, so they need not be
//reported. Anything more serious keeps the DefaultErrorHandler behaviour of
//reporting and not resolving.
class QuietErrorHandler : public qor::IssueHandler<qor::ErrorBase>
{
public:

    virtual bool Handle(const qor::ErrorBase& error) override
    {
        if(error.GetSeverity() == qor::Severity::Continuable_Error)
        {
            return true;
        }
        std::cerr << qor::SeverityNames[static_cast<int>(error.GetSeverity())] << ": " << error.what().Content() << std::endl;
        return false;
    }
};

int main(const int argc, const char** argv, char** /*env*/)
{
    return AppBuilder().Build<HttpCtrlApp>(                      //We parameterise the Build function with our custom application type
        HttpCtrlApp::Name,
        [argc,argv](ref_of<HttpCtrlApp>::type app)               //Pass a configuration function for the application to the builder
        {                                                       //capturing the arguments to main so we can pass them to the argument parser
            app(qor_shared).ParseArgs(argc, argv);              //Parse the argument from the command line and pass them to the HttpCtrlApp
        }
    )(qor_unlocked).Run(                                        //Unlock the HttpCtrlApp and Run the client workflow
        []()->int
        {
            auto app = GetApplication<HttpCtrlApp>();
            std::string pipe = app(qor_shared).GetPipe();

            DefaultErrorHandler errorHandler;
            QuietErrorHandler quietErrorHandler;
            DefaultLogHandler logHandler(Level::Debug);
            logHandler.Forward(false).WriteToStandardOutput(false);

            PipeConnector client;
            if(!ConnectClient(client, pipe))
            {
                std::cout << "No server at " << pipe << std::endl;
                return EXIT_FAILURE;
            }

            //A request (with an id), not a notification: the server's reply
            //confirms it received the stop command.
            if(!SendAll(client, R"({"jsonrpc":"2.0","method":"stop","id":1})"))
            {
                std::cout << "No server at " << pipe << std::endl;
                return EXIT_FAILURE;
            }

            JipResponseFilter filter;
            auto response = ReadOneResponse(client, filter);
            if(response.IsNull())
            {
                std::cout << "No server at " << pipe << std::endl;
                return EXIT_FAILURE;
            }

            auto responseValue = response->GetValue();
            auto responseObject = responseValue.IsNotNull()
                ? dynamic_cast<jsonmodel::Object*>(responseValue->GetValue().operator->())
                : nullptr;
            if(responseObject == nullptr)
            {
                std::cout << "No server at " << pipe << std::endl;
                return EXIT_FAILURE;
            }

            jsonmodel::Value* error = FindMember(*responseObject, "error");
            if(error != nullptr && error->GetType() != jsonmodel::ValueType::_null)
            {
                std::cout << "Server at " << pipe << " responded with error " << ErrorText(*error) << std::endl;
                return EXIT_FAILURE;
            }

            std::cout << "server at " << pipe << " acknowledged stop" << std::endl;
            return EXIT_SUCCESS;
        }
    );
}
