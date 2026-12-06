// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/atrule.md

#include <memory>
#include <utility>
#include <vector>

#include "src/configuration/configuration.h"
#include "atrule.h"
#include "../../helpers.h"
#include "../../nodes/atrule.h"
#include "../../nodes/comment.h"
#include "../../nodes/declaration.h"
#include "../../nodes/qualifiedrule.h"
#include "../recovery.h"
#include "../_3/declaration.h"
#include "qualifiedrule.h"
#include "src/components/data/parser/states/anyoneof.h"
#include "src/components/data/parser/states/deferred.h"
#include "src/components/data/parser/states/optional.h"
#include "src/components/data/parser/states/zeroormore.h"

namespace qor { namespace data { namespace parser { namespace css {

    atPreludeRun::atPreludeRun(Parser* parser) : ParserState(parser)
    {
        Enter = [this]()
        {
            Prepare();
            m_tokens.clear();
            m_preludeText.clear();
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

    void atPreludeRun::Reset()
    {
        ParserState::Reset();
        m_tokens.clear();
        m_preludeText.clear();
        m_nesting = 0;
    }

    void atPreludeRun::Emit()
    {
    }

    const std::u32string& atPreludeRun::PreludeText() const
    {
        return m_preludeText;
    }

    bool atPreludeRun::IsWhitespaceCodePoint(char32_t codePoint)
    {
        return codePoint == U' ' || codePoint == U'\t' || codePoint == U'\n' || codePoint == U'\r' || codePoint == U'\f';
    }

    void atPreludeRun::TrimText(std::u32string& text)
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

    void atPreludeRun::FinalizePrelude(CssTokenContext* context)
    {
        std::u32string text;
        for(size_t index = 0; index < m_tokens.size(); ++index)
        {
            text += context->Text(m_tokens[index]);
        }

        TrimText(text);
        m_preludeText = std::move(text);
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
            auto atRuleNode = node.AsRef<AtRuleNode>();
            CssTokenContext* context = static_cast<CssTokenContext*>(m_parser->GetContext());

            std::u32string name = context->Text(m_atKeyword->LastToken());
            std::u32string prelude = m_prelude->PreludeText();
            atRuleNode->Specialize(name, prelude);
            auto atRule = atRuleNode->GetObject();

            atRule->m_name = std::move(name);
            atRule->m_prelude = std::move(prelude);
            atRule->m_trailingComment = m_trailingComment->CommentText();

            for(auto it = declarations.rbegin(); it != declarations.rend(); ++it)
            {
                atRule->m_declarations.push_back(std::move(*(*it)->GetObject()));
            }

            for(auto it = ruleNodes.rbegin(); it != ruleNodes.rend(); ++it)
            {
                uint64_t token = (*it)->GetToken();
                if(token == static_cast<uint64_t>(cssToken::qualified_rule))
                {
                    auto ruleNode = (*it).AsRef<QualifiedRuleNode>();
                    atRule->m_rules.push_back(std::make_unique<model::css::QualifiedRule>(std::move(*ruleNode->GetObject())));
                }
                else if(token == static_cast<uint64_t>(cssToken::at_rule))
                {
                    auto ruleNode = (*it).AsRef<AtRuleNode>();
                    atRule->m_rules.push_back(ruleNode->TakeRule());
                }
                else if(token == static_cast<uint64_t>(cssToken::comment))
                {
                    auto ruleNode = (*it).AsRef<CommentNode>();
                    atRule->m_rules.push_back(std::make_unique<model::css::Comment>(std::move(*ruleNode->GetObject())));
                }
            }

            m_parser->PushNode(node);
        }
    }

    void atrule::Fail()
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(GetToken());
        log::debug("...Didn't find an {0}.", tokenName);
        #endif
        if(m_parser->HasNodes() && m_parser->TopNode() == m_node)
        {
            m_parser->PopNode();
        }
        m_node = ref_of<Node>::type();
    }

}}}}//qor::data::parser::css
