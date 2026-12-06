// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/atrulespecialize.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_ATRULESPECIALIZE
#define QOR_PP_H_DATA_CSS_PARSER_ATRULESPECIALIZE

#include <string>
#include <vector>

#include "src/components/data/formats/css/model/componentvalue.h"
#include "src/components/data/formats/css/model/mediarule.h"

namespace qor { namespace data { namespace parser { namespace css {

    //D141 hand-written typed prelude parsers over parseComponentValues output
    //(SelectorParser precedent). Never throw, never drop: a malformed typed
    //prelude leaves the typed fields empty and the generic text round-trips.

    model::css::MediaQueryList ParseMediaQueryList(const std::u32string& prelude);

    std::vector<model::css::ComponentValue> ParseSupportsCondition(const std::u32string& prelude);

    //url text (quotes stripped) + media query list tail; a tail carrying
    //layer/supports flags leaves media empty (out of scope).
    void ParseImportParts(const std::u32string& prelude, std::u32string& url, model::css::MediaQueryList& media);

    std::u32string ParseKeyframesName(const std::u32string& prelude);

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_ATRULESPECIALIZE
