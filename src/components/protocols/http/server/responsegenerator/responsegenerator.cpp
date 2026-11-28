// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/responsegenerator/responsegenerator.md

#include "src/configuration/configuration.h"

#include <format>
#include <string>

#include "responsegenerator.h"
#include "state.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/imperative.h"

namespace qor { namespace components { namespace protocols { namespace http { namespace responsegenerator {

    HTTPResponseGenerator::HTTPResponseGenerator(ref_of<Context>::type context) : Workflow(), m_context(context)
    {
        SetInitialState(new_ref<ResponseGenInitial>(this));
    }

    int HTTPResponseGenerator::Run()
    {
        if(m_complete)
        {
            note("Response generator already complete. Nothing more to generate.");
            return 0;
        }
        if(m_StateStack.empty())
        {
            serious("No initial state set for HTTPResponseGenerator.");
            return -1;
        }
        if(m_response.IsNull() || !m_response->IsStatusSet())
        {
            serious("HTTPResponseGenerator has no response with a valid status to generate.");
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
                note("Response generator completed successfully within available buffer.");
            }
            if(!m_context->HasSpace())
            {
                note("Filled output buffer. Run generator again after flushing.");
            }
        }
        catch(const Serious& error)
        {
            m_result = -1;
            log::imperative("HTTPResponseGenerator failed: {0}", error.what().Content());
        }
        catch(const std::exception& e)
        {
            m_result = -1;
            log::imperative("HTTPResponseGenerator failed: {0}", e.what());
        }
        catch(...)
        {
            m_result = -1;
            log::imperative("HTTPResponseGenerator failed due to unhandled exception.");
        }

        std::string stackNote = std::format("Stack on exit has {0} states.", m_StateStack.size());
        note(stackNote);
        return m_result;
    }

}}}}}//qor::components::protocols::http::responsegenerator
