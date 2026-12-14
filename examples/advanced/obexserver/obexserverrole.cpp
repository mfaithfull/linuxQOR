// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "obexserverrole.h"

using namespace qor;
using namespace qor::app;
using namespace qor::log;
using namespace qor::platform;
using namespace qor::io;
using namespace qor::io::bluetooth;
using namespace qor::components;

void ObexServerRole::Setup()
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
            PoolInstancer::SetPoolSize<async::Context>(2);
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

    //DeviceService is a Role Feature: its Setup constructs the platform
    //Bluetooth implementation. ObexAdvertise is added after it, so the SDP
    //registration in its Setup runs once the implementation exists (OBEX
    //design 7 step 2); Features are set up in insertion order.
    IRole::AddFeature<DeviceService>();
    IRole::AddFeature<ObexAdvertise>(
        [](ref_of<ObexAdvertise>::type advertise)->void
        {
            advertise->SetServiceName(L"QOR OBEX Server");
        }
    );

    Role::Setup();
}

void ObexServerRole::Shutdown()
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