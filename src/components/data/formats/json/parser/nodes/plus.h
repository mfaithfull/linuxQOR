// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/json/parser/nodes/plus.md

#ifndef QOR_PP_H_DATA_JSON_PARSER_NODES_PLUS
#define QOR_PP_H_DATA_JSON_PARSER_NODES_PLUS

#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../../model/plus.h"

namespace qor { namespace data{ namespace parser{ namespace json {

    class PlusNode final : public NodeAdapter< model::json::Plus >
    {
    public:
        PlusNode() : NodeAdapter< model::json::Plus >(static_cast<uint64_t>(jsonToken::plus)){}
        virtual ~PlusNode() noexcept = default;
    };

}}}}//qor::data::parser::json

#endif//QOR_PP_H_DATA_JSON_PARSER_NODES_PLUS
