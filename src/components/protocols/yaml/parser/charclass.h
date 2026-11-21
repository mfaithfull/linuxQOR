// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_CHARCLASS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_CHARCLASS

#include <cstdint>

namespace qor { namespace protocols { namespace yaml {

//Named predicates for every section-5 character production in
//test/data/yaml_grammar.md (62 productions). Names are the production
//names with dashes replaced by underscores. Each predicate tests one
//code point against the production's character set, table-driven over
//range sets. For multi-code-point productions (b-break CRLF, ns-uri-char
//'%'-escapes, ns-esc-8/16/32-bit) the predicate accepts the
//discriminating first code point; the calling state consumes the
//remainder of the sequence.
namespace charclass {

bool c_printable(uint32_t cp);
bool nb_json(uint32_t cp);
bool c_byte_order_mark(uint32_t cp);
bool c_sequence_entry(uint32_t cp);
bool c_mapping_key(uint32_t cp);
bool c_mapping_value(uint32_t cp);
bool c_collect_entry(uint32_t cp);
bool c_sequence_start(uint32_t cp);
bool c_sequence_end(uint32_t cp);
bool c_mapping_start(uint32_t cp);
bool c_mapping_end(uint32_t cp);
bool c_comment(uint32_t cp);
bool c_anchor(uint32_t cp);
bool c_alias(uint32_t cp);
bool c_tag(uint32_t cp);
bool c_literal(uint32_t cp);
bool c_folded(uint32_t cp);
bool c_single_quote(uint32_t cp);
bool c_double_quote(uint32_t cp);
bool c_directive(uint32_t cp);
bool c_reserved(uint32_t cp);
bool c_indicator(uint32_t cp);
bool c_flow_indicator(uint32_t cp);
bool b_line_feed(uint32_t cp);
bool b_carriage_return(uint32_t cp);
bool b_char(uint32_t cp);
bool nb_char(uint32_t cp);
bool b_break(uint32_t cp);
bool b_as_line_feed(uint32_t cp);
bool b_non_content(uint32_t cp);
bool s_space(uint32_t cp);
bool s_tab(uint32_t cp);
bool s_white(uint32_t cp);
bool ns_char(uint32_t cp);
bool ns_dec_digit(uint32_t cp);
bool ns_hex_digit(uint32_t cp);
bool ns_ascii_letter(uint32_t cp);
bool ns_word_char(uint32_t cp);
bool ns_uri_char(uint32_t cp);
bool ns_tag_char(uint32_t cp);
bool c_escape(uint32_t cp);
bool ns_esc_null(uint32_t cp);
bool ns_esc_bell(uint32_t cp);
bool ns_esc_backspace(uint32_t cp);
bool ns_esc_horizontal_tab(uint32_t cp);
bool ns_esc_line_feed(uint32_t cp);
bool ns_esc_vertical_tab(uint32_t cp);
bool ns_esc_form_feed(uint32_t cp);
bool ns_esc_carriage_return(uint32_t cp);
bool ns_esc_escape(uint32_t cp);
bool ns_esc_space(uint32_t cp);
bool ns_esc_double_quote(uint32_t cp);
bool ns_esc_slash(uint32_t cp);
bool ns_esc_backslash(uint32_t cp);
bool ns_esc_next_line(uint32_t cp);
bool ns_esc_non_breaking_space(uint32_t cp);
bool ns_esc_line_separator(uint32_t cp);
bool ns_esc_paragraph_separator(uint32_t cp);
bool ns_esc_8_bit(uint32_t cp);
bool ns_esc_16_bit(uint32_t cp);
bool ns_esc_32_bit(uint32_t cp);
bool c_ns_esc_char(uint32_t cp);

}}}}//qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_CHARCLASS
