// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/decimal.md

#include "src/configuration/configuration.h"
#include <cstdint>
#include <limits>
#include "decimal.h"
#include "ucdfunctions.h"

namespace qor{ namespace unicode{

    std::optional<int64_t> ParseDecimal(std::span<const codepoint_t> digits)
    {
        if (digits.empty())
        {
            return std::nullopt;
        }

        UCDFunctions funcs;
        int64_t value = 0;
        const int64_t max_value = std::numeric_limits<int64_t>::max();

        for (codepoint_t cp : digits)
        {
            auto d = funcs.digit_value(cp);
            if (!d)
            {
                return std::nullopt;
            }
            // Overflow guard: value * 10 + d would overflow if value > (max_value - d) / 10
            if (value > (max_value - *d) / 10)
            {
                return std::nullopt;
            }
            value = value * 10 + *d;
        }

        return value;
    }

}}//qor::unicode