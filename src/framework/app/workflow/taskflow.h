// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/app/workflow/taskflow.md

#ifndef QOR_PP_H_FRAMEWORK_WORKFLOW_TASKFLOW
#define QOR_PP_H_FRAMEWORK_WORKFLOW_TASKFLOW

#include <stack>
#include <functional>

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "iworkflow.h"
#include "src/framework/parallel/taskengine/itaskflow.h"

namespace qor{

    class qor_pp_module_interface_gcc(QOR_WORKFLOW) Taskflow;

    namespace taskflow{

        class qor_pp_module_interface(QOR_WORKFLOW) State
        {
        public:

            typedef ref_of<State>::type ref;

            std::function<bool(void)> Enter;
            std::function<bool(void)> Suspend;
            std::function<bool(void)> Resume;
            std::function<bool(void)> Leave;

            State(Taskflow* taskflow);
            State& operator = (const State&) = delete;
            State(const State&) = delete;
            virtual ~State();

        protected:

            Taskflow* m_Taskflow;
        };

        enum class RunState
        {
            Initial,
            Running,
            Drain,
            Complete
        };
    }//qor::taskflow

    class qor_pp_module_interface_gcc(QOR_WORKFLOW) Taskflow : public workflow::IWorkflow, public taskengine::ITaskFlow
    {
    public:

        qor_pp_module_interface(QOR_WORKFLOW) Taskflow();
        qor_pp_module_interface(QOR_WORKFLOW) virtual ~Taskflow();
        qor_pp_module_interface(QOR_WORKFLOW) Taskflow(const Taskflow& src);
        qor_pp_module_interface(QOR_WORKFLOW) Taskflow& operator = (const Taskflow& src);
        qor_pp_module_interface(QOR_WORKFLOW) virtual int Setup();

        template< typename workflow_config_func>
        int Setup(workflow_config_func&& configure)
        {
            configure(*this);
            return Setup();
        }

        qor_pp_module_interface(QOR_WORKFLOW) virtual bool IsComplete() const;
        qor_pp_module_interface(QOR_WORKFLOW) void SetInitialState(ref_of<taskflow::State>::type state);
        qor_pp_module_interface(QOR_WORKFLOW) void SetState(ref_of<taskflow::State>::type state);
        qor_pp_module_interface(QOR_WORKFLOW) void PushState(ref_of<taskflow::State>::type state);
        qor_pp_module_interface(QOR_WORKFLOW) void PopState();
        qor_pp_module_interface(QOR_WORKFLOW) virtual void SetComplete() override;
        qor_pp_module_interface(QOR_WORKFLOW) void SetComplete(int result);
        qor_pp_module_interface(QOR_WORKFLOW) void SetResult(int result);

        qor_pp_module_interface(QOR_WORKFLOW) virtual bool Enter();
        qor_pp_module_interface(QOR_WORKFLOW) virtual bool Suspend();
        qor_pp_module_interface(QOR_WORKFLOW) virtual bool Resume();
        qor_pp_module_interface(QOR_WORKFLOW) virtual bool Leave();

        qor_pp_module_interface(QOR_WORKFLOW) ref_of<taskflow::State>::type GetInitialState() const;
        qor_pp_module_interface(QOR_WORKFLOW) ref_of<taskflow::State>::type CurrentState();

        qor_pp_module_interface(QOR_WORKFLOW) virtual std::function<bool(void)> NextTask();

    protected:

        std::function<bool(void)> m_initialTask;
        std::function<bool(void)> m_runningTask;
        std::function<bool(void)> m_drainTask;

        int m_result{0};
        ref_of<taskflow::State>::type m_initialState;
        std::stack< ref_of<taskflow::State>::type > m_StateStack;
        taskflow::RunState m_RunState{taskflow::RunState::Initial};

    };

}//qor

#endif//QOR_PP_H_FRAMEWORK_WORKFLOW_TASKFLOW
