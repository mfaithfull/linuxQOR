// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "httpserver.h"
#include "httpserverrole.h"
#include "src/framework/io/network/sockets.h"
#include "src/components/io/pipes/server/pipeserver.h"
#include "src/components/protocols/jip/jipprotocol.h"
#include "handlers.h"

#include <cstring>

using namespace qor;
using namespace qor::log;
using namespace qor::platform;
using namespace qor::io;
using namespace qor::io::components;
using namespace qor::io::network;
using namespace qor::components::protocols::jip;

qor_pp_module_requires(Sockets)
qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(LogAggregatorService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(ICurrentThread)
qor_pp_module_requires(Pipe)

qor_pp_implement_module(HTTPServerApp::Name)

int main()
{
    ThePlatform(qor_shared)->AddSubsystem<Sockets>();
    ThePlatform(qor_shared)->AddSubsystem<FileSystem>();

    DefaultErrorHandler errorHandler;
    DefaultLogHandler logHandler(Level::Debug);
    logHandler.WriteToStandardOutput();

    //The HTTP and HTTPS NetworkServers now live as Features on the Role
    //(HTTPServerRole::Setup); the main workflow is the JSON-RPC control pipe,
    //like the pipeserver example. The pipe leaf under \\.\pipe\ - the server
    //prepends the prefix itself.
    const char* leaf = "qorhttpserver/jsonrpc";
    string_t pipeName(leaf, leaf + std::strlen(leaf));

    //Construction-time registration on the protocol, before the server takes
    //it (D71): "stop" is callable but empty for now; later it will cleanly
    //stop the HTTP and HTTPS server Features.
    auto jsonRpcProtocol = new_ref<JipProtocol>();
    jsonRpcProtocol->AddMethod("stop", new_ref<StopHandler>());

    auto appRef = AppBuilder().Build<HTTPServerApp>(HTTPServerApp::Name);
    auto& app = appRef(qor_unlocked).SetRole<HTTPServerRole>();
    int result = app.RunWorkflow(new_ref<PipeServer>(pipeName, jsonRpcProtocol));
    return result;
}
