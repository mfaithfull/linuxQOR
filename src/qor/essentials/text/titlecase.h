// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/titlecase.md

#ifndef QOR_PP_H_TEXT_TITLECASE
#define QOR_PP_H_TEXT_TITLECASE

#include "src/configuration/configuration.h"
#include <string_view>
#include <vector>

namespace qor{

    //String-level titlecase (core-spec 3.13.2 R3 toTitlecase) over a whole
    //codepoint sequence: UAX #29 word boundaries from qor_textsegment, Titlecase
    //and Lowercase mappings from qor_unicode. Contract: titlecase.md.
    qor_pp_module_interface(QOR_TEXT) void TitleCaseMapping(
        std::vector<uint32_t>& out,
        const std::vector<uint32_t>& in,
        std::string_view locale);

}//qor

#endif//QOR_PP_H_TEXT_TITLECASE