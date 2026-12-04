// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/nodes/declaration.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_NODES_DECLARATION
#define QOR_PP_H_DATA_CSS_PARSER_NODES_DECLARATION

#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../../model/declaration.h"

namespace qor { namespace data{ namespace parser{ namespace css {

    class DeclarationNode final : public NodeAdapter< model::css::Declaration >
    {
    public:

        DeclarationNode() : NodeAdapter< model::css::Declaration >(static_cast<uint64_t>(cssToken::declaration)){ }
        virtual ~DeclarationNode() noexcept = default;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_NODES_DECLARATION
