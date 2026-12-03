// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/app/workflow/taskflow.md

#include "src/configuration/configuration.h"

#include <iostream>

#include "taskflow.h"
#include "src/qor/flyers/error/error.h"
#include "src/framework/app/application/builder.h"
#include "src/framework/parallel/taskengine/engine.h"

namespace qor{

    namespace taskflow{

        State::State(Taskflow* taskflow) : m_Taskflow(taskflow)
        {
            Enter = std::bind(&Taskflow::Enter, taskflow);
            Suspend = std::bind(&Taskflow::Suspend, taskflow);
            Resume = std::bind(&Taskflow::Resume, taskflow);
            Leave = std::bind(&Taskflow::Leave, taskflow);
        }

        State::~State() = default;
    }//qor::workflow

    Taskflow::Taskflow(){ }
    Taskflow::~Taskflow() = default;

    Taskflow::Taskflow(const Taskflow& src) : Taskflow()
    {
        *this = src;
    }

    Taskflow& Taskflow::operator = (const Taskflow& src)
    {
        m_result = src.m_result;
        m_StateStack = src.m_StateStack;
        m_initialState = src.m_initialState;
        m_RunState = src.m_RunState;
        return *this;
    }

    int Taskflow::Setup()
    {
        m_RunState = taskflow::RunState::Initial;
        if(m_StateStack.empty())
        {
            m_RunState = taskflow::RunState::Complete;
            serious("No initial state set for taskflow.");
            return 0;
        }

        m_initialTask = [this]() -> bool {
                CurrentState()->Enter();
                m_RunState = IsComplete() ? taskflow::RunState::Complete : taskflow::RunState::Running;
                return !IsComplete();
            };
        m_runningTask = [this]() -> bool {
                if(!IsComplete())
                {
                    return CurrentState()->Enter();
                }
                else
                {
                    m_RunState = taskflow::RunState::Drain;
                    return !m_StateStack.empty();
                }
            };
        m_drainTask = [this]() -> bool {
                if(!m_StateStack.empty())
                {
                    PopState();
                    return !m_StateStack.empty();
                }
                m_RunState = taskflow::RunState::Complete;
                return false;
            };
        return 0;
    }

    std::function<bool(void)> Taskflow::NextTask()
    {
        switch(m_RunState)
        {
            case taskflow::RunState::Initial:
                return m_initialTask;
            case taskflow::RunState::Running:
                return m_runningTask;
            case taskflow::RunState::Drain:
                return m_drainTask;
            case taskflow::RunState::Complete:
            default:
                return [this]() -> bool { return false; };
        }
    }

    bool Taskflow::Enter()
    {
        m_RunState = taskflow::RunState::Complete;
        return m_RunState != taskflow::RunState::Complete;
    }

    bool Taskflow::Suspend()
    {
        return m_RunState != taskflow::RunState::Complete;
    }

    bool Taskflow::Resume()
    {
        return m_RunState != taskflow::RunState::Complete;
    }

    bool Taskflow::Leave()
    {
        return m_RunState != taskflow::RunState::Complete;
    }

    ref_of<taskflow::State>::type Taskflow::CurrentState()
    {
        if( !m_StateStack.empty() )
        {
            return m_StateStack.top().Clone();
        }
        return nullptr;
    }

    ref_of<taskflow::State>::type Taskflow::GetInitialState() const
    {
        return m_initialState;
    }

    void Taskflow::SetInitialState(ref_of<taskflow::State>::type initialState)//weak pointer
    {
        if(initialState && m_StateStack.empty())
        {
            m_initialState = initialState;
            m_StateStack.push(initialState.Clone());
            m_RunState = taskflow::RunState::Initial;
        }
    }

    void Taskflow::SetState(ref_of<taskflow::State>::type newState)
    {
        if(newState)
        {
            if(!m_StateStack.empty())
            {
                ref_of<taskflow::State>::type currentState = CurrentState();
                if(currentState)
                {
                    currentState->Leave();
                }
                m_StateStack.pop();
            }
            m_StateStack.push(newState.Clone());
        }
    }

    void Taskflow::PushState(ref_of<taskflow::State>::type newState)
    {
        if(newState)
        {
            if(!m_StateStack.empty())
            {
                ref_of<taskflow::State>::type currentState = CurrentState();
                if(currentState)
                {
                    currentState->Suspend();
                }
            }
            m_StateStack.push(newState.Clone());
        }
    }

    void Taskflow::PopState()
    {
        if(!m_StateStack.empty())
        {
    		ref_of<taskflow::State>::type currentState = CurrentState();
            if(currentState)
            {
    	    	currentState->Leave();
            }
            m_StateStack.pop();
            if(!m_StateStack.empty())
            {
                ref_of<taskflow::State>::type newCurrentState = CurrentState();
                if(newCurrentState)
                {
        	        newCurrentState->Resume();
                }
            }
            else
            {
                SetComplete();
            }
        }
    }

    bool Taskflow::IsComplete() const
    {
        return m_RunState == taskflow::RunState::Complete;
    }

    void Taskflow::SetComplete()
    {
        m_RunState = taskflow::RunState::Complete;
    }

    void Taskflow::SetComplete(int result)
    {
        SetResult(result);
        m_RunState = taskflow::RunState::Complete;
    }

    void Taskflow::SetResult(int result)
    {
        m_result = result;
    }

}//qor
