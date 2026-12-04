// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/nodes/qualifiedrule.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_NODES_QUALIFIEDRULE
#define QOR_PP_H_DATA_CSS_PARSER_NODES_QUALIFIEDRULE

#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../../model/qualifiedrule.h"

namespace qor { namespace data{ namespace parser{ namespace css {

    class QualifiedRuleNode final : public NodeAdapter< model::css::QualifiedRule >
    {
    public:

        QualifiedRuleNode() : NodeAdapter< model::css::QualifiedRule >(static_cast<uint64_t>(cssToken::qualified_rule)){ }
        virtual ~QualifiedRuleNode() noexcept = default;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_NODES_QUALIFIEDRULE
