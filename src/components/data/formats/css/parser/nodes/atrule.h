// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/nodes/atrule.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_NODES_ATRULE
#define QOR_PP_H_DATA_CSS_PARSER_NODES_ATRULE

#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../../model/atrule.h"

namespace qor { namespace data{ namespace parser{ namespace css {

    class AtRuleNode final : public NodeAdapter< model::css::AtRule >
    {
    public:

        AtRuleNode() : NodeAdapter< model::css::AtRule >(static_cast<uint64_t>(cssToken::at_rule)){ }
        virtual ~AtRuleNode() noexcept = default;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_NODES_ATRULE
