// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/recovery.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_RECOVERY
#define QOR_PP_H_DATA_CSS_PARSER_STATES_RECOVERY

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "../tokenvalue.h"
#include "../tokens.h"

namespace qor { namespace data { namespace parser { namespace css {

    //D125 drop-rule recovery: consume tokens to a top-level semicolon,
    //brace_close, or EOF. A semicolon is consumed; a brace_close is left for
    //the enclosing block unless recovery consumed nothing, in which case the
    //enclosing list should stop instead of looping.
    class recovery final : public ParserState
    {
    public:

        recovery(Parser* parser) : ParserState(parser)
        {
            Enter = [this]()
            {
                Prepare();
                pipeline::BufferContext<cssTokenValue>* context = static_cast<pipeline::BufferContext<cssTokenValue>*>(GetContext());
                cssTokenValue* data = nullptr;
                size_t nesting = 0;
                size_t consumed = 0;
                bool ended = false;

                while(context->GetItem(data))
                {
                    uint32_t kind = data->m_kind;

                    if(nesting == 0 && (kind == static_cast<uint32_t>(cssToken::semicolon) || kind == static_cast<uint32_t>(cssToken::brace_close)))
                    {
                        if(kind == static_cast<uint32_t>(cssToken::semicolon))
                        {
                            context->ConsumeItem();
                            ++consumed;
                            ended = true;
                            break;
                        }

                        if(consumed == 0)
                        {
                            context->RejectItem();
                            m_result.code = Result::FAILURE;
                            m_result.length = 0;
                            m_result.m_position = context->GetPosition();
                            Workflow()->PopStep();
                            return;
                        }

                        context->RejectItem();
                        ended = true;
                        break;
                    }

                    if(kind == static_cast<uint32_t>(cssToken::bracket_open)
                        || kind == static_cast<uint32_t>(cssToken::paren_open)
                        || kind == static_cast<uint32_t>(cssToken::brace_open))
                    {
                        ++nesting;
                    }
                    else if(kind == static_cast<uint32_t>(cssToken::bracket_close)
                        || kind == static_cast<uint32_t>(cssToken::paren_close)
                        || kind == static_cast<uint32_t>(cssToken::brace_close))
                    {
                        if(nesting > 0)
                        {
                            --nesting;
                        }
                    }

                    context->ConsumeItem();
                    ++consumed;
                }

                if(!ended)
                {
                    if(!context->HasData())
                    {
                        if(GetParser()->IsFinal())
                        {
                            ended = true;
                        }
                        else
                        {
                            m_result.code = Result::MORE_DATA;
                            return;
                        }
                    }
                    else
                    {
                        m_result.code = Result::MORE_DATA;
                        return;
                    }
                }

                m_result.code = Result::SUCCESS;
                m_result.length = consumed;
                m_result.token = m_token;
                m_result.m_position = context->GetPosition();
                Workflow()->PopStep();
            };
        }

        virtual ~recovery() = default;

        virtual void Emit() override
        {
        }
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::recovery, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::recovery>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_RECOVERY
