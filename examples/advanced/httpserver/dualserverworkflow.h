// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_HTTPSERVER_DUALSERVERWORKFLOW
#define QOR_PP_H_EXAMPLES_HTTPSERVER_DUALSERVERWORKFLOW

#include <thread>

#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/framework/app/workflow/workflow.h"
#include "src/components/io/network/server/netserver.h"

namespace qor{ namespace examples { namespace httpserver {

    //Runs a plain and a TLS NetworkServer side by side: the plain endpoint
    //gets its own thread (with its own flyer handlers, like a pool client
    //thread) and the TLS endpoint drives this workflow's thread.
    class DualServerWorkflow : public Workflow
    {
    public:

        DualServerWorkflow(
            ref_of<io::network::components::NetworkServer>::type httpServer,
            ref_of<io::network::components::NetworkServer>::type httpsServer
        ) : running(new_ref<workflow::State>(this)), m_httpServer(httpServer), m_httpsServer(httpsServer)
        {
            running->Enter = [this]()->void
            {
                qor_pp_ofcontext;

                m_httpThread = std::jthread([this]
                {
                    qor_pp_fcontext;
                    DefaultErrorHandler errorHandler;
                    DefaultLogHandler logHandler(qor::log::Level::Debug);
                    logHandler.WriteToStandardOutput();
                    m_httpServer->Run();
                });

                SetComplete(m_httpsServer->Run());
                m_httpServer->Stop();
                m_httpThread.join();
            };

            SetInitialState(running);
        }

    private:

        ref_of<workflow::State>::type running;
        ref_of<io::network::components::NetworkServer>::type m_httpServer;
        ref_of<io::network::components::NetworkServer>::type m_httpsServer;
        std::jthread m_httpThread;
    };

}}}//qor::examples::httpserver

#endif//QOR_PP_H_EXAMPLES_HTTPSERVER_DUALSERVERWORKFLOW
