// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "test_testserver.h"

#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/error/errorbase.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/components/protocols/http/protocol.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "src/framework/io/filesystem/filesystem.h"
#include "src/platform/platform.h"

#include <chrono>

using namespace qor;
using namespace qor::app;
using namespace qor::io;
using namespace qor::io::network;
using namespace qor::io::network::sockets;
using namespace qor::components::protocols::http;

namespace qortest
{
    void HTTPTestRole::Setup()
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

    TestHttpServer::TestHttpServer(unsigned port) : m_port(port)
    {
        //NetworkServer's bind state only GetSubsystems the Sockets subsystem;
        //make sure it exists before the workflow thread starts.
        if(ThePlatform(qor_shared)->GetSubsystem<Sockets>().IsNull())
        {
            ThePlatform(qor_shared)->AddSubsystem<Sockets>();
        }
        if(ThePlatform(qor_shared)->GetSubsystem<FileSystem>().IsNull())
        {
            ThePlatform(qor_shared)->AddSubsystem<FileSystem>();
        }

        m_server = new_ref<qor::io::network::components::NetworkServer>(port, new_ref<HTTPProtocol>());
        std::thread([this]()
        {
            qor_pp_fcontext;
            DefaultErrorHandler errorHandler;
            //Handle every log level but emit nothing: a declined (filtered) log
            //falls through to a stdout dump, and the session threads' Debug
            //chatter would slow the timing-sensitive client tests.
            DefaultLogHandler logHandler(qor::log::Level::Debug);
            logHandler.Forward(false).WriteToStandardOutput(false);
            m_server->Run();
        }).detach();

        WaitUntilListening();
    }

    TestHttpServer::~TestHttpServer()
    {
        //Accept has no quit path; the detached thread ends with the process.
    }

    unsigned TestHttpServer::Port() const
    {
        return m_port;
    }

    //Poll a loopback connect until the listen backlog answers; a refused
    //connect (bind/listen not up yet) escalates as a flyer on winqor.
    bool TestHttpServer::WaitUntilListening() const
    {
        auto sockets = ThePlatform(qor_shared)->GetSubsystem<Sockets>();
        if(sockets.IsNull())
        {
            return false;
        }
        for(int attempt = 0; attempt < 100; ++attempt)
        {
            auto probe = sockets->CreateSocket(eAddressFamily::AF_INet, eType::Sock_Stream, eProtocol::IPProto_TCP, ref_of<qor::io::async::Context::Session>::type());
            if(probe.IsNull())
            {
                return false;
            }
            Address address;
            address.sa_family = eAddressFamily::AF_INet;
            address.SetIPV4Address(127, 0, 0, 1);
            address.SetPort(static_cast<unsigned short>(m_port));
            bool connected = false;
            try
            {
                connected = probe->Connect(address) == 0;
            }
            catch(qor::ErrorBase&)
            {
                connected = false;
            }
            if(connected)
            {
                //The probe socket closes at scope end, so the session the
                //server spawns for it ends on the zero-byte read.
                return true;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        return false;
    }

}//qortest
