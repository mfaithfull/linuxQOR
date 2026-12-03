// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipes/server/pipesession.md

#ifndef QOR_PP_H_COMPONENTS_PIPE_SESSION
#define QOR_PP_H_COMPONENTS_PIPE_SESSION

#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/framework/app/workflow/workflow.h"
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/framework/io/async/service.h"
#include "src/framework/app/application/application.h"
#include "src/qor/flyers/log/debug.h"
#include "src/qor/flyers/error/error.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/data/pipeline/pipeline.h"
#include "pipesessionpipeline.h"

namespace qor{ namespace io{ namespace components {

    class PipeSession : public Workflow
    {
    public:

        PipeSession(ref_of<io::Pipe>::type pipe, ref_of<pipeline::Protocol>::type protocol) :
            connected(new_ref<workflow::State>(this)),
            running(new_ref<workflow::State>(this)),
            disconnect(new_ref<workflow::State>(this)),
            m_pipe(pipe)
        {
            log::debug("Setting up a pipe client session");

            connected->Enter = [this,protocol]()->void
            {
                qor_pp_ofcontext;
                log::debug("Servicing a connected pipe client");
                m_ioSession = AppBuilder().TheApplication()(qor_shared).GetRole(qor_shared)->GetFeature<async::Service>()(qor_shared).GetSession();
                //No idle read timeout: connected pipes never really time out
                //(no pipe equivalent to SetRecvTimeout).
                m_pipeline = new_ref<PipeSessionPipeline>(m_pipe, m_ioSession, protocol);
                SetState(running);
            };

            running->Enter = [this]()->void
            {
                qor_pp_ofcontext;
                size_t unitsPumped = 0;
                pipeline::FlowState flowState = m_pipeline->PumpSome(unitsPumped);
                if(!unitsPumped || pipeline::IsFailure(flowState))
                {
                    SetState(disconnect);
                }
                else
                {
                    log::debug("Responded to pipe client with {0} bytes.", unitsPumped);
                    ++m_requestsHandled;
                    //Flush a response the filter is still streaming before
                    //waiting on the next request: a body larger than the
                    //filter buffer spans several pumps (D77).
                    while(m_pipeline->HasPendingOutput())
                    {
                        size_t drained = 0;
                        flowState = m_pipeline->PumpSome(drained);
                        if(!drained || pipeline::IsFailure(flowState))
                        {
                            break;
                        }
                    }
                    if(pipeline::IsFailure(flowState))
                    {
                        SetState(disconnect);
                    }
                    //The protocol filter has decided persistence for the last
                    //request it handled; the response is already flushed, so
                    //closing here is safe. Recycle the session at the limit.
                    else if(!m_pipeline->KeepAlive() || m_requestsHandled >= maxRequestsPerConnection)
                    {
                        SetState(disconnect);
                    }
                }
            };

            disconnect->Enter = [this]()->void
            {
                qor_pp_ofcontext;
                log::debug("Disconnecting pipe client");
                m_pipe->Disconnect();
                SetComplete(EXIT_SUCCESS);
                PopState();
            };

            SetInitialState(connected);
        }

        ~PipeSession()
        {
            log::debug("Ending pipe client session");
#ifndef NDEBUG
            CurrentThread::GetCurrent().SetName("pool");//reset the thread name as we're about to hand it back to the pool
#endif//DEBUG
        }

    private:

        //Connection policy limit for a session on the thread-per-connection
        //model: recycle rather than let a connection live forever.
        static constexpr size_t maxRequestsPerConnection = 100;

        //The 3 states of a per-client session
        ref_of<workflow::State>::type connected;
        ref_of<workflow::State>::type running;
        ref_of<workflow::State>::type disconnect;

        //session data
        ref_of<io::Pipe>::type m_pipe;
        ref_of<async::Context::Session>::type m_ioSession;
        ref_of<PipeSessionPipeline>::type m_pipeline;
        size_t m_requestsHandled{0};

    };

}}}//qor::io::components

#endif//QOR_PP_H_COMPONENTS_PIPE_SESSION
