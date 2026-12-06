// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/atrule.md

#include "src/configuration/configuration.h"

#include <memory>
#include <utility>
#include <vector>

#include "atrule.h"
#include "../../helpers.h"
#include "../../nodes/atrule.h"
#include "../../nodes/declaration.h"
#include "../recovery.h"
#include "../_3/declaration.h"
#include "qualifiedrule.h"
#include "rulehelpers.h"
#include "src/components/data/parser/states/anyoneof.h"
#include "src/components/data/parser/states/deferred.h"
#include "src/components/data/parser/states/optional.h"
#include "src/components/data/parser/states/zeroormore.h"

namespace qor { namespace data { namespace parser { namespace css {

    atPreludeRun::atPreludeRun(Parser* parser) : preludeRunBase(parser)
    {
        Enter = [this]()
        {
            Prepare();
            m_tokens.clear();
            m_text.clear();
            m_nesting = 0;
            CssTokenContext* context = static_cast<CssTokenContext*>(GetContext());
            cssTokenValue* data = nullptr;
            bool ended = false;
            bool failed = false;

            while(context->GetItem(data))
            {
                uint32_t kind = data->m_kind;

                if(m_nesting == 0)
                {
                    if(kind == static_cast<uint32_t>(cssToken::brace_open) || kind == static_cast<uint32_t>(cssToken::semicolon))
                    {
                        context->RejectItem();
                        ended = true;
                        break;
                    }

                    if(kind == static_cast<uint32_t>(cssToken::brace_close))
                    {
                        context->RejectItem();
                        failed = true;
                        break;
                    }
                }

                if(kind == static_cast<uint32_t>(cssToken::bracket_open) || kind == static_cast<uint32_t>(cssToken::paren_open))
                {
                    ++m_nesting;
                }
                else if(kind == static_cast<uint32_t>(cssToken::bracket_close) || kind == static_cast<uint32_t>(cssToken::paren_close))
                {
                    if(m_nesting > 0)
                    {
                        --m_nesting;
                    }
                }

                m_tokens.push_back(*data);
                context->ConsumeItem();
            }

            if(!ended && !failed)
            {
                if(!context->HasData())
                {
                    if(GetParser()->IsFinal())
                    {
                        failed = true;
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

            if(failed)
            {
                m_result.code = Result::FAILURE;
                m_result.length = 0;
                m_result.m_position = context->GetPosition();
                Workflow()->PopStep();
                return;
            }

            FinalizePrelude(context);
            m_result.code = Result::SUCCESS;
            m_result.length = m_tokens.size();
            m_result.token = m_token;
            m_result.m_position = context->GetPosition();
            Workflow()->PopStep();
        };
    }

    atrule::atrule(Parser* parser)
        : atrule(parser,
            new_ref<TokenIs>(parser, cssToken::at_keyword),
            new_ref<atPreludeRun>(parser),
            new_ref<TokenIs>(parser, cssToken::semicolon),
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

    atrule::atrule(Parser* parser, ref_of<TokenIs>::type atKeyword, ref_of<atPreludeRun>::type prelude,
        ref_of<TokenIs>::type semicolon, ref_of<TokenIs>::type braceOpen,
        ref_of<ParserState>::type rulesLoop,
        ref_of<trailingCommentRun>::type trailingComment,
        ref_of<TokenIs>::type braceClose)
        : Sequence(parser,
            new_ref<Sequence>(parser, atKeyword, prelude),
            new_ref<AnyOneOf>(parser,
                semicolon,
                new_ref<Sequence>(parser,
                    braceOpen,
                    new_ref<Sequence>(parser,
                        new_ref<Sequence>(parser,
                            rulesLoop,
                            trailingComment
                        ),
                        braceClose
                    )
                )
            ),
            static_cast<uint64_t>(cssToken::at_rule)),
          m_parser(parser),
          m_atKeyword(atKeyword),
          m_prelude(prelude),
          m_semicolon(semicolon),
          m_braceOpen(braceOpen),
          m_rulesLoop(rulesLoop),
          m_trailingComment(trailingComment),
          m_braceClose(braceClose)
    {
    }

    atrule::~atrule() noexcept = default;

    void atrule::Reset()
    {
        Sequence::Reset();
        m_atKeyword->Reset();
        m_prelude->Reset();
        m_semicolon->Reset();
        m_braceOpen->Reset();
        m_rulesLoop->Reset();
        m_trailingComment->Reset();
        m_braceClose->Reset();
    }

    void atrule::Prepare()
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(GetToken());
        log::debug("Looking for an {0}...", tokenName);
        #endif
        m_node = new_ref<AtRuleNode>().AsRef<Node>();
        m_parser->PushNode(m_node);
    }

    void atrule::Emit()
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
            auto atRuleNode = node.AsRef<AtRuleNode>();
            CssTokenContext* context = static_cast<CssTokenContext*>(m_parser->GetContext());

            std::u32string name = context->Text(m_atKeyword->LastToken());
            std::u32string prelude = m_prelude->PreludeText();
            atRuleNode->Specialize(name, prelude);
            auto atRule = atRuleNode->GetObject();

            atRule->m_name = std::move(name);
            atRule->m_prelude = std::move(prelude);
            atRule->m_trailingComment = m_trailingComment->CommentText();

            AttachDeclarations(atRule->m_declarations, declarations);
            AttachNestedRules(atRule->m_rules, ruleNodes);

            m_parser->PushNode(node);
        }
    }

    void atrule::Fail()
    {
        RuleFail(*this, m_node);
    }

}}}}//qor::data::parser::css
