// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/charclass.md

#include "src/configuration/configuration.h"
#include "charclass.h"

namespace qor { namespace protocols { namespace yaml { namespace charclass {

namespace
{
    struct Range
    {
        uint32_t lo;
        uint32_t hi;
    };

    template<size_t N>
    bool InRanges(uint32_t cp, const Range(&ranges)[N])
    {
        for(size_t i = 0; i != N; ++i)
        {
            if(cp >= ranges[i].lo && cp <= ranges[i].hi)
            {
                return true;
            }
        }
        return false;
    }
}//anonymous namespace

//nb-json ::= x09 | [x20-x10FFFF]
bool nb_json(uint32_t cp)
{
    static const Range ranges[] = { { 0x09, 0x09 }, { 0x20, 0x10FFFF } };
    return InRanges(cp, ranges);
}

//c-sequence-entry ::= '-'
bool c_sequence_entry(uint32_t cp)
{
    return cp == 0x2D;
}

//c-mapping-key ::= '?'
bool c_mapping_key(uint32_t cp)
{
    return cp == 0x3F;
}

//c-mapping-value ::= ':'
bool c_mapping_value(uint32_t cp)
{
    return cp == 0x3A;
}

//c-collect-entry ::= ','
bool c_collect_entry(uint32_t cp)
{
    return cp == 0x2C;
}

//c-sequence-start ::= '['
bool c_sequence_start(uint32_t cp)
{
    return cp == 0x5B;
}

//c-sequence-end ::= ']'
bool c_sequence_end(uint32_t cp)
{
    return cp == 0x5D;
}

//c-mapping-start ::= '{'
bool c_mapping_start(uint32_t cp)
{
    return cp == 0x7B;
}

//c-mapping-end ::= '}'
bool c_mapping_end(uint32_t cp)
{
    return cp == 0x7D;
}

//c-comment ::= '#'
bool c_comment(uint32_t cp)
{
    return cp == 0x23;
}

//c-anchor ::= '&'
bool c_anchor(uint32_t cp)
{
    return cp == 0x26;
}

//c-alias ::= '*'
bool c_alias(uint32_t cp)
{
    return cp == 0x2A;
}

//c-tag ::= '!'
bool c_tag(uint32_t cp)
{
    return cp == 0x21;
}

//c-single-quote ::= "'"
bool c_single_quote(uint32_t cp)
{
    return cp == 0x27;
}

//c-double-quote ::= '"'
bool c_double_quote(uint32_t cp)
{
    return cp == 0x22;
}

//c-indicator ::= the union of the section-5 c-* indicator productions
bool c_indicator(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x21, 0x21 }, { 0x22, 0x22 }, { 0x23, 0x23 }, { 0x25, 0x25 },
        { 0x26, 0x26 }, { 0x27, 0x27 }, { 0x2A, 0x2A }, { 0x2C, 0x2C },
        { 0x2D, 0x2D }, { 0x3A, 0x3A }, { 0x3E, 0x3E }, { 0x3F, 0x3F },
        { 0x40, 0x40 }, { 0x5B, 0x5B }, { 0x5D, 0x5D }, { 0x60, 0x60 },
        { 0x7B, 0x7B }, { 0x7C, 0x7C }, { 0x7D, 0x7D },
    };
    return InRanges(cp, ranges);
}

//c-flow-indicator ::= c-collect-entry | c-sequence-start | c-sequence-end
//                   | c-mapping-start | c-mapping-end
bool c_flow_indicator(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x2C, 0x2C }, { 0x5B, 0x5B }, { 0x5D, 0x5D },
        { 0x7B, 0x7B }, { 0x7D, 0x7D },
    };
    return InRanges(cp, ranges);
}

//b-line-feed ::= x0A
bool b_line_feed(uint32_t cp)
{
    return cp == 0x0A;
}

//b-carriage-return ::= x0D
bool b_carriage_return(uint32_t cp)
{
    return cp == 0x0D;
}

//b-char ::= b-line-feed | b-carriage-return
bool b_char(uint32_t cp)
{
    static const Range ranges[] = { { 0x0A, 0x0A }, { 0x0D, 0x0D } };
    return InRanges(cp, ranges);
}

//nb-char ::= c-printable - b-char - c-byte-order-mark
bool nb_char(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x09, 0x09 }, { 0x20, 0x7E }, { 0x85, 0x85 }, { 0xA0, 0xD7FF },
        { 0xE000, 0xFEFE }, { 0xFF00, 0xFFFD }, { 0x10000, 0x10FFFF },
    };
    return InRanges(cp, ranges);
}

//b-break ::= (b-carriage-return b-line-feed) | b-carriage-return | b-line-feed
//Single-code-point discrimination only; callers match CR LF as one break.
bool b_break(uint32_t cp)
{
    static const Range ranges[] = { { 0x0A, 0x0A }, { 0x0D, 0x0D } };
    return InRanges(cp, ranges);
}

//b-non-content ::= b-break
bool b_non_content(uint32_t cp)
{
    return b_break(cp);
}

//s-space ::= x20
bool s_space(uint32_t cp)
{
    return cp == 0x20;
}

//s-tab ::= x09
bool s_tab(uint32_t cp)
{
    return cp == 0x09;
}

//s-white ::= s-space | s-tab
bool s_white(uint32_t cp)
{
    static const Range ranges[] = { { 0x09, 0x09 }, { 0x20, 0x20 } };
    return InRanges(cp, ranges);
}

//ns-char ::= nb-char - s-white
bool ns_char(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x21, 0x7E }, { 0x85, 0x85 }, { 0xA0, 0xD7FF },
        { 0xE000, 0xFEFE }, { 0xFF00, 0xFFFD }, { 0x10000, 0x10FFFF },
    };
    return InRanges(cp, ranges);
}

//ns-dec-digit ::= [x30-x39]
bool ns_dec_digit(uint32_t cp)
{
    return cp >= 0x30 && cp <= 0x39;
}

//ns-hex-digit ::= ns-dec-digit | [x41-x46] | [x61-x66]
bool ns_hex_digit(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x30, 0x39 }, { 0x41, 0x46 }, { 0x61, 0x66 },
    };
    return InRanges(cp, ranges);
}

//ns-word-char ::= ns-dec-digit | ns-ascii-letter | '-'
bool ns_word_char(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x2D, 0x2D }, { 0x30, 0x39 }, { 0x41, 0x5A }, { 0x61, 0x7A },
    };
    return InRanges(cp, ranges);
}

//ns-uri-char ::= ('%' ns-hex-digit{2}) | ns-word-char | the literal extras
//'%' is first-character discrimination only; callers match the hex digits.
bool ns_uri_char(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x21, 0x21 }, { 0x23, 0x23 }, { 0x24, 0x24 }, { 0x25, 0x25 },
        { 0x26, 0x26 }, { 0x27, 0x27 }, { 0x28, 0x29 }, { 0x2A, 0x2A },
        { 0x2B, 0x2B }, { 0x2C, 0x2C }, { 0x2D, 0x2D }, { 0x2E, 0x2E },
        { 0x2F, 0x2F }, { 0x30, 0x39 }, { 0x3A, 0x3B }, { 0x3D, 0x3D },
        { 0x3F, 0x3F },
        { 0x40, 0x40 }, { 0x41, 0x5A }, { 0x5B, 0x5B }, { 0x5D, 0x5D },
        { 0x5F, 0x5F }, { 0x61, 0x7A }, { 0x7E, 0x7E },
    };
    return InRanges(cp, ranges);
}

//ns-tag-char ::= ns-uri-char - c-tag - c-flow-indicator
bool ns_tag_char(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x23, 0x23 }, { 0x24, 0x24 }, { 0x25, 0x25 }, { 0x26, 0x26 },
        { 0x27, 0x27 }, { 0x28, 0x29 }, { 0x2A, 0x2A }, { 0x2B, 0x2B },
        { 0x2D, 0x2D }, { 0x2E, 0x2E }, { 0x2F, 0x2F }, { 0x30, 0x39 },
        { 0x3A, 0x3B }, { 0x3D, 0x3D }, { 0x3F, 0x3F }, { 0x40, 0x40 },
        { 0x41, 0x5A }, { 0x5F, 0x5F }, { 0x61, 0x7A }, { 0x7E, 0x7E },
    };
    return InRanges(cp, ranges);
}

}}}}//qor::protocols::yaml::charclass
