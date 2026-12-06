// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/qualifiedrule.md

#include "src/configuration/configuration.h"

#include <memory>
#include <utility>
#include <vector>

#include "qualifiedrule.h"
#include "../../helpers.h"
#include "../../nodes/declaration.h"
#include "../../nodes/qualifiedrule.h"
#include "../recovery.h"
#include "../_3/declaration.h"
#include "atrule.h"
#include "rulehelpers.h"
#include "src/components/data/parser/states/anyoneof.h"
#include "src/components/data/parser/states/deferred.h"
#include "src/components/data/parser/states/optional.h"
#include "src/components/data/parser/states/zeroormore.h"

namespace qor { namespace data { namespace parser { namespace css {

    preludeRun::preludeRun(Parser* parser) : preludeRunBase(parser)
    {
        Enter = [this]()
        {
            Prepare();
            m_tokens.clear();
            m_text.clear();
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

        std::vector<ref_of<DeclarationNode>::type> declarations;
        std::vector<ref_of<Node>::type> ruleNodes;
        auto node = CollectRuleChildren(m_parser, m_node, declarations, ruleNodes);

        if(node.IsNotNull())
        {
            auto qualifiedNode = node.AsRef<QualifiedRuleNode>();
            auto qualifiedRule = qualifiedNode->GetObject();

            qualifiedRule->m_selector = m_prelude->SelectorText();
            qualifiedRule->m_trailingComment = m_trailingComment->CommentText();

            AttachDeclarations(qualifiedRule->m_declarations, declarations);
            AttachNestedRules(qualifiedRule->m_rules, ruleNodes);

            m_parser->PushNode(node);
        }
    }

    void qualifiedrule::Fail()
    {
        RuleFail(*this, m_node);
    }

}}}}//qor::data::parser::css
