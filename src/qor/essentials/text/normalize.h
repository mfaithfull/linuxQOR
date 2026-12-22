// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/normalize.md

#ifndef QOR_PP_H_TEXT_NORMALIZE
#define QOR_PP_H_TEXT_NORMALIZE

#include "src/configuration/configuration.h"
#include <vector>
#include "src/qor/essentials/text/unicode/func.h"

namespace qor{

    //String-level Unicode normalization (NFC/NFD/NFKC/NFKD) over a whole
    //codepoint sequence, driving the qor_unicode primitives. Contract: normalize.md.
    qor_pp_module_interface(QOR_TEXT) void NormalizeCodePoints(
        std::vector<uint32_t>& out,
        const std::vector<uint32_t>& in,
        qor::unicode::normalization_form_t form);

}//qor

#endif//QOR_PP_H_TEXT_NORMALIZE