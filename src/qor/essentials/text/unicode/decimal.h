// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/decimal.md

#ifndef QOR_PP_H_TEXT_UNICODE_DECIMAL
#define QOR_PP_H_TEXT_UNICODE_DECIMAL

#include "src/configuration/configuration.h"
#include <optional>
#include <span>
#include "func.h"

namespace qor{ namespace unicode{

    // Parse a Unicode digit sequence to its base-10 positional value.
    // Digits only - no sign/grouping/locale/exponent/whitespace.
    // Full contract recorded in decimal.md.
    qor_pp_module_interface(QOR_UNICODE) std::optional<int64_t> ParseDecimal(std::span<const codepoint_t> digits);

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_DECIMAL