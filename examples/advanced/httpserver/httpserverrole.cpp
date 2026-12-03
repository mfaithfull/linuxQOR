// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "httpserverrole.h"

using namespace qor;
using namespace qor::app;
using namespace qor::log;
using namespace qor::platform;
using namespace qor::io;
using namespace qor::components;

void HTTPServerRole::Setup()
{
    IRole::AddFeature<thread::ThreadPool>(
        [](ref_of<thread::ThreadPool>::type threadPool)->void
        {
            threadPool->SetThreadCount(8);
            CurrentThread::Get().SetName("Main");
        }                
    );
    IRole::AddFeature<async::Service>(
        [](ref_of<async::Service>::type /*ioService*/)->void
        {
            PoolInstancer::SetPoolSize<async::Context>(3);
        }
    );
    IRole::AddFeature<LogAggregatorService>(
        [](ref_of<LogAggregatorService>::type logAggregator)->void
        {
            auto logHandler = new_ref< IssueHandler<Log> >();
            DefaultLogHandler* defaultLogHandler = dynamic_cast<DefaultLogHandler*>(logHandler.operator qor::IssueHandler<Log> *());

            if(defaultLogHandler)
            {
                connect(*defaultLogHandler, defaultLogHandler->GetForwardSignal(), 
                    logAggregator(qor_shared).Receiver(), &LogReceiver::ReceiveLog, ConnectionKind::QueuedConnection);
                auto fileSystem = ThePlatform(qor_shared)->GetSubsystem<FileSystem>();
                auto logPath = fileSystem->ApplicationLogPath() / logTag;
                logAggregator(qor_shared).Receiver().WriteToFileSystem(logPath, logTag);
                logAggregator(qor_shared).Receiver().WriteToStandardOutput(false);
            }
        }
    );

    //The HTTP and HTTPS endpoints are Role Features: each starts its
    //NetworkServer thread in Setup and stops and joins it in Shutdown. They
    //are added after the ThreadPool and async::Service Features so those are
    //already set up when the server threads begin.
    IRole::AddFeature<HTTPServer>(
        [](ref_of<HTTPServer>::type httpServer)->void
        {
            httpServer->SetPort(5080);
            httpServer->SetWebroot(std::string(QOR_EXAMPLE_WEBROOT_DIR));
        }
    );
    IRole::AddFeature<HTTPSServer>(
        [](ref_of<HTTPSServer>::type httpsServer)->void
        {
            httpsServer->SetPort(5443);
            httpsServer->SetWebroot(std::string(QOR_EXAMPLE_WEBROOT_DIR));

            //The TLS endpoint presents the self-signed certificate generated
            //into the example's tls directory; TlsConfig takes PEM file paths
            //(or inline PEM).
            qor::io::network::TlsConfig tlsConfig;
            tlsConfig.m_certificateChain = std::string(QOR_EXAMPLE_TLS_DIR) + "/server.crt";
            tlsConfig.m_privateKey = std::string(QOR_EXAMPLE_TLS_DIR) + "/server.key";
            httpsServer->SetTlsConfig(tlsConfig);
        }
    );

    Role::Setup();
}

void HTTPServerRole::Shutdown()
{
    auto logHandler = new_ref< IssueHandler<Log> >();
    DefaultLogHandler* defaultLogHandler = dynamic_cast<DefaultLogHandler*>(logHandler.operator qor::IssueHandler<Log> *());
    if(defaultLogHandler)
    {
        disconnect(*defaultLogHandler, defaultLogHandler->GetForwardSignal(), 
            AppBuilder().TheApplication(qor_shared)->GetRole(qor_shared)->GetFeature<LogAggregatorService>(qor_shared)->Receiver(),
            &LogReceiver::ReceiveLog);
    }
    Role::Shutdown();
}
