// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/qualifiedrule.md

#include <memory>
#include <utility>
#include <vector>

#include "src/configuration/configuration.h"
#include "qualifiedrule.h"
#include "../../helpers.h"
#include "../../nodes/atrule.h"
#include "../../nodes/comment.h"
#include "../../nodes/declaration.h"
#include "../../nodes/qualifiedrule.h"
#include "../recovery.h"
#include "../_3/declaration.h"
#include "atrule.h"
#include "src/components/data/parser/states/anyoneof.h"
#include "src/components/data/parser/states/deferred.h"
#include "src/components/data/parser/states/optional.h"
#include "src/components/data/parser/states/zeroormore.h"

namespace qor { namespace data { namespace parser { namespace css {

    preludeRun::preludeRun(Parser* parser) : ParserState(parser)
    {
        Enter = [this]()
        {
            Prepare();
            m_tokens.clear();
            m_selectorText.clear();
            m_nesting = 0;
            CssTokenContext* context = static_cast<CssTokenContext*>(GetContext());

            //Look ahead over the peeked run so a declaration (a top-level semicolon
            //before any brace_open) fails the rule without consuming the selector
            //tokens, letting an enclosing mixed list fall through to the declaration.
            cssTokenValue* run = nullptr;
            size_t count = context->UnreadCount();
            if(!context->GetItems(run, count) || count == 0)
            {
                if(GetParser()->IsFinal())
                {
                    m_result.code = Result::FAILURE;
                    m_result.length = 0;
                    m_result.m_position = context->GetPosition();
                    Workflow()->PopStep();
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                }
                return;
            }

            size_t nesting = 0;
            size_t decision = count;
            bool ended = false;
            bool failed = false;
            for(size_t index = 0; index < count; ++index)
            {
                uint32_t kind = run[index].m_kind;
                if(nesting == 0)
                {
                    if(kind == static_cast<uint32_t>(cssToken::brace_open))
                    {
                        decision = index;
                        ended = true;
                        break;
                    }
                    if(kind == static_cast<uint32_t>(cssToken::semicolon) || kind == static_cast<uint32_t>(cssToken::brace_close))
                    {
                        decision = index;
                        failed = true;
                        break;
                    }
                }
                if(kind == static_cast<uint32_t>(cssToken::bracket_open) || kind == static_cast<uint32_t>(cssToken::paren_open))
                {
                    ++nesting;
                }
                else if(kind == static_cast<uint32_t>(cssToken::bracket_close) || kind == static_cast<uint32_t>(cssToken::paren_close))
                {
                    if(nesting > 0)
                    {
                        --nesting;
                    }
                }
            }

            if(!ended && !failed)
            {
                context->ConsumeItems(0);
                if(GetParser()->IsFinal())
                {
                    m_result.code = Result::FAILURE;
                    m_result.length = 0;
                    m_result.m_position = context->GetPosition();
                    Workflow()->PopStep();
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                }
                return;
            }

            if(failed)
            {
                context->ConsumeItems(0);
                m_result.code = Result::FAILURE;
                m_result.length = 0;
                m_result.m_position = context->GetPosition();
                Workflow()->PopStep();
                return;
            }

            for(size_t index = 0; index < decision; ++index)
            {
                m_tokens.push_back(run[index]);
            }
            context->ConsumeItems(decision);

            FinalizePrelude(context);
            m_result.code = Result::SUCCESS;
            m_result.length = m_tokens.size();
            m_result.token = m_token;
            m_result.m_position = context->GetPosition();
            Workflow()->PopStep();
        };
    }

    void preludeRun::Reset()
    {
        ParserState::Reset();
        m_tokens.clear();
        m_selectorText.clear();
        m_nesting = 0;
    }

    void preludeRun::Emit()
    {
    }

    const std::u32string& preludeRun::SelectorText() const
    {
        return m_selectorText;
    }

    bool preludeRun::IsWhitespaceCodePoint(char32_t codePoint)
    {
        return codePoint == U' ' || codePoint == U'\t' || codePoint == U'\n' || codePoint == U'\r' || codePoint == U'\f';
    }

    void preludeRun::TrimText(std::u32string& text)
    {
        size_t start = 0;
        while(start < text.size() && IsWhitespaceCodePoint(text[start]))
        {
            ++start;
        }

        size_t end = text.size();
        while(end > start && IsWhitespaceCodePoint(text[end - 1]))
        {
            --end;
        }

        if(start != 0 || end != text.size())
        {
            text = text.substr(start, end - start);
        }
    }

    void preludeRun::FinalizePrelude(CssTokenContext* context)
    {
        std::u32string text;
        for(size_t index = 0; index < m_tokens.size(); ++index)
        {
            text += context->Text(m_tokens[index]);
        }

        TrimText(text);
        m_selectorText = std::move(text);
    }

    qualifiedrule::qualifiedrule(Parser* parser)
        : qualifiedrule(parser,
            new_ref<preludeRun>(parser),
            new_ref<TokenIs>(parser, cssToken::brace_open),
            new_ref<ZeroOrMore>(parser,
                new_ref<Sequence>(parser,
                    new_ref<blockEndGuard>(parser),
                    new_ref<AnyOneOf>(parser,
                        new_ref<Sequence>(parser,
                            new_ref<declaration>(parser),
                            new_ref<Optional>(parser,
                                new_ref<TokenIs>(parser, cssToken::semicolon)
                            )
                        ),
                        new_ref<AnyOneOf>(parser,
                            new_ref<CommentRule>(parser, true),
                            new_ref<AnyOneOf>(parser,
                                new_ref<AnyOneOf>(parser,
                                    new_ref<deferred<atrule>>(parser, static_cast<uint64_t>(cssToken::at_rule)),
                                    new_ref<deferred<qualifiedrule>>(parser, static_cast<uint64_t>(cssToken::qualified_rule))
                                ),
                                new_ref<recovery>(parser)
                            )
                        )
                    )
                )
            ),
            new_ref<trailingCommentRun>(parser),
            new_ref<TokenIs>(parser, cssToken::brace_close))
    {
    }

    qualifiedrule::qualifiedrule(Parser* parser, ref_of<preludeRun>::type prelude, ref_of<TokenIs>::type braceOpen,
        ref_of<ParserState>::type rulesLoop, ref_of<trailingCommentRun>::type trailingComment,
        ref_of<TokenIs>::type braceClose)
        : Sequence(parser,
            new_ref<Sequence>(parser, prelude, braceOpen),
            new_ref<Sequence>(parser,
                new_ref<Sequence>(parser, rulesLoop, trailingComment),
                braceClose),
            static_cast<uint64_t>(cssToken::qualified_rule)),
          m_parser(parser),
          m_prelude(prelude),
          m_braceOpen(braceOpen),
          m_rulesLoop(rulesLoop),
          m_trailingComment(trailingComment),
          m_braceClose(braceClose)
    {
    }

    qualifiedrule::~qualifiedrule() noexcept = default;

    void qualifiedrule::Reset()
    {
        Sequence::Reset();
        m_prelude->Reset();
        m_braceOpen->Reset();
        m_rulesLoop->Reset();
        m_trailingComment->Reset();
        m_braceClose->Reset();
    }

    void qualifiedrule::Prepare()
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(GetToken());
        log::debug("Looking for a {0}...", tokenName);
        #endif
        m_node = new_ref<QualifiedRuleNode>().AsRef<Node>();
        m_parser->PushNode(m_node);
    }

    void qualifiedrule::Emit()
    {
        if(!m_parser->HasNodes())
        {
            return;
        }

        auto node = m_parser->PopNode();
        std::vector<ref_of<DeclarationNode>::type> declarations;
        std::vector<ref_of<Node>::type> ruleNodes;

        while(node.IsNotNull() && node != m_node)
        {
            uint64_t token = node->GetToken();
            if(token == static_cast<uint64_t>(cssToken::declaration))
            {
                declarations.push_back(node.AsRef<DeclarationNode>());
            }
            else if(token == static_cast<uint64_t>(cssToken::qualified_rule)
                || token == static_cast<uint64_t>(cssToken::at_rule)
                || token == static_cast<uint64_t>(cssToken::comment))
            {
                ruleNodes.push_back(node);
            }
            node = m_parser->PopNode();
        }

        if(node.IsNotNull())
        {
            auto qualifiedNode = node.AsRef<QualifiedRuleNode>();
            auto qualifiedRule = qualifiedNode->GetObject();
            CssTokenContext* context = static_cast<CssTokenContext*>(m_parser->GetContext());

            qualifiedRule->m_selector = m_prelude->SelectorText();
            qualifiedRule->m_trailingComment = m_trailingComment->CommentText();

            for(auto it = declarations.rbegin(); it != declarations.rend(); ++it)
            {
                qualifiedRule->m_declarations.push_back(std::move(*(*it)->GetObject()));
            }

            for(auto it = ruleNodes.rbegin(); it != ruleNodes.rend(); ++it)
            {
                uint64_t token = (*it)->GetToken();
                if(token == static_cast<uint64_t>(cssToken::qualified_rule))
                {
                    auto ruleNode = (*it).AsRef<QualifiedRuleNode>();
                    qualifiedRule->m_rules.push_back(std::make_unique<model::css::QualifiedRule>(std::move(*ruleNode->GetObject())));
                }
                else if(token == static_cast<uint64_t>(cssToken::at_rule))
                {
                    auto ruleNode = (*it).AsRef<AtRuleNode>();
                    qualifiedRule->m_rules.push_back(ruleNode->TakeRule());
                }
                else if(token == static_cast<uint64_t>(cssToken::comment))
                {
                    auto ruleNode = (*it).AsRef<CommentNode>();
                    qualifiedRule->m_rules.push_back(std::make_unique<model::css::Comment>(std::move(*ruleNode->GetObject())));
                }
            }

            m_parser->PushNode(node);
        }
    }

    void qualifiedrule::Fail()
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(GetToken());
        log::debug("...Didn't find a {0}.", tokenName);
        #endif
        if(m_parser->HasNodes() && m_parser->TopNode() == m_node)
        {
            m_parser->PopNode();
        }
        m_node = ref_of<Node>::type();
    }

}}}}//qor::data::parser::css
