// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipes/server/pipeserver.md

#include "src/configuration/configuration.h"

#include <string>
#include <format>

#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/framework/app/application/builder.h"
#include "src/framework/io/filesystem/ifilesystem.h"
#include "pipeserver.h"
#include "pipesession.h"
#include "src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "src/framework/parallel/thread/threadpool.h"

using namespace qor;
using namespace qor::pipeline;

namespace qor{ namespace io{ namespace components{

    PipeServer::PipeServer(const string_t& pipeName, ref_of<Protocol>::type protocol) :
        create(new_ref<workflow::State>(this)),
        accept(new_ref<workflow::State>(this)),
        m_pipeName(pipeName)
    {
        qor_pp_ofcontext;

        create->Enter = [this]()->void
        {
            qor_pp_ofcontext;

            //Get the required features from the Application Role
            auto role = AppBuilder().TheApplication()(qor_shared).GetRole();
            m_threadPool = role(qor_shared).GetFeature<thread::ThreadPool>();
            m_ioSession = role(qor_shared).GetFeature<async::Service>()->GetSession();//Get a session for async IO

            if(!CreateInstance())
            {
                Workflow::SetComplete(EXIT_FAILURE);
            }
            else
            {
                SetState(accept);
            }
        };

        accept->Enter = [this, protocol]()->void
        {
            qor_pp_ofcontext;

            if(m_acceptCancel.is_cancellation_requested())
            {
                Workflow::SetComplete(EXIT_SUCCESS);
                return;
            }

            //Drive the async connect seam on the current instance; the token
            //makes Stop() able to break the pending connect.
            int status = sync_wait(m_ioSession->Connect(m_pipe, m_acceptCancel.token()));
            if(m_acceptCancel.is_cancellation_requested())
            {
                Workflow::SetComplete(EXIT_SUCCESS);
                return;
            }
            if(status != 0)
            {
                serious("Failed to connect pipe instance: {0}", status);
                m_pipe.Dispose();
                if(!CreateInstance())
                {
                    Workflow::SetComplete(EXIT_FAILURE);
                }
                return;//re-enter accept with a fresh instance
            }

            //Hand the connected instance to a session task, then immediately
            //create the next instance (one instance per connection replaces
            //Listen) so the Workflow re-enters accept ready to connect it.
            ref_of<io::Pipe>::type clientPipe = m_pipe;
            m_pipe.Dispose();
            if(!CreateInstance())
            {
                Workflow::SetComplete(EXIT_FAILURE);
                return;
            }

            log::debug("Accepted pipe connection, creating next instance.");
            {
                std::lock_guard<std::mutex> lock(m_sessionsMutex);
                ++m_activeSessions;
            }
            m_threadPool->PostTask(
                [this, clientPipe, protocol]()
                {
                    ServeClient(clientPipe, protocol);
                }
            );
        };

        SetInitialState(create);
    }

    //Run the accept workflow, then drain active client sessions before
    //returning. The accept loop exits via a cancellation that throws out of
    //the pending Connect, so the drain cannot live in a state Leave (the
    //exception path skips it). A session may still be writing its response or
    //awaiting the next read on an async Context that Role::Shutdown is about
    //to dispose; disposing a Context stops its IOCP event loop and abandons
    //pending completions, hanging the session task in ThreadPool::Wait. The
    //session tasks finish when their clients disconnect, and this runs on the
    //workflow thread while the Contexts are still alive.
    int PipeServer::Run()
    {
        int result = Workflow::Run();
        std::unique_lock<std::mutex> lock(m_sessionsMutex);
        m_sessionsDone.wait(lock, [this]{ return m_activeSessions == 0; });
        return result;
    }

    bool PipeServer::CreateInstance()
    {
        std::string name(m_pipeName.begin(), m_pipeName.end());
        filesystem::PipeIndex index(filesystem::Path("\\\\.\\pipe"), name);
        m_pipe = io::Pipe::Open(index, OpenFor::ReadWrite, WithFlags::NonBlock);
        if(m_pipe.IsNull())
        {
            serious("Can't create pipe instance for {0}", name);
            return false;
        }
        //Enroll before any overlapped operation: an unenrolled handle's
        //completion never reaches the event processor.
        m_ioSession->Enroll(*m_pipe);
        return true;
    }

    void PipeServer::Stop()
    {
        m_acceptCancel.request_cancellation();
    }

    void PipeServer::SetComplete()
    {
        if(!m_acceptCancel.is_cancellation_requested())
        {
            m_acceptCancel.request_cancellation();
        }
        Workflow::SetComplete();
    }

    //Serve a client on a pool thread. The only state is the client pipe and
    //protocol references transferred from the main server thread.
    void PipeServer::ServeClient(ref_of<io::Pipe>::type clientPipe, ref_of<pipeline::Protocol>::type protocol)
    {
        //Rename the thread for debugging to indicate a pipe client session
        CurrentThread::GetCurrent().SetName("Pipe Client");

        //Establish a base function context as if this was a new thread
        qor_pp_fcontext;

        //Configure the client session with it's own error and log handlers
        DefaultErrorHandler defaultErrorHandler;
        DefaultLogHandler defaultLogHandler(log::Level::Debug);
#ifndef NDEBUG
        defaultLogHandler.WriteToStandardOutput();
#endif//DEBUG
        auto logAggregator = AppBuilder().TheApplication(qor_shared)->GetRole(qor_shared)->GetFeature<qor::components::LogAggregatorService>();
        if(logAggregator.IsNotNull())
        {
            connect(defaultLogHandler, defaultLogHandler.GetForwardSignal(),
                logAggregator(qor_shared).Receiver(), &qor::components::LogReceiver::ReceiveLog,
                ConnectionKind::QueuedConnection);
        }

        //Run a client session workflow
        [[maybe_unused]] int notionalClientResult = new_ref<PipeSession>(clientPipe, protocol)->Run();

        //Session finished: release the drain gate in the accept state.
        {
            std::lock_guard<std::mutex> lock(m_sessionsMutex);
            --m_activeSessions;
        }
        m_sessionsDone.notify_all();
    }

}}}//qor::io::components
