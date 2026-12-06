// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/tokenmatch.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_TOKENMATCH
#define QOR_PP_H_DATA_CSS_PARSER_STATES_TOKENMATCH

#include <initializer_list>
#include <string>
#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "../nodes/comment.h"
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
              m_skipWhitespace(skipWhitespace && kind != cssToken::whitespace),
              m_skipComments(kind != cssToken::comment)
        {
            Enter = [this]()
            {
                Prepare();
                pipeline::BufferContext<cssTokenValue>* context = static_cast<pipeline::BufferContext<cssTokenValue>*>(GetContext());
                cssTokenValue* data = nullptr;
                size_t skipped = 0;

                while(context->GetItem(data))
                {
                    bool skip = (m_skipWhitespace && data->m_kind == static_cast<uint32_t>(cssToken::whitespace))
                        || (m_skipComments && data->m_kind == static_cast<uint32_t>(cssToken::comment));
                    if(!skip)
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
        bool m_skipComments;
        cssTokenValue m_lastToken{};
    };

    //Matches any cssToken kind from a small ctor-set.
    class TokenOneOf final : public ParserState
    {
    public:

        TokenOneOf(Parser* parser, std::initializer_list<cssToken> kinds, uint64_t token = static_cast<uint64_t>(eToken::Lexical), bool skipWhitespace = true)
            : ParserState(parser, token),
              m_skipWhitespace(skipWhitespace),
              m_skipComments(true)
        {
            for(cssToken kind : kinds)
            {
                uint32_t kindValue = static_cast<uint32_t>(kind);
                m_kinds.push_back(kindValue);
                if(kindValue == static_cast<uint32_t>(cssToken::whitespace))
                {
                    m_skipWhitespace = false;
                }
                if(kindValue == static_cast<uint32_t>(cssToken::comment))
                {
                    m_skipComments = false;
                }
            }

            Enter = [this]()
            {
                Prepare();
                pipeline::BufferContext<cssTokenValue>* context = static_cast<pipeline::BufferContext<cssTokenValue>*>(GetContext());
                cssTokenValue* data = nullptr;
                size_t skipped = 0;

                while(context->GetItem(data))
                {
                    bool skip = (m_skipWhitespace && data->m_kind == static_cast<uint32_t>(cssToken::whitespace))
                        || (m_skipComments && data->m_kind == static_cast<uint32_t>(cssToken::comment));
                    if(!skip)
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
        bool m_skipComments;
        cssTokenValue m_lastToken{};
    };

    //Fails without consuming when the next non-whitespace token is a comment
    //that is followed only by whitespace/comments and a brace_close. Used to
    //stop a block's rule loop before the trailing comment run.
    class blockEndGuard final : public ParserState
    {
    public:

        blockEndGuard(Parser* parser) : ParserState(parser)
        {
            Enter = [this]()
            {
                Prepare();
                CssTokenContext* context = static_cast<CssTokenContext*>(GetContext());
                cssTokenValue* run = nullptr;
                size_t count = context->UnreadCount();

                if(!context->GetItems(run, count) || count == 0)
                {
                    if(!context->HasData() && !GetParser()->IsFinal())
                    {
                        m_result.code = Result::MORE_DATA;
                        return;
                    }

                    m_result.code = Result::SUCCESS;
                    m_result.length = 0;
                    m_result.token = m_token;
                    m_result.m_position = context->GetPosition();
                    Workflow()->PopStep();
                    return;
                }

                size_t index = 0;
                while(index < count && run[index].m_kind == static_cast<uint32_t>(cssToken::whitespace))
                {
                    ++index;
                }

                if(index < count && run[index].m_kind == static_cast<uint32_t>(cssToken::comment))
                {
                    size_t after = index + 1;
                    while(after < count
                        && (run[after].m_kind == static_cast<uint32_t>(cssToken::whitespace)
                            || run[after].m_kind == static_cast<uint32_t>(cssToken::comment)))
                    {
                        ++after;
                    }

                    if(after < count && run[after].m_kind == static_cast<uint32_t>(cssToken::brace_close))
                    {
                        context->ConsumeItems(0);
                        m_result.code = Result::FAILURE;
                        m_result.length = 0;
                        m_result.m_position = context->GetPosition();
                        Workflow()->PopStep();
                        return;
                    }
                }

                context->ConsumeItems(0);
                m_result.code = Result::SUCCESS;
                m_result.length = 0;
                m_result.token = m_token;
                m_result.m_position = context->GetPosition();
                Workflow()->PopStep();
            };
        }

        virtual ~blockEndGuard() = default;

        virtual void Emit() override
        {
        }
    };

    //Matches one comment token in a rule-list position and pushes a CommentNode.
    class CommentRule final : public ParserState
    {
    public:

        CommentRule(Parser* parser, bool stopAtBraceClose = false)
            : ParserState(parser, static_cast<uint64_t>(cssToken::comment)),
              m_stopAtBraceClose(stopAtBraceClose)
        {
            Enter = [this]()
            {
                Prepare();
                m_node = ref_of<Node>::type();
                CssTokenContext* context = static_cast<CssTokenContext*>(GetContext());
                cssTokenValue* data = nullptr;
                size_t skipped = 0;

                while(context->GetItem(data))
                {
                    if(data->m_kind == static_cast<uint32_t>(cssToken::whitespace))
                    {
                        context->ConsumeItem();
                        ++skipped;
                        data = nullptr;
                    }
                    else
                    {
                        context->RejectItem();
                        break;
                    }
                }

                if(context->GetItem(data))
                {
                    if(data->m_kind == static_cast<uint32_t>(cssToken::comment))
                    {
                        if(m_stopAtBraceClose)
                        {
                            context->RejectItem();
                            cssTokenValue* run = nullptr;
                            size_t count = context->UnreadCount();

                            if(!context->GetItems(run, count) || count == 0 || run[0].m_kind != static_cast<uint32_t>(cssToken::comment))
                            {
                                m_result.code = Result::MORE_DATA;
                                if(GetParser()->IsFinal())
                                {
                                    m_result.code = Result::FAILURE;
                                    m_result.length = 0;
                                    m_result.m_position = context->GetPosition();
                                    Workflow()->PopStep();
                                }
                                return;
                            }

                            size_t after = 1;
                            while(after < count
                                && (run[after].m_kind == static_cast<uint32_t>(cssToken::whitespace)
                                    || run[after].m_kind == static_cast<uint32_t>(cssToken::comment)))
                            {
                                ++after;
                            }

                            if(after < count && run[after].m_kind == static_cast<uint32_t>(cssToken::brace_close))
                            {
                                context->ConsumeItems(0);
                                m_result.code = Result::FAILURE;
                                m_result.length = 0;
                                m_result.m_position = context->GetPosition();
                                Workflow()->PopStep();
                                return;
                            }

                            if(after == count && !GetParser()->IsFinal())
                            {
                                context->ConsumeItems(0);
                                m_result.code = Result::MORE_DATA;
                                Workflow()->PopStep();
                                return;
                            }

                            context->ConsumeItems(1);

                            auto commentNode = new_ref<CommentNode>();
                            m_node = commentNode.AsRef<Node>();
                            m_parser->PushNode(m_node);
                            commentNode->GetObject()->m_text = context->Text(run[0]);

                            m_result.first = run[0].m_kind;
                            m_result.m_position = context->GetPosition();
                            m_result.token = m_token;
                            m_result.length = 1 + skipped;
                            m_result.code = Result::SUCCESS;
                            Workflow()->PopStep();
                            return;
                        }

                        auto commentNode = new_ref<CommentNode>();
                        m_node = commentNode.AsRef<Node>();
                        m_parser->PushNode(m_node);
                        commentNode->GetObject()->m_text = context->Text(*data);

                        context->ConsumeItem();
                        m_result.first = data->m_kind;
                        m_result.m_position = context->GetPosition();
                        m_result.token = m_token;
                        m_result.length = 1 + skipped;
                        m_result.code = Result::SUCCESS;
                        Workflow()->PopStep();
                    }
                    else
                    {
                        context->RejectItem();
                        m_result.code = Result::FAILURE;
                        m_result.length = 0;
                        m_result.m_position = context->GetPosition();
                        Workflow()->PopStep();
                    }
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                    if(GetParser()->IsFinal())
                    {
                        m_result.code = Result::FAILURE;
                        m_result.length = 0;
                        Workflow()->PopStep();
                    }
                }
            };
        }

        virtual ~CommentRule() = default;

        virtual void Reset() override
        {
            ParserState::Reset();
            m_node = ref_of<Node>::type();
        }

        virtual void Emit() override
        {
        }

    private:

        ref_of<Node>::type m_node;
        bool m_stopAtBraceClose;
    };

    //Collects the comment text immediately before a block's closing brace.
    class trailingCommentRun final : public ParserState
    {
    public:

        trailingCommentRun(Parser* parser) : ParserState(parser)
        {
            Enter = [this]()
            {
                Prepare();
                m_text.clear();
                CssTokenContext* context = static_cast<CssTokenContext*>(GetContext());
                cssTokenValue* data = nullptr;
                size_t consumed = 0;

                while(context->GetItem(data))
                {
                    uint32_t kind = data->m_kind;

                    if(kind == static_cast<uint32_t>(cssToken::comment))
                    {
                        m_text += context->Text(*data);
                        context->ConsumeItem();
                        ++consumed;
                    }
                    else if(kind == static_cast<uint32_t>(cssToken::whitespace))
                    {
                        context->ConsumeItem();
                        ++consumed;
                    }
                    else
                    {
                        context->RejectItem();
                        break;
                    }
                }

                if(!context->HasData() && !GetParser()->IsFinal())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }

                m_result.code = Result::SUCCESS;
                m_result.length = consumed;
                m_result.token = m_token;
                m_result.m_position = context->GetPosition();
                Workflow()->PopStep();
            };
        }

        virtual ~trailingCommentRun() = default;

        virtual void Reset() override
        {
            ParserState::Reset();
            m_text.clear();
        }

        virtual void Emit() override
        {
        }

        const std::u32string& CommentText() const
        {
            return m_text;
        }

    private:

        std::u32string m_text;
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::TokenIs, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::TokenIs>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::TokenOneOf, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::TokenOneOf>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::blockEndGuard, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::blockEndGuard>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::CommentRule, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::CommentRule>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::trailingCommentRun, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::trailingCommentRun>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_TOKENMATCH
