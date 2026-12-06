// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/tokens.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_TOKENS
#define QOR_PP_H_DATA_CSS_PARSER_TOKENS

#include <map>
#include <string>

#include "src/components/data/parser/tokens.h"

namespace qor { namespace data { namespace parser { namespace css {

    enum class cssToken : uint64_t
    {
        ident = static_cast<uint64_t>(eToken::Max) + 1ull,//19
        at_keyword,
        hash,
        string,
        bad_string,
        url,//24
        bad_url,
        function,
        number,
        percentage,
        dimension,//29
        whitespace,
        CDO,
        CDC,
        colon,
        semicolon,//34
        comma,
        bracket_open,
        bracket_close,
        paren_open,
        paren_close,//39
        brace_open,
        brace_close,
        delim,
        stylesheet,
        qualified_rule,//44
        at_rule,
        declaration_list,
        declaration,
        comment,
    };

    static const std::map<const cssToken, const std::string> cssTokenNames = {{
        {cssToken::ident, "ident"},
        {cssToken::at_keyword, "at_keyword"},
        {cssToken::hash, "hash"},
        {cssToken::string, "string"},
        {cssToken::bad_string, "bad_string"},
        {cssToken::url, "url"},
        {cssToken::bad_url, "bad_url"},
        {cssToken::function, "function"},
        {cssToken::number, "number"},
        {cssToken::percentage, "percentage"},
        {cssToken::dimension, "dimension"},
        {cssToken::whitespace, "whitespace"},
        {cssToken::CDO, "CDO"},
        {cssToken::CDC, "CDC"},
        {cssToken::colon, "colon"},
        {cssToken::semicolon, "semicolon"},
        {cssToken::comma, "comma"},
        {cssToken::bracket_open, "bracket_open"},
        {cssToken::bracket_close, "bracket_close"},
        {cssToken::paren_open, "paren_open"},
        {cssToken::paren_close, "paren_close"},
        {cssToken::brace_open, "brace_open"},
        {cssToken::brace_close, "brace_close"},
        {cssToken::delim, "delim"},
        {cssToken::stylesheet, "stylesheet"},
        {cssToken::qualified_rule, "qualified_rule"},
        {cssToken::at_rule, "at_rule"},
        {cssToken::declaration_list, "declaration_list"},
        {cssToken::declaration, "declaration"},
        {cssToken::comment, "comment"}
    }};

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_TOKENS
