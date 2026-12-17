// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/collation.md

#ifndef QOR_PP_H_TEXT_UNICODE_COLLATION
#define QOR_PP_H_TEXT_UNICODE_COLLATION

#include "src/configuration/configuration.h"
#include <vector>
#include "func.h"

namespace qor{ namespace unicode{

    //UCA sort key at Tertiary strength over the DUCET 18.0.0 root; the key
    //replaces out's contents. Full contract recorded in collation.md.
    qor_pp_module_interface(QOR_UNICODE) void CollationSortKey(
        std::vector<uint16_t>& out,
        const std::vector<codepoint_t>& in);

    //UCA comparison at Tertiary strength: <0, 0 or >0 for a<b, a==b and a>b.
    //Full contract recorded in collation.md.
    qor_pp_module_interface(QOR_UNICODE) int CollationCompare(
        const std::vector<codepoint_t>& a,
        const std::vector<codepoint_t>& b);

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_COLLATION