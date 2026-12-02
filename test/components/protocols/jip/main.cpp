// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/platform/platform.h"
#include "src/framework/io/network/sockets.h"
#include "src/framework/io/filesystem/filesystem.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/io/async/service.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "sdk/app.h"

qor_pp_module_requires(ICurrentThread)
qor_pp_module_requires(Sockets)
qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(LogAggregatorService)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;

//Role providing the features the in-process NetworkServer's bind state
//resolves from the Application Role: a ThreadPool for client sessions and an
//async::Service for IO sessions (httpclient IntegrationTest Resolution).
class JipTestRole : public qor::app::Role
{
public:

    void Setup() override
    {
        IRole::AddFeature<thread::ThreadPool>(
            [](ref_of<thread::ThreadPool>::type threadPool)->void
            {
                threadPool->SetThreadCount(4);
            });
        IRole::AddFeature<io::async::Service>(
            [](ref_of<io::async::Service>::type /*ioService*/)->void
            {
                PoolInstancer::SetPoolSize<io::async::Context>(8);
            });
        //ServeClient looks up LogAggregatorService; if absent the resulting
        //continuable is escalated to Serious by the server thread's error
        //handler and aborts the session before the response is written.
        IRole::AddFeature<qor::components::LogAggregatorService>(
            [](ref_of<qor::components::LogAggregatorService>::type /*logAggregator*/)->void
            {
            });
        app::Role::Setup();
    }
};

int main(int argc, const char** argv, char** env)
{
    DefaultErrorHandler errorHandler;
    //Handle every log level but emit nothing; a filtered log falls through to
    //a stdout dump, and the chatty Debug output slows the timing-sensitive
    //integration cases.
    DefaultLogHandler logHandler(qor::log::Level::Debug);
    logHandler.Forward(false).WriteToStandardOutput(false);
    //Subsystems the in-process NetworkServer and the LogAggregatorService
    //feature need, registered before the Application (and so the Role) is
    //built.
    ThePlatform(qor_shared)->AddSubsystem<io::network::Sockets>();
    ThePlatform(qor_shared)->AddSubsystem<io::FileSystem>();

	return AppBuilder().Build<Application>("Test Jip")(qor_unlocked).SetRole<JipTestRole>().
        Run([argv, argc]()->int
            {
                int rc = qor::test::Factory::Instance().main(argc, argv);
                //The in-process server's accept loop has no quit path, so the
                //async::Service feature throws on Role shutdown and the
                //unresolved flyer escalates to an abort. Results are already
                //flushed per case, so end the process with the test result.
                std::cout.flush();
                std::cerr.flush();
                std::_Exit(rc);
                return rc;
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test Jip Module", qor_pp_module_ver_string );
	return QORModule;
}
