// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/requestgenerator/requestgenerator.md

#include "src/configuration/configuration.h"

#include <format>
#include <string>

#include "requestgenerator.h"
#include "state.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/imperative.h"

namespace qor { namespace components { namespace protocols { namespace http {

    HTTPRequestGenerator::HTTPRequestGenerator(ref_of<Context>::type context) : Workflow(), m_context(context)
    {
        SetInitialState(new_ref<RequestGenInitial>(this));
    }

    void HTTPRequestGenerator::Reset()
    {
        m_complete = false;
        m_result = 0;
        m_StateStack = std::stack< ref_of<workflow::State>::type >();
        if(m_initialState.IsNotNull())
        {
            m_StateStack.push(m_initialState.Clone());
        }
    }

    int HTTPRequestGenerator::Run()
    {
        if(m_complete)
        {
            note("Generator already complete. Nothing more to generate.");
            return 0;
        }
        if(m_StateStack.empty())
        {
            serious("No initial state set for HTTPRequestGenerator.");
            return -1;
        }
        m_complete = false;
        try
        {
            while(!IsComplete() && m_context->HasSpace())
            {
                auto ref = CurrentState().operator->();
                if(ref)
                {
                    ref->Enter();
                }
            }
            if(IsComplete())
            {
                note("Generator completed successfully within available buffer.");
            }
            if(!m_context->HasSpace())
            {
                note("Filled output buffer. Run generator again after flushing.");
            }
        }
        catch(const Serious& error)
        {
            m_result = -1;
            log::imperative("HTTPRequestGenerator failed: {0}", error.what().Content());
        }
        catch(const std::exception& e)
        {
            m_result = -1;
            log::imperative("HTTPRequestGenerator failed: {0}", e.what());
        }
        catch(...)
        {
            m_result = -1;
            log::imperative("HTTPRequestGenerator failed due to unhandled exception.");
        }

        std::string stackNote = std::format("Stack on exit has {0} states.", m_StateStack.size());
        note(stackNote);
        return m_result;
    }

}}}}//qor::components::protocols::http
