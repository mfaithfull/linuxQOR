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
#include <atomic>
#include <mutex>
#include <condition_variable>

namespace qor{ namespace io{ namespace components {

    class qor_pp_module_interface_gcc(QOR_PIPESERVER) PipeServer : public Workflow
    {
    public:

        qor_pp_module_interface(QOR_PIPESERVER) PipeServer(const string_t& pipeName, ref_of<pipeline::Protocol>::type protocol);
        qor_pp_module_interface(QOR_PIPESERVER) void Stop();
        qor_pp_module_interface(QOR_PIPESERVER) virtual int Run() override;
        qor_pp_module_interface(QOR_PIPESERVER) virtual void SetComplete() override;

    private:

        void ServeClient(ref_of<io::Pipe>::type clientPipe, ref_of<pipeline::Protocol>::type protocol);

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

        //Active client sessions. The workflow must not complete (and let
        //Role::Shutdown dispose the async Contexts) while a session still has
        //in-flight async I/O on a Context: disposing a Context stops its IOCP
        //event loop and abandons pending completions, so the session's
        //sync_wait never resumes and ThreadPool::Wait hangs. The accept state
        //drains this count to zero before completing.
        unsigned m_activeSessions{0};
        std::mutex m_sessionsMutex;
        std::condition_variable m_sessionsDone;
    };

}}}//qor::io::components

#endif//QOR_PP_H_COMPONENTS_PIPES_SERVER
