// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/parallel/taskengine/engine.md

#ifndef QOR_PP_H_FRAMEWORK_PARALLEL_TASKENGINE_ENGINE
#define QOR_PP_H_FRAMEWORK_PARALLEL_TASKENGINE_ENGINE

#include <atomic>
#include <coroutine>
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/instance/singleton.h"
#include "src/qor/memory/factory/factory.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/factory/externalfactory.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/app/role/ifeature.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/parallel/task/fireandforget.h"
#include "itaskflow.h"

namespace qor{ bool qor_pp_module_interface(QOR_TASKENGINE) ImplementsTaskEngine();}

namespace qor { namespace taskengine{

    class qor_pp_module_interface(QOR_TASKENGINE) Engine : public app::IFeature
    {
    public:

        struct FlowState
        {
            ref_of<ITaskFlow>::type taskFlow;
            std::function<void(void)> OnComplete;
            std::atomic<bool> Cancelled{false};
        };

        Engine();
        ~Engine() noexcept;

		Engine(Engine&& other) = delete;
		Engine(const Engine& other) = delete;
		Engine& operator=(Engine&& other) = delete;
		Engine& operator=(const Engine& other) = delete;

        virtual void Setup();
        virtual void Shutdown();

        void AddTaskFlow(ref_of<ITaskFlow>::type taskFlow, std::function<void(void)> onComplete = nullptr);
        void CancelTaskFlow(ref_of<ITaskFlow>::type taskFlow);

    private:

        auto PumpFlow(std::shared_ptr<Engine::FlowState> state) ->fire_and_forget<>;
        void FinishFlow(ref_of<ITaskFlow>::type taskFlow);

        std::mutex m_mutex;
        ref_of<thread::ThreadPool>::type m_threadPool;
        std::unordered_map<ITaskFlow*, std::shared_ptr<FlowState>> m_flows;
    };
    } //taskengine

    qor_pp_declare_instancer_of(taskengine::Engine, SingletonInstancer);
    qor_pp_declare_factory_of(taskengine::Engine, ExternalFactory);
    constexpr GUID TaskEngineGUID = {0x875a8b4e, 0x69b4, 0x4672, {0xa7, 0x2e, 0xb0, 0xfb, 0xd5, 0xe2, 0xbf, 0x43}};
    qor_pp_declare_guid_of(taskengine::Engine, TaskEngineGUID);

}//qor

#endif//QOR_PP_H_FRAMEWORK_PARALLEL_TASKENGINE_ENGINE
