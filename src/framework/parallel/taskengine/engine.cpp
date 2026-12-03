// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/parallel/taskengine/engine.md

#include "src/configuration/configuration.h"

#include <cassert>

#include "src/qor/flyers/error/error.h"
#include "engine.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/log.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/framework/app/role/role.h"
#include "src/framework/parallel/thread/threadpool.h"

namespace qor { namespace taskengine{

    Engine::Engine()
    {
        m_threadPool = nullptr;
    }

    Engine::~Engine() noexcept
    {
        assert(m_flows.empty());
    }

    void Engine::Setup()
    {
        m_threadPool = m_Role->GetFeature<thread::ThreadPool>();
    }

    void Engine::Shutdown()
    {
        std::scoped_lock l(m_mutex);
        for(auto& flow : m_flows)
        {
            flow.second->Cancelled.store(true);
        }
        //Engine must be started after threadpool so it will be stopped before threadpool is stopped.
        //The threadpool will wait for all tasks to complete before shutting down,
        //so we can be sure that all flows have been cancelled and finished before the threadpool is stopped.
    }

    auto Engine::PumpFlow(std::shared_ptr<Engine::FlowState> state) -> fire_and_forget<>
    {
        auto flow = state->taskFlow;
        try
        {
            while(!state->Cancelled.load())
            {
                co_await m_threadPool->Schedule();  // hop to a pool thread
                auto step = flow->NextTask();
                if(!step || !step()) break;
            }
        }
        catch(const Serious& error)
        {
            std::cerr << "Workflow failed due to: " << error.what().Content() << '\n';
        }
        catch(const std::exception& e)
        {
            std::cerr << "Workflow failed due to: " << e.what() << '\n';
        }
        catch(...)
        {
            std::cerr << "Workflow failed due to unhandled exception.\n";
        }
        FinishFlow(flow);   // erase registry entry, drop the ref
    }

    void Engine::AddTaskFlow(ref_of<ITaskFlow>::type taskFlow, std::function<void(void)> onComplete)
    {
        auto state = std::make_shared<FlowState>();
        state->taskFlow = taskFlow;
        state->OnComplete = onComplete;
        {
            std::scoped_lock l(m_mutex);
            if(!m_flows.emplace(taskFlow, state).second) return;
        }
        PumpFlow(state);   // fire_and_forget starts eagerly, frame self-destroys
    }

    void Engine::CancelTaskFlow(ref_of<ITaskFlow>::type taskFlow)
    {
        std::scoped_lock l(m_mutex);
        auto it = m_flows.find(taskFlow);
        if(it != m_flows.end())
        {
            it->second->Cancelled.store(true);
        }
    }

    void Engine::FinishFlow(ref_of<ITaskFlow>::type taskFlow)
    {
        std::scoped_lock l(m_mutex);
        auto it = m_flows.find(taskFlow);
        if(it != m_flows.end() && it->second->OnComplete)
        {
            it->second->OnComplete();
        }
        m_flows.erase(taskFlow);
    }

}}//qor::taskengine