// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_1/stylesheet.md

#include "src/configuration/configuration.h"

#include <memory>
#include <utility>
#include <vector>

#include "stylesheet.h"
#include "../../helpers.h"
#include "../../nodes/atrule.h"
#include "../../nodes/comment.h"
#include "../../nodes/qualifiedrule.h"
#include "../../nodes/stylesheet.h"
#include "../recovery.h"
#include "../tokenmatch.h"
#include "../_2/atrule.h"
#include "../_2/qualifiedrule.h"
#include "src/components/data/parser/states/anyoneof.h"
#include "src/components/data/parser/states/deferred.h"

namespace qor { namespace data { namespace parser { namespace css {

    stylesheet::stylesheet(Parser* parser)
        : stylesheet(parser,
            new_ref<AnyOneOf>(parser,
                new_ref<CommentRule>(parser),
                new_ref<AnyOneOf>(parser,
                    new_ref<AnyOneOf>(parser,
                        new_ref<deferred<atrule>>(parser, static_cast<uint64_t>(cssToken::at_rule)),
                        new_ref<deferred<qualifiedrule>>(parser, static_cast<uint64_t>(cssToken::qualified_rule))
                    ),
                    new_ref<AnyOneOf>(parser,
                        new_ref<AnyOneOf>(parser,
                            new_ref<TokenIs>(parser, cssToken::whitespace),
                            new_ref<TokenIs>(parser, cssToken::CDO)
                        ),
                        new_ref<AnyOneOf>(parser,
                            new_ref<TokenIs>(parser, cssToken::CDC),
                            new_ref<AnyOneOf>(parser,
                                //D146: a stray top-level '}' is a parse error to skip,
                                //not a stylesheet failure.
                                new_ref<TokenIs>(parser, cssToken::brace_close),
                                new_ref<recovery>(parser)
                            )
                        )
                    )
                )
            ))
    {
    }

    stylesheet::stylesheet(Parser* parser, ref_of<ParserState>::type head)
        : ZeroOrMore(parser, head, static_cast<uint64_t>(cssToken::stylesheet)),
          m_parser(parser),
          m_head(head)
    {
    }

    stylesheet::~stylesheet() noexcept = default;

    void stylesheet::Reset()
    {
        ZeroOrMore::Reset();
        m_head->Reset();
    }

    void stylesheet::Prepare()
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(GetToken());
        log::debug("Looking for a {0}...", tokenName);
        #endif
        m_node = new_ref<StylesheetNode>().AsRef<Node>();
        m_parser->PushNode(m_node);
    }

    void stylesheet::Emit()
    {
        if(!m_parser->HasNodes())
        {
            return;
        }

        auto node = m_parser->PopNode();
        std::vector<ref_of<Node>::type> ruleNodes;

        while(node.IsNotNull() && node != m_node)
        {
            uint64_t token = node->GetToken();
            if(token == static_cast<uint64_t>(cssToken::qualified_rule)
                || token == static_cast<uint64_t>(cssToken::at_rule)
                || token == static_cast<uint64_t>(cssToken::comment))
            {
                ruleNodes.push_back(node);
            }
            node = m_parser->PopNode();
        }

        if(node.IsNotNull())
        {
            auto stylesheetNode = node.AsRef<StylesheetNode>();
            auto sheet = stylesheetNode->GetObject();

            for(auto it = ruleNodes.rbegin(); it != ruleNodes.rend(); ++it)
            {
                uint64_t token = (*it)->GetToken();
                if(token == static_cast<uint64_t>(cssToken::qualified_rule))
                {
                    auto ruleNode = (*it).AsRef<QualifiedRuleNode>();
                    sheet->m_rules.push_back(std::make_unique<model::css::QualifiedRule>(std::move(*ruleNode->GetObject())));
                }
                else if(token == static_cast<uint64_t>(cssToken::at_rule))
                {
                    auto ruleNode = (*it).AsRef<AtRuleNode>();
                    sheet->m_rules.push_back(ruleNode->TakeRule());
                }
                else if(token == static_cast<uint64_t>(cssToken::comment))
                {
                    auto ruleNode = (*it).AsRef<CommentNode>();
                    sheet->m_rules.push_back(std::make_unique<model::css::Comment>(std::move(*ruleNode->GetObject())));
                }
            }

            m_parser->PushNode(node);
        }
    }

    void stylesheet::Fail()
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
