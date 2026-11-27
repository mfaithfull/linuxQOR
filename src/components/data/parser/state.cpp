// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/parser/state.md

#include "src/configuration/configuration.h"

#include <iostream>

#include "src/platform/compiler/compiler.h"
#include "state.h"
#include "context.h"
#include "parser.h"

namespace qor { namespace data { namespace parser {

    ParserState::ParserState(Parser* parser, uint64_t token) : fastflow::Step(parser), m_parser(parser)
    {
        m_result.code = Result::UNINITIALIZED;
        m_result.length = 0;
        m_token = token;

        Leave = [this]()
        {
            if(m_result.code == Result::FAILURE)
            {
                Fail();
            }
            else if(m_result.code == Result::SUCCESS && m_result.length > 0 && m_result.token > static_cast<uint64_t>(eToken::Lexical))
            {
                if(m_token == static_cast<uint64_t>(eToken::Lexical))
                {
                    m_token = m_result.token;
                }
                Emit();
            }
            else if(m_result.code == Result::MORE_DATA)
            {
                #ifndef NDEBUG
                std::cout << "Ran out of data before we could decide. Reenter with more data to try again." << std::endl;
                #endif
            }
            else if(GetParser()->IsFinal() && m_result.token > static_cast<uint64_t>(eToken::Lexical))
            {
                Emit();
            }
        };
    }

    ParserState::~ParserState() noexcept = default;

    void ParserState::Reset()
    {
        m_result.code = Result::UNINITIALIZED;
        m_result.first = 0;
        m_result.m_position = 0;
        m_result.length = 0;
    }

    uint64_t ParserState::GetToken()
    {
        return m_token;
    }

    data::AbstractDataContext* ParserState::GetContext()
    {
        return m_parser->GetContext();
    }

    Fastflow* ParserState::Workflow()
    {
        //m_Fastflow is already a Fastflow*, so the cast can never change the pointer. A dynamic_cast
        //here costs a full RTTI walk per state transition (see verification log 2026-10-22).
        return m_Fastflow;
    }

    Parser* ParserState::GetParser()
    {
        return m_parser;
    }
    
    void ParserState::Prepare()
    {        
        //Default leaf states don't require a prepare step
    }
    
    void ParserState::Emit()
    {
        //Default leaf states emit a leaf node which is just a token
        GetParser()->PushNode(new_ref<Node>(m_token));
    }

    void ParserState::Fail()
    {        
        //Must undo anything done in Prepare
        //Failures are not final, just a dead end in the parse. Another later branch/option may succeed.
    }

    void ParserState::UnwindNodes()
    {
        auto node = GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != m_token)
        {
            node = GetParser()->PopNode();
        }
    }
    

}}}//qor::data::parser
