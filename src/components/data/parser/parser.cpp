// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/parser/parser.md

#include "src/configuration/configuration.h"

#include <iostream>
#include <cstdio>
#include <typeinfo>

#include "src/platform/compiler/compiler.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "parser.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"
#include "src/qor/flyers/log/imperative.h"
#include "state.h"

namespace qor { namespace data {

    Parser::Parser() : Fastflow(){ }

    Parser::Parser(data::AbstractDataContext* context) : Fastflow(), m_context(context){ }

    Parser::~Parser() noexcept = default;

    data::AbstractDataContext* Parser::GetContext() const
    {
        return m_context;
    }

    void Parser::SetContext(data::AbstractDataContext* context)
    {
        m_context = context;
    }

    void Parser::PushNode(ref_of<parser::Node>::type node)
    {
        if(node.IsNotNull())
        {
            m_nodes.push(node);
        }
    }

    ref_of<parser::Node>::type& Parser::TopNode()
    {
        return m_nodes.top();
    }

    ref_of<parser::Node>::type Parser::PopNode()
    {
        ref_of<parser::Node>::type result;
        if(!m_nodes.empty())
        {
            result = m_nodes.top();
            m_nodes.pop();
        }
#ifndef NDEBUG
        else
        {
            Diagnostic();
        }
#endif
        return result;
    }

    //Call once all input data has been converted
    //Drains any remaining stack of AST Nodes into the
    //associated object model.
    void Parser::Drain()
    {
        qor_pp_ofcontext;
        while(!IsComplete() && (m_StepStack.size() > 0 ))
        {
            fastflow::Step* step = CurrentStep();
            //Cast while the step is certainly alive: a step that completes
            //inside Enter() pops itself, and PopStep() runs the parent's
            //Resume(), which often rebinds its m_child ref - freeing the
            //popped step. Only the still-on-stack case is safe to touch.
            parser::ParserState* state = dynamic_cast<parser::ParserState*>(step);
            step->Enter();
            //A stall is only real when the step that asked for more data is
            //still the one on top: Enter() may have popped it (the step that
            //asked is gone, the stack may even be empty - CurrentStep()
            //returns null there), pushed a child that now tops the stack (its
            //parent parks itself in MORE_DATA while a child runs), or
            //returned to a parent carrying a stale MORE_DATA result.
            if(state != nullptr
                && CurrentStep() == state
                && state->m_result.code == parser::Result::MORE_DATA)
            {
                log::debug("Parse ran out of data.");
                break;
            }
        }
        log::debug("Parse complete.");
    }

    //Parses up to the end of the available data
    //Intended to be called repeatedly as more data is available
    //until all the data is processed into AST Nodes
    void Parser::InnerParse()
    {
        qor_pp_ofcontext;

        while(!IsComplete() && (m_context->HasData() && m_StepStack.size() > 0 ))
        {
            CurrentStep()->Enter();
        }
#ifndef NDEBUG
        if(IsComplete())
        {
            log::debug("Initial parse complete.");
        }
        if(!m_context->HasData())
        {
            log::debug("Parse ran out of data.");
        }
#endif
    }

    void Parser::DumpTokenStack()
    {
#ifndef NDEBUG
        std::stack< fastflow::Step*, std::vector< fastflow::Step* > > copy = m_StepStack; // Copy the stack
        while (!copy.empty())
        {
            uint64_t token = dynamic_cast<parser::ParserState*>(copy.top())->GetToken();
            uint32_t first = dynamic_cast<parser::ParserState*>(copy.top())->m_result.first;
            std::cout << "token: " << token << " " << first << "\n";
            copy.pop();
        }
#endif
    }

    int Parser::SafeParse(bool drainOnly)
    {
        qor_pp_ofcontext;

        if(m_inError)
        {
            continuable("Parse error. Parser cannot continue.");
            return -1;
        }
        try
        {
            log::debug("Stacks on entry have {0} states, {1} nodes", m_StepStack.size(), m_nodes.size());
            //DumpTokenStack();
            (drainOnly || m_final) ? Drain() : InnerParse();
        }
        catch(const Serious& error)
        {
            log::imperative("Parser failed: {0}", error.what().Content());
            m_inError = true;
        }
        catch(const std::exception& e)
        {
            log::imperative("Parser failed: {0}", e.what());
            m_inError = true;
        }
        catch(...)
        {
            log::imperative("Parser failed due to unhandled exception.");
            m_inError = true;
        }

        log::debug("Stacks on exit has {0} states, {1} nodes", m_StepStack.size(), m_nodes.size());

        if(!m_final && m_StepStack.size() == 0 )
        {
            log::debug("Parse finished early.");

            if(m_nodes.size() == 0)
            {
                log::debug("Nothing found.");
            }
        }

        //DumpTokenStack();
        return m_result;
    }

    int Parser::FinalParse()
    {
        //qor_pp_ofcontext;

        if(m_final)
        {
            return m_result;
        }
        m_final = true;
        //log::debug("Entering final parse.");
        m_complete = false;
        if(m_StepStack.empty())
        {
            //log::debug("Final parse not required.");
            //log::debug("Stack has {0} states, {1} nodes", m_StepStack.size(), m_nodes.size());
            return m_result;
        }
        auto result = SafeParse();
        //log::debug("Final parse complete.");
        //log::debug("Stack has {0} states, {1} nodes", m_StepStack.size(), m_nodes.size());
        return result;
    }

    //Completes states that need no further input - a request whose body is
    //forbidden by its framing fields, for instance - without marking the
    //parse final, so a live stream can finish one document while still
    //expecting more data. States that are waiting for octets stay parked.
    int Parser::DrainParse()
    {
        if(m_inError)
        {
            continuable("Parse error. Parser cannot continue.");
            return -1;
        }
        if(m_StepStack.empty())
        {
            return m_result;
        }
        return SafeParse(true);
    }

    //Discards all per-document parse state so the Parser can be reused for a
    //fresh document. The step stack holds raw Step* whose owning references
    //live in m_stateCache and the caller's initial step, so it is discarded
    //outright (no Leave() calls) before those owners are released.
    void Parser::Reset()
    {
        m_inError = false;
        m_final = false;
        m_complete = false;
        m_result = 0;
        m_StepStack = std::stack< fastflow::Step*, std::vector< fastflow::Step* > >();
        while(!m_nodes.empty())
        {
            m_nodes.pop();
        }
        m_stateCache.clear();
    }

    int Parser::Parse()
    {
        qor_pp_ofcontext;

        log::debug("Partial parse starting.");
        m_final = false;
        m_complete = false;
        if(m_StepStack.empty())
        {
            serious("No initial state set for Parser.");
            return -1;
        }
        int result = SafeParse();
        log::debug("Partial parse complete.");
        return result;
    }

    bool Parser::IsFinal()
    {
        return m_final;
    }

    bool Parser::IsInError()
    {
        return m_inError;
    }

    void Parser::Diagnostic()
    {
        qor_pp_ofcontext;

        std::string finalParse = m_final ? "Yes" : "No";
        std::string inError = m_inError ? "Yes" : "No";

        log::debug("Parser diagnostics: In final parse = {0}, In Error = {1}, Node stack size = {2}, State stack size = {3}", finalParse, inError, m_nodes.size(), m_StepStack.size());

        if(m_nodes.size() > 0)
        {
            auto node = m_nodes.top();
            node->Diagnostic();
        }
    }

    std::vector< ref_of<fastflow::Step>::type >& Parser::GetStateCache(uint64_t token)
    {
        if(m_stateCache.find(token) == m_stateCache.end())
        {
            m_stateCache.insert({token, std::vector< ref_of<fastflow::Step>::type >()});
        }
        return m_stateCache.at(token);
    }
}}//qor::data
