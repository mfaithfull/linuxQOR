// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/tokenvalue.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_TOKENVALUE
#define QOR_PP_H_DATA_CSS_PARSER_TOKENVALUE

#include <string>

#include "src/framework/data/pipeline/buffercontext.h"

namespace qor { namespace data { namespace parser { namespace css {

    //POD item emitted by the tokenizer filter (D123). m_kind holds a cssToken
    //value; the text span is an offset + length into the filter-owned arena.
    struct cssTokenValue
    {
        uint32_t m_kind;
        uint32_t m_flags;
        uint32_t m_textOffset;
        uint32_t m_textLength;
    };

    //BufferContext over the token stream that also carries the text arena the
    //spans point into, so grammar states can reassemble decoded token text.
    class CssTokenContext : public pipeline::BufferContext<cssTokenValue>
    {
    public:

        CssTokenContext(const pipeline::Buffer* buffer, const std::u32string* arena)
            : pipeline::BufferContext<cssTokenValue>(buffer), m_arena(arena)
        {
        }

        std::u32string Text(const cssTokenValue& token) const
        {
            return m_arena->substr(token.m_textOffset, token.m_textLength);
        }

        const std::u32string& Arena() const
        {
            return *m_arena;
        }

    private:

        const std::u32string* m_arena;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_TOKENVALUE
