// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/charclass.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_CHARCLASS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_CHARCLASS

#include <cstdint>

namespace qor { namespace protocols { namespace yaml {

//Named predicates for the section-5 character productions that have live
//callers: the parser's single source of character-class truth.
namespace charclass {

bool nb_json(uint32_t cp);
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
bool c_single_quote(uint32_t cp);
bool c_double_quote(uint32_t cp);
bool c_indicator(uint32_t cp);
bool c_flow_indicator(uint32_t cp);
bool b_line_feed(uint32_t cp);
bool b_carriage_return(uint32_t cp);
bool b_char(uint32_t cp);
bool nb_char(uint32_t cp);
bool b_break(uint32_t cp);
bool b_non_content(uint32_t cp);
bool s_space(uint32_t cp);
bool s_tab(uint32_t cp);
bool s_white(uint32_t cp);
bool ns_char(uint32_t cp);
bool ns_dec_digit(uint32_t cp);
bool ns_hex_digit(uint32_t cp);
bool ns_word_char(uint32_t cp);
bool ns_uri_char(uint32_t cp);
bool ns_tag_char(uint32_t cp);

}}}}//qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_CHARCLASS
