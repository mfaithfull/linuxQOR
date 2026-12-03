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
#include "src/framework/io/filesystem/filesystem.h"
#include "src/platform/os/windows/io/filesystem/pipe.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/io/async/service.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "sdk/app.h"

qor_pp_module_requires(ICurrentThread)
qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(Pipe)
qor_pp_module_requires(LogAggregatorService)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;

//Role providing the features the in-process PipeServer's create state resolves
//from the Application Role: a ThreadPool for client sessions and an
//async::Service for IO sessions.
class PipeTestRole : public qor::app::Role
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
    DefaultLogHandler logHandler(qor::log::Level::Debug);
    logHandler.Forward(false).WriteToStandardOutput(false);
    //The FileSystem subsystem backs the io::Pipe factory the server and client
    //open through, registered before the Application (and so the Role) is built.
    ThePlatform(qor_shared)->AddSubsystem<io::FileSystem>();

	return AppBuilder().Build<Application>("Test Pipes")(qor_unlocked).SetRole<PipeTestRole>().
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
	static qor::Module QORModule("Querysoft Open Runtime: Test Pipes Module", qor_pp_module_ver_string );
	return QORModule;
}
