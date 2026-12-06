// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/nodes/comment.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_NODES_COMMENT
#define QOR_PP_H_DATA_CSS_PARSER_NODES_COMMENT

#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../../model/comment.h"

namespace qor { namespace data{ namespace parser{ namespace css {

    class CommentNode final : public NodeAdapter< model::css::Comment >
    {
    public:

        CommentNode() : NodeAdapter< model::css::Comment >(static_cast<uint64_t>(cssToken::comment)){ }
        virtual ~CommentNode() noexcept = default;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_NODES_COMMENT
