// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/fullcase.md

#ifndef QOR_PP_H_TEXT_UNICODE_FULLCASE
#define QOR_PP_H_TEXT_UNICODE_FULLCASE

#include "src/configuration/configuration.h"
#include <string_view>
#include <vector>
#include "func.h"

namespace qor{ namespace unicode{

    //Full case mapping of a code-point sequence, per the "Default Case
    //Algorithms" section of the core specification (3.13): the full mappings
    //of SpecialCasing.txt combined with the simple mappings of UnicodeData.txt,
    //with locale tailoring and casing contexts evaluated over the original
    //sequence.
    //
    //locale is a BCP 47 language tag; '-' and '_' are equivalent and only the
    //primary subtag selects the language-sensitive rows ("tr", "az", "lt").
    //An empty tag is the root locale, where unconditional rows and the
    //language-insensitive rows (Final_Sigma) still apply. Condition tokens are
    //classified by spelling: a token containing '_' is a casing context
    //(Final_Sigma, After_I, More_Above, After_Soft_Dotted, Before_Dot, or a
    //Not_ negation of one); anything else is a language tag. An unknown context
    //never satisfies, so a candidate carrying one is rejected rather than
    //misapplied.
    //
    //Among the candidates for a code point in the requested direction whose
    //conditions all hold, the most specific one wins (more condition tokens);
    //a conditioned row therefore overrides the unconditional row (e.g. U+0130
    //lowercases to "i" in tr, not "i" + dot above). A code point with no
    //applicable candidate falls back to its simple mapping in the direction,
    //or to itself when unmapped. A candidate whose mapped sequence is empty
    //removes the code point.
    //
    //This is the string-level operation: context is supplied by the whole
    //input sequence, so the code-point-level API on IUnicodeFunctions exposes
    //only the primitives (special_casing, simple_case, property,
    //combining_class) and takes no context descriptor. The mapped sequence is
    //appended to out; callers clear out first when a fresh result is wanted.
    qor_pp_module_interface(QOR_UNICODE) void FullCaseMapping(
        std::vector<codepoint_t>& out,
        const std::vector<codepoint_t>& in,
        case_direction_t direction,
        std::string_view locale);

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_FULLCASE