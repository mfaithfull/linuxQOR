// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "obexserver.h"
#include "obexserverrole.h"
#include "src/framework/io/network/sockets.h"
#include "src/components/io/network/server/netserver.h"
#include "src/components/protocols/obex/obexprotocol.h"
#include "src/platform/os/windows/io/bluetooth/winqor_deviceservice.h"
#include "obexfilehandler.h"

using namespace qor;
using namespace qor::log;
using namespace qor::platform;
using namespace qor::io;
using namespace qor::io::network;
using namespace qor::io::network::components;
using namespace qor::components::protocols::obex;

qor_pp_module_requires(Sockets)
qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(LogAggregatorService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(ICurrentThread)
qor_pp_module_requires(IBluetoothDeviceService)

qor_pp_implement_module(ObexServer::Name)

int main()
{
    ThePlatform(qor_shared)->AddSubsystem<Sockets>();
    ThePlatform(qor_shared)->AddSubsystem<FileSystem>();

    DefaultErrorHandler errorHandler;
    DefaultLogHandler logHandler(Level::Debug);
    logHandler.WriteToStandardOutput();

    //Construction-time registration on the protocol, before the server takes
    //it (D71): PUT stores the received object under the example's obexroot,
    //GET serves a file back out of it.
    auto obexProtocol = new_ref<ObExProtocol>();
    obexProtocol->AddHandler(new_ref<ObexFileHandler>(std::string(QOR_EXAMPLE_OBEX_DIR)));

    //RFCOMM server channel 12 (the valid range is 1-30; bind reserves it until
    //the socket closes). The Object Push service class is advertised separately
    //by the role's ObexAdvertise feature over SDP (OBEX design 7): bind ignores
    //serviceClassId, so clients resolve the channel from the advertisement.
    return AppBuilder().Build<ObexServer>(ObexServer::Name)(qor_unlocked).SetRole<ObexServerRole>().
        RunWorkflow(new_ref<NetworkServer>(12, obexProtocol));
}