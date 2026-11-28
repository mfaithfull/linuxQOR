// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "httpserver.h"
#include "httpserverrole.h"
#include "src/framework/io/network/sockets.h"
#include "src/components/io/network/server/netserver.h"
#include "src/components/protocols/http/protocol.h"

using namespace qor;
using namespace qor::log;
using namespace qor::platform;
using namespace qor::io;
using namespace qor::io::network;
using namespace qor::io::network::components;
using namespace qor::components::protocols::http;

qor_pp_module_requires(Sockets)
qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(LogAggregatorService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(ICurrentThread)

qor_pp_implement_module(HTTPServer::Name)

int main()
{
    ThePlatform(qor_shared)->AddSubsystem<Sockets>();
    ThePlatform(qor_shared)->AddSubsystem<FileSystem>();

    DefaultErrorHandler errorHandler;
    DefaultLogHandler logHandler(Level::Debug);
    logHandler.WriteToStandardOutput();
    
    return AppBuilder().Build<HTTPServer>(HTTPServer::Name)(qor_unlocked).SetRole<HTTPServerRole>().
        RunWorkflow(new_ref<NetworkServer>(5080, new_ref<HTTPProtocol>()));
}
