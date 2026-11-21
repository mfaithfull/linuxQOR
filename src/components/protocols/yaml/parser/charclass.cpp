// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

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

//c-printable ::= x09 | x0A | x0D | [x20-x7E] | x85 | [xA0-xD7FF]
//              | [xE000-xFFFD] | [x010000-x10FFFF]
bool c_printable(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x09, 0x09 }, { 0x0A, 0x0A }, { 0x0D, 0x0D }, { 0x20, 0x7E },
        { 0x85, 0x85 }, { 0xA0, 0xD7FF }, { 0xE000, 0xFFFD },
        { 0x10000, 0x10FFFF },
    };
    return InRanges(cp, ranges);
}

//nb-json ::= x09 | [x20-x10FFFF]
bool nb_json(uint32_t cp)
{
    static const Range ranges[] = { { 0x09, 0x09 }, { 0x20, 0x10FFFF } };
    return InRanges(cp, ranges);
}

//c-byte-order-mark ::= xFEFF
bool c_byte_order_mark(uint32_t cp)
{
    return cp == 0xFEFF;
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

//c-literal ::= '|'
bool c_literal(uint32_t cp)
{
    return cp == 0x7C;
}

//c-folded ::= '>'
bool c_folded(uint32_t cp)
{
    return cp == 0x3E;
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

//c-directive ::= '%'
bool c_directive(uint32_t cp)
{
    return cp == 0x25;
}

//c-reserved ::= '@' | '`'
bool c_reserved(uint32_t cp)
{
    static const Range ranges[] = { { 0x40, 0x40 }, { 0x60, 0x60 } };
    return InRanges(cp, ranges);
}

//c-indicator ::= c-sequence-entry | c-mapping-key | c-mapping-value
//              | c-collect-entry | c-sequence-start | c-sequence-end
//              | c-mapping-start | c-mapping-end | c-comment | c-anchor
//              | c-alias | c-tag | c-literal | c-folded | c-single-quote
//              | c-double-quote | c-directive | c-reserved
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

//b-as-line-feed ::= b-break
bool b_as_line_feed(uint32_t cp)
{
    return b_break(cp);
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

//ns-ascii-letter ::= [x41-x5A] | [x61-x7A]
bool ns_ascii_letter(uint32_t cp)
{
    return (cp >= 0x41 && cp <= 0x5A) || (cp >= 0x61 && cp <= 0x7A);
}

//ns-word-char ::= ns-dec-digit | ns-ascii-letter | '-'
bool ns_word_char(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x2D, 0x2D }, { 0x30, 0x39 }, { 0x41, 0x5A }, { 0x61, 0x7A },
    };
    return InRanges(cp, ranges);
}

//ns-uri-char ::= ('%' ns-hex-digit{2}) | ns-word-char | '#' | ';' | '/'
//              | '?' | ':' | '@' | '&' | '=' | '+' | '$' | ',' | '_' | '.'
//              | '!' | '~' | '*' | "'" | '(' | ')' | '[' | ']'
//The '%' branch is first-character discrimination only; callers match the
//two following hex digits.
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

//c-escape ::= '\'
bool c_escape(uint32_t cp)
{
    return cp == 0x5C;
}

//ns-esc-null ::= '0'
bool ns_esc_null(uint32_t cp)
{
    return cp == 0x30;
}

//ns-esc-bell ::= 'a'
bool ns_esc_bell(uint32_t cp)
{
    return cp == 0x61;
}

//ns-esc-backspace ::= 'b'
bool ns_esc_backspace(uint32_t cp)
{
    return cp == 0x62;
}

//ns-esc-horizontal-tab ::= 't' | x09
bool ns_esc_horizontal_tab(uint32_t cp)
{
    return cp == 0x74 || cp == 0x09;
}

//ns-esc-line-feed ::= 'n'
bool ns_esc_line_feed(uint32_t cp)
{
    return cp == 0x6E;
}

//ns-esc-vertical-tab ::= 'v'
bool ns_esc_vertical_tab(uint32_t cp)
{
    return cp == 0x76;
}

//ns-esc-form-feed ::= 'f'
bool ns_esc_form_feed(uint32_t cp)
{
    return cp == 0x66;
}

//ns-esc-carriage-return ::= 'r'
bool ns_esc_carriage_return(uint32_t cp)
{
    return cp == 0x72;
}

//ns-esc-escape ::= 'e'
bool ns_esc_escape(uint32_t cp)
{
    return cp == 0x65;
}

//ns-esc-space ::= x20
bool ns_esc_space(uint32_t cp)
{
    return cp == 0x20;
}

//ns-esc-double-quote ::= '"'
bool ns_esc_double_quote(uint32_t cp)
{
    return cp == 0x22;
}

//ns-esc-slash ::= '/'
bool ns_esc_slash(uint32_t cp)
{
    return cp == 0x2F;
}

//ns-esc-backslash ::= '\'
bool ns_esc_backslash(uint32_t cp)
{
    return cp == 0x5C;
}

//ns-esc-next-line ::= 'N'
bool ns_esc_next_line(uint32_t cp)
{
    return cp == 0x4E;
}

//ns-esc-non-breaking-space ::= '_'
bool ns_esc_non_breaking_space(uint32_t cp)
{
    return cp == 0x5F;
}

//ns-esc-line-separator ::= 'L'
bool ns_esc_line_separator(uint32_t cp)
{
    return cp == 0x4C;
}

//ns-esc-paragraph-separator ::= 'P'
bool ns_esc_paragraph_separator(uint32_t cp)
{
    return cp == 0x50;
}

//ns-esc-8-bit ::= 'x' ns-hex-digit{2}
bool ns_esc_8_bit(uint32_t cp)
{
    return cp == 0x78;
}

//ns-esc-16-bit ::= 'u' ns-hex-digit{4}
bool ns_esc_16_bit(uint32_t cp)
{
    return cp == 0x75;
}

//ns-esc-32-bit ::= 'U' ns-hex-digit{8}
bool ns_esc_32_bit(uint32_t cp)
{
    return cp == 0x55;
}

//c-ns-esc-char ::= c-escape ( ns-esc-null | ns-esc-bell | ns-esc-backspace
//  | ns-esc-horizontal-tab | ns-esc-line-feed | ns-esc-vertical-tab
//  | ns-esc-form-feed | ns-esc-carriage-return | ns-esc-escape
//  | ns-esc-space | ns-esc-double-quote | ns-esc-slash | ns-esc-backslash
//  | ns-esc-next-line | ns-esc-non-breaking-space | ns-esc-line-separator
//  | ns-esc-paragraph-separator | ns-esc-8-bit | ns-esc-16-bit
//  | ns-esc-32-bit )
//Predicate over the code point that follows c-escape.
bool c_ns_esc_char(uint32_t cp)
{
    static const Range ranges[] = {
        { 0x09, 0x09 }, { 0x20, 0x20 }, { 0x22, 0x22 }, { 0x2F, 0x2F },
        { 0x30, 0x30 }, { 0x4C, 0x4C }, { 0x4E, 0x4E }, { 0x50, 0x50 },
        { 0x55, 0x55 }, { 0x5C, 0x5C }, { 0x5F, 0x5F }, { 0x61, 0x62 },
        { 0x65, 0x66 }, { 0x6E, 0x6E }, { 0x72, 0x72 }, { 0x74, 0x76 },
        { 0x78, 0x78 },
    };
    return InRanges(cp, ranges);
}

}}}}//qor::protocols::yaml::charclass
