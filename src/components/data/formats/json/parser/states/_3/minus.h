// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/json/parser/states/_3/minus.md

#ifndef QOR_PP_H_DATA_JSON_PARSER_MINUS
#define QOR_PP_H_DATA_JSON_PARSER_MINUS

#include "src/qor/memory/reference/newref.h"
#include "../../tokens.h"
#include "../../nodes/minus.h"

namespace qor { namespace data { namespace parser { namespace json {

    class minus final : public Specific<uint32_t>
    {
    public: 
        minus(Parser* parser) : Specific<uint32_t>(parser, 0x2D, static_cast<uint64_t>(jsonToken::minus)){ }
        virtual ~minus() noexcept = default;

        //number::Emit and exp::Emit read the sign off a pushed node, so the
        //match has to leave one on the node stack.
        virtual void Emit() override
        {
            GetParser()->PushNode(new_ref<MinusNode>());
        }
    };

}}}}//qor::data::parser::json

#endif//QOR_PP_H_DATA_JSON_PARSER_MINUS
