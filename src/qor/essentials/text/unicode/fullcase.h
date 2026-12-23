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

    //String-level full case mapping per the core specification's "Default Case
    //Algorithms" (3.13); full contract recorded in fullcase.md. When spans is
    //given (not nullptr), (*spans)[i] is the index in out where in[i]'s mapped
    //sequence begins; spans must be pre-sized to in.size(). Zero-length spans
    //are legal (e.g. the tr row that drops U+0307 when lowercasing).
    qor_pp_module_interface(QOR_UNICODE) void FullCaseMapping(
        std::vector<codepoint_t>& out,
        const std::vector<codepoint_t>& in,
        case_direction_t direction,
        std::string_view locale,
        std::vector<uint32_t>* spans = nullptr);

    //String-level case folding per CaseFolding.txt; locale- and context-free,
    //mode selects SIMPLE/FULL/TURKIC_*. Full contract recorded in fullcase.md.
    qor_pp_module_interface(QOR_UNICODE) void CaseFoldMapping(
        std::vector<codepoint_t>& out,
        const std::vector<codepoint_t>& in,
        case_fold_mode_t mode);

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_FULLCASE