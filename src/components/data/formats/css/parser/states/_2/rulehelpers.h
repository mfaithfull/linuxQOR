// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/rulehelpers.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_RULEHELPERS
#define QOR_PP_H_DATA_CSS_PARSER_STATES_RULEHELPERS

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "../../../model/comment.h"
#include "../../../model/qualifiedrule.h"
#include "../../nodes/atrule.h"
#include "../../nodes/comment.h"
#include "../../nodes/declaration.h"
#include "../../nodes/qualifiedrule.h"
#include "../../tokens.h"
#include "../../helpers.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Shared rule-body assembly for the atrule/qualifiedrule states (B1). Both
    //states pop the node stack back to their own Prepare node, split the
    //children into declarations and nested rule nodes, then attach them to the
    //model object in reverse pop order.

    //Pops nodes until the state's own node is reached and returns it (null
    //when the stack ran out). Fills declarations/ruleNodes in pop order.
    inline ref_of<Node>::type CollectRuleChildren(Parser* parser, const ref_of<Node>::type& self,
        std::vector<ref_of<DeclarationNode>::type>& declarations,
        std::vector<ref_of<Node>::type>& ruleNodes)
    {
        auto node = parser->PopNode();
        while(node.IsNotNull() && node != self)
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
            node = parser->PopNode();
        }
        return node;
    }

    //Moves the collected declarations into the model object; the pop order is
    //innermost-first, so the reverse walk restores document order.
    inline void AttachDeclarations(std::vector<model::css::Declaration>& declarations,
        const std::vector<ref_of<DeclarationNode>::type>& nodes)
    {
        for(auto it = nodes.rbegin(); it != nodes.rend(); ++it)
        {
            declarations.push_back(std::move(*(*it)->GetObject()));
        }
    }

    //Moves the nested qualified rules, at-rules and comments into the model
    //object's rule vector, taking typed at-rules without slicing.
    inline void AttachNestedRules(std::vector<std::unique_ptr<model::css::Rule>>& rules,
        const std::vector<ref_of<Node>::type>& ruleNodes)
    {
        for(auto it = ruleNodes.rbegin(); it != ruleNodes.rend(); ++it)
        {
            uint64_t token = (*it)->GetToken();
            if(token == static_cast<uint64_t>(cssToken::qualified_rule))
            {
                auto ruleNode = (*it).AsRef<QualifiedRuleNode>();
                rules.push_back(std::make_unique<model::css::QualifiedRule>(std::move(*ruleNode->GetObject())));
            }
            else if(token == static_cast<uint64_t>(cssToken::at_rule))
            {
                auto ruleNode = (*it).AsRef<AtRuleNode>();
                rules.push_back(ruleNode->TakeRule());
            }
            else if(token == static_cast<uint64_t>(cssToken::comment))
            {
                auto ruleNode = (*it).AsRef<CommentNode>();
                rules.push_back(std::make_unique<model::css::Comment>(std::move(*ruleNode->GetObject())));
            }
        }
    }

    //Shared Fail body: pops the state's own node when it is still on top of
    //the stack and clears the reference. Uses StandardFail's "...Didn't find
    //a {0}." log line.
    inline void RuleFail(ParserState& state, ref_of<Node>::type& node)
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(state.GetToken());
        log::debug("...Didn't find a {0}.", tokenName);
        #endif
        Parser* parser = state.GetParser();
        if(parser->HasNodes() && parser->TopNode() == node)
        {
            parser->PopNode();
        }
        node = ref_of<Node>::type();
    }

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_RULEHELPERS