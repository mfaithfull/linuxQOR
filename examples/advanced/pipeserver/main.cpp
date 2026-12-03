// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "pipeserver.h"
#include "pipeserverrole.h"
#include "src/components/io/pipes/server/pipeserver.h"
#include "src/components/protocols/jip/jipprotocol.h"
#include "handlers.h"

#include <cstring>

using namespace qor;
using namespace qor::log;
using namespace qor::platform;
using namespace qor::io;
using namespace qor::io::components;
using namespace qor::components::protocols::jip;

qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(LogAggregatorService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(ICurrentThread)
qor_pp_module_requires(Pipe)

qor_pp_implement_module(PipeServerApp::Name)

int main(int argc, char** argv)
{
    ThePlatform(qor_shared)->AddSubsystem<FileSystem>();

    DefaultErrorHandler errorHandler;
    DefaultLogHandler logHandler(Level::Debug);
    logHandler.WriteToStandardOutput();

    //The pipe leaf under \\.\pipe\, from argv[1] (the server prepends the
    //prefix itself); default when absent.
    const char* leaf = (argc > 1) ? argv[1] : "qorexample/jsonrpc";
    string_t pipeName(leaf, leaf + std::strlen(leaf));

    //Construction-time registration on the protocol, before the server takes
    //it (D71): echo returns its params verbatim, add sums numeric params.
    auto jsonRpcProtocol = new_ref<JipProtocol>();
    jsonRpcProtocol->AddMethod("echo", new_ref<EchoHandler>());
    jsonRpcProtocol->AddMethod("add", new_ref<AddHandler>());

    return AppBuilder().Build<PipeServerApp>(PipeServerApp::Name)(qor_unlocked).SetRole<PipeServerRole>().
        RunWorkflow(new_ref<PipeServer>(pipeName, jsonRpcProtocol));
}
