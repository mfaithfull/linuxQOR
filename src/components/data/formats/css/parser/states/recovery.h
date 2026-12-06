// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/recovery.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_RECOVERY
#define QOR_PP_H_DATA_CSS_PARSER_STATES_RECOVERY

#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "../tokenvalue.h"
#include "../tokens.h"

namespace qor { namespace data { namespace parser { namespace css {

    //D146 (refining D125): CSS Syntax 5.4.4 consume-a-rule. The malformed
    //rule's prelude is consumed at nesting 0 ([-( tracked and closed); a
    //nesting-0 ';' is consumed and the rule ends; a nesting-0 '{' switches to
    //consuming exactly one balanced block (its matching '}' included) and the
    //rule ends there, so the rules after it in the same block/stylesheet still
    //parse; EOF ends it. A prelude that hits the enclosing block's '}' having
    //consumed nothing keeps the D125 reject-and-FAILURE path so the enclosing
    //list stops instead of looping.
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
                bool inBlock = false;
                std::vector<uint32_t> openers;

                while(context->GetItem(data))
                {
                    uint32_t kind = data->m_kind;

                    if(inBlock)
                    {
                        if(kind == static_cast<uint32_t>(cssToken::brace_open)
                            || kind == static_cast<uint32_t>(cssToken::bracket_open)
                            || kind == static_cast<uint32_t>(cssToken::paren_open))
                        {
                            openers.push_back(kind);
                        }
                        else if((kind == static_cast<uint32_t>(cssToken::brace_close) && openers.back() == static_cast<uint32_t>(cssToken::brace_open))
                            || (kind == static_cast<uint32_t>(cssToken::bracket_close) && openers.back() == static_cast<uint32_t>(cssToken::bracket_open))
                            || (kind == static_cast<uint32_t>(cssToken::paren_close) && openers.back() == static_cast<uint32_t>(cssToken::paren_open)))
                        {
                            openers.pop_back();
                            if(openers.empty())
                            {
                                context->ConsumeItem();
                                ++consumed;
                                ended = true;
                                break;
                            }
                        }

                        context->ConsumeItem();
                        ++consumed;
                        continue;
                    }

                    if(kind == static_cast<uint32_t>(cssToken::comment))
                    {
                        context->RejectItem();
                        cssTokenValue* run = nullptr;
                        size_t count = context->UnreadCount();
                        if(context->GetItems(run, count))
                        {
                            size_t index = 0;
                            while(index < count
                                && (run[index].m_kind == static_cast<uint32_t>(cssToken::whitespace)
                                    || run[index].m_kind == static_cast<uint32_t>(cssToken::comment)))
                            {
                                ++index;
                            }

                            if(index < count && run[index].m_kind == static_cast<uint32_t>(cssToken::brace_close))
                            {
                                context->ConsumeItems(0);
                                if(consumed == 0)
                                {
                                    m_result.code = Result::FAILURE;
                                    m_result.length = 0;
                                    m_result.m_position = context->GetPosition();
                                    Workflow()->PopStep();
                                    return;
                                }

                                ended = true;
                                break;
                            }

                            if(index == count && !GetParser()->IsFinal())
                            {
                                context->ConsumeItems(0);
                                m_result.code = Result::MORE_DATA;
                                return;
                            }

                            context->ConsumeItems(index);
                            consumed += index;
                            continue;
                        }
                    }

                    if(nesting == 0 && kind == static_cast<uint32_t>(cssToken::semicolon))
                    {
                        context->ConsumeItem();
                        ++consumed;
                        ended = true;
                        break;
                    }

                    if(nesting == 0 && kind == static_cast<uint32_t>(cssToken::brace_close))
                    {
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

                    if(nesting == 0 && kind == static_cast<uint32_t>(cssToken::brace_open))
                    {
                        context->ConsumeItem();
                        ++consumed;
                        inBlock = true;
                        openers.push_back(static_cast<uint32_t>(cssToken::brace_open));
                        continue;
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
