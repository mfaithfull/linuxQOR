// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/server/netsession.md

#ifndef QOR_PP_H_COMPONENTS_NETWORK_SESSION
#define QOR_PP_H_COMPONENTS_NETWORK_SESSION

#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/framework/app/workflow/workflow.h"
#include "src/framework/io/network/sockets.h"
#include "src/framework/io/network/socket.h"
#include "src/framework/io/async/service.h"
#include "src/framework/app/application/application.h"
#include "src/qor/flyers/log/debug.h"
#include "src/qor/flyers/error/error.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/data/pipeline/pipeline.h"
#include <ctime>
#include "sessionpipeline.h"

namespace qor{ namespace io{ namespace network { namespace components {

    class NetworkSession : public Workflow
    {
    public:

        NetworkSession(ref_of<network::Socket>::type socket, ref_of<pipeline::Protocol>::type protocol) :
            connected(new_ref<workflow::State>(this)),
            running(new_ref<workflow::State>(this)),
            disconnect(new_ref<workflow::State>(this)),
            m_socket(socket)
        {
            log::debug("Setting up a client session {0}", m_socket->m_fd);

            connected->Enter = [this,protocol]()->void
            {
                qor_pp_ofcontext;
                log::debug("Servicing a connected client {0}", m_socket->m_fd);
                //A Bluetooth RFCOMM client arrives through a blocking accept(), which
                //returns a socket that was never created overlapped, so it cannot
                //complete IO through the completion port. Serve it on the blocking
                //path (no IO session) instead of the overlapped WSARecv/WSASend one;
                //RFCOMM only guarantees blocking I/O anyway. IP sockets keep the
                //session-backed async path.
                if(m_socket->GetAddressFamily() == network::sockets::eAddressFamily::AF_Bth)
                {
                    m_ioSession.Dispose();
                }
                else
                {
                    m_ioSession = AppBuilder().TheApplication()(qor_shared).GetRole(qor_shared)->GetFeature<async::Service>()(qor_shared).GetSession();
                }
                //An idle connection must not pin a pool thread forever: a read
                //that times out ends the session like a zero-byte read.
                m_socket->SetRecvTimeout(idleReadTimeoutSeconds, 0);
                m_pipeline = new_ref<SessionPipeline>(m_socket, m_ioSession, protocol);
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
                    log::debug("Responded to client {0} with {1} bytes.", m_socket->m_fd, unitsPumped);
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
                log::debug("Disconnecting client {0}", m_socket->m_fd);
                m_socket->Shutdown(network::sockets::ShutdownReadWrite);
                SetComplete(EXIT_SUCCESS);
                PopState();
            };

            SetInitialState(connected);
        }

        ~NetworkSession()
        {
            log::debug("Ending client session {0}", m_socket->m_fd);
#ifndef NDEBUG
            CurrentThread::GetCurrent().SetName("pool");//reset the thread name as we're about to hand it back to the pool
#endif//DEBUG
        }

    private:

        //Connection policy limits for a session on the thread-per-connection
        //model: recycle rather than let a connection live forever.
        static constexpr size_t maxRequestsPerConnection = 100;
        static constexpr time_t idleReadTimeoutSeconds = 30;

        //The 3 states of a per-client session
        ref_of<workflow::State>::type connected;
        ref_of<workflow::State>::type running;
        ref_of<workflow::State>::type disconnect;

        //session data
        ref_of<network::Socket>::type m_socket;
        ref_of<async::Context::Session>::type m_ioSession;
        ref_of<SessionPipeline>::type m_pipeline;
        size_t m_requestsHandled{0};

    };

}}}}//qor::io::network::components

#endif//QOR_PP_H_COMPONENTS_NETWORK_SESSION
