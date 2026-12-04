// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/nodes/stylesheet.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_NODES_STYLESHEET
#define QOR_PP_H_DATA_CSS_PARSER_NODES_STYLESHEET

#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../../model/stylesheet.h"

namespace qor { namespace data{ namespace parser{ namespace css {

    class StylesheetNode final : public NodeAdapter< model::css::Stylesheet >
    {
    public:

        StylesheetNode() : NodeAdapter< model::css::Stylesheet >(static_cast<uint64_t>(cssToken::stylesheet)){ }
        virtual ~StylesheetNode() noexcept = default;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_NODES_STYLESHEET
