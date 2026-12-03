// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipes/server/pipeserver.md

#ifndef QOR_PP_H_COMPONENTS_PIPES_SERVER
#define QOR_PP_H_COMPONENTS_PIPES_SERVER

#include "src/qor/flyers/interception/functioncontext.h"
#include "src/framework/app/workflow/workflow.h"
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/framework/io/async/service.h"
#include "src/framework/app/application/application.h"
#include "src/qor/flyers/log/debug.h"
#include "src/qor/flyers/error/error.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/parallel/task/cancellation/cancellationsource.h"
#include "src/framework/data/pipeline/protocol.h"

namespace qor{ namespace io{ namespace components {

    class qor_pp_module_interface_gcc(QOR_PIPESERVER) PipeServer : public Workflow
    {
    public:

        qor_pp_module_interface(QOR_PIPESERVER) PipeServer(const string_t& pipeName, ref_of<pipeline::Protocol>::type protocol);
        qor_pp_module_interface(QOR_PIPESERVER) void Stop();

    private:

        static void ServeClient(ref_of<io::Pipe>::type clientPipe, ref_of<pipeline::Protocol>::type protocol);

        bool CreateInstance();

        //The 2 states of a named-pipe server workflow
        ref_of<workflow::State>::type create;
        ref_of<workflow::State>::type accept;

        //Features needed
        ref_of<thread::ThreadPool>::type m_threadPool;
        ref_of<async::Context::Session>::type m_ioSession;

        //Pipe name and the current server instance
        string_t m_pipeName;
        ref_of<io::Pipe>::type m_pipe;

        CancellationSource m_acceptCancel;
    };

}}}//qor::io::components

#endif//QOR_PP_H_COMPONENTS_PIPES_SERVER
