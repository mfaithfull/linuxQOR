// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/json/parser/states/_4/plus.md

#ifndef QOR_PP_H_DATA_JSON_PARSER_PLUS
#define QOR_PP_H_DATA_JSON_PARSER_PLUS

#include "src/qor/memory/reference/newref.h"
#include "../../tokens.h"
#include "../../nodes/plus.h"

namespace qor { namespace data { namespace parser { namespace json {

    class plus final : public Specific<uint32_t>
    {
        public: plus(Parser* parser) : Specific<uint32_t>(parser, 0x2B, static_cast<uint64_t>(jsonToken::plus)){ }
        virtual ~plus() noexcept = default;

        //exp::Emit reads the sign off a pushed node, so the match has to
        //leave one on the node stack.
        virtual void Emit() override
        {
            GetParser()->PushNode(new_ref<PlusNode>());
        }
    };

}}}}//qor::data::parser::json

#endif//QOR_PP_H_DATA_JSON_PARSER_PLUS
