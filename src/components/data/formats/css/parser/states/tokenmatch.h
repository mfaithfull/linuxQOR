// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/tokenmatch.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_TOKENMATCH
#define QOR_PP_H_DATA_CSS_PARSER_STATES_TOKENMATCH

#include <initializer_list>
#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "../tokenvalue.h"
#include "../tokens.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Matches one cssToken kind from the BufferContext<cssTokenValue> stream.
    class TokenIs final : public ParserState
    {
    public:

        TokenIs(Parser* parser, cssToken kind, uint64_t token = static_cast<uint64_t>(eToken::Lexical), bool skipWhitespace = true)
            : ParserState(parser, token),
              m_kind(static_cast<uint32_t>(kind)),
              m_skipWhitespace(skipWhitespace && kind != cssToken::whitespace)
        {
            Enter = [this]()
            {
                Prepare();
                pipeline::BufferContext<cssTokenValue>* context = static_cast<pipeline::BufferContext<cssTokenValue>*>(GetContext());
                cssTokenValue* data = nullptr;
                size_t skipped = 0;

                while(m_skipWhitespace && context->GetItem(data))
                {
                    if(data->m_kind != static_cast<uint32_t>(cssToken::whitespace))
                    {
                        context->RejectItem();
                        break;
                    }
                    context->ConsumeItem();
                    ++skipped;
                    data = nullptr;
                }

                if(context->GetItem(data))
                {
                    if(data->m_kind == m_kind)
                    {
                        m_lastToken = *data;
                        m_result.first = data->m_kind;
                        m_result.m_position = context->GetPosition();
                        context->ConsumeItem();
                        m_result.token = m_token;
                        m_result.length = 1 + skipped;
                        m_result.code = Result::SUCCESS;
                        Workflow()->PopStep();
                    }
                    else
                    {
                        context->RejectItem();
                        m_result.code = Result::FAILURE;
                        m_result.m_position = context->GetPosition();
                        m_result.length = 0;
                        Workflow()->PopStep();
                    }
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                    if(GetParser()->IsFinal())
                    {
                        m_result.code = Result::FAILURE;
                        Workflow()->PopStep();
                    }
                }
            };
        }

        virtual ~TokenIs() = default;

        virtual void Reset() override
        {
            ParserState::Reset();
            m_lastToken = cssTokenValue{};
        }

        virtual void Emit() override
        {
        }

        const cssTokenValue& LastToken() const
        {
            return m_lastToken;
        }

    private:

        uint32_t m_kind;
        bool m_skipWhitespace;
        cssTokenValue m_lastToken{};
    };

    //Matches any cssToken kind from a small ctor-set.
    class TokenOneOf final : public ParserState
    {
    public:

        TokenOneOf(Parser* parser, std::initializer_list<cssToken> kinds, uint64_t token = static_cast<uint64_t>(eToken::Lexical), bool skipWhitespace = true)
            : ParserState(parser, token),
              m_skipWhitespace(skipWhitespace)
        {
            for(cssToken kind : kinds)
            {
                uint32_t kindValue = static_cast<uint32_t>(kind);
                m_kinds.push_back(kindValue);
                if(kindValue == static_cast<uint32_t>(cssToken::whitespace))
                {
                    m_skipWhitespace = false;
                }
            }

            Enter = [this]()
            {
                Prepare();
                pipeline::BufferContext<cssTokenValue>* context = static_cast<pipeline::BufferContext<cssTokenValue>*>(GetContext());
                cssTokenValue* data = nullptr;
                size_t skipped = 0;

                while(m_skipWhitespace && context->GetItem(data))
                {
                    if(data->m_kind != static_cast<uint32_t>(cssToken::whitespace))
                    {
                        context->RejectItem();
                        break;
                    }
                    context->ConsumeItem();
                    ++skipped;
                    data = nullptr;
                }

                if(context->GetItem(data))
                {
                    bool matched = false;
                    for(uint32_t kind : m_kinds)
                    {
                        if(data->m_kind == kind)
                        {
                            matched = true;
                            break;
                        }
                    }

                    if(matched)
                    {
                        m_lastToken = *data;
                        m_result.first = data->m_kind;
                        m_result.m_position = context->GetPosition();
                        context->ConsumeItem();
                        m_result.token = m_token;
                        m_result.length = 1 + skipped;
                        m_result.code = Result::SUCCESS;
                        Workflow()->PopStep();
                    }
                    else
                    {
                        context->RejectItem();
                        m_result.code = Result::FAILURE;
                        m_result.m_position = context->GetPosition();
                        m_result.length = 0;
                        Workflow()->PopStep();
                    }
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                    if(GetParser()->IsFinal())
                    {
                        m_result.code = Result::FAILURE;
                        Workflow()->PopStep();
                    }
                }
            };
        }

        virtual ~TokenOneOf() = default;

        virtual void Reset() override
        {
            ParserState::Reset();
            m_lastToken = cssTokenValue{};
        }

        virtual void Emit() override
        {
        }

        const cssTokenValue& LastToken() const
        {
            return m_lastToken;
        }

    private:

        std::vector<uint32_t> m_kinds;
        bool m_skipWhitespace;
        cssTokenValue m_lastToken{};
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::TokenIs, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::TokenIs>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::TokenOneOf, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::TokenOneOf>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_TOKENMATCH
