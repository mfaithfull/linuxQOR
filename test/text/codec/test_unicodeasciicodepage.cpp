// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/unicodeascii.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
    constexpr uint32_t ProfileMax = 0x7F;

    std::vector< char16_t > FromUnits(const std::vector< uint32_t >& values)
    {
        std::vector< char16_t > units;
        for(const uint32_t value : values)
        {
            units.push_back(static_cast< char16_t >(value));
        }
        return units;
    }
}

qor_pp_test_case(unicodeASCIIRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char16_t>(
        Mib::UnicodeASCII, "ISO-10646-UCS-Basic", "ISO-10646-UCS-Basic",
        std::vector< std::string >{ "csUnicodeASCII" })).isTrue();
}

qor_pp_test_case(unicodeASCIIMatchesUnitGoldens)
{
    // ISO 10646 UCS-Basic: the ASCII subset of Unicode, collection 1
    // (contiguous U+0000-U+007F). Each code point stores as its own 16-bit
    // unit.
    UnicodeASCIICodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0000, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x0000).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x0041).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x007F, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x007F).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x0041 }), consumed).Value() == 0x0041).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(unicodeASCIIRoundTripsSampleCodePoints)
{
    UnicodeASCIICodePage page;

    const uint32_t samples[] = { 0x0000, 0x000A, 0x0041, 0x007E, 0x007F };

    for(const uint32_t cp : samples)
    {
        std::vector< char16_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(ok).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == units.size()).isTrue();
    }
}

qor_pp_test_case(unicodeASCIIRoundTripsExhaustiveBMP)
{
    // Sweep the whole 16-bit domain: in-profile non-surrogates round-trip;
    // surrogate code points encode as the replacement character (CP-5);
    // valid out-of-profile code points fail; decode accepts any BMP unit
    // (the profile is an Encode-side rule — documented asymmetry).
    UnicodeASCIICodePage page;

    for(uint32_t cp = 0; cp <= 0xFFFF; ++cp)
    {
        std::vector< char16_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);

        if(cp >= 0xD800 && cp <= 0xDFFF)
        {
            qor_pp_assert_that(ok).isTrue();
            qor_pp_assert_that(units.size() == 1).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == Sentinel).isTrue();

            size_t consumed = 0;
            qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == Sentinel).isTrue();
            qor_pp_assert_that(consumed == 1).isTrue();
        }
        else if(cp <= ProfileMax)
        {
            qor_pp_assert_that(ok).isTrue();
            qor_pp_assert_that(units.size() == 1).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == cp).isTrue();

            size_t consumed = 0;
            qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == cp).isTrue();
            qor_pp_assert_that(consumed == 1).isTrue();
        }
        else
        {
            qor_pp_assert_that(ok).isFalse();
            qor_pp_assert_that(units.empty()).isTrue();
        }
    }
}

qor_pp_test_case(unicodeASCIIRejectsOutOfProfileCodePoints)
{
    // Basic Latin is the whole repertoire: every valid code point above
    // U+007F — including astral scalar values — fails (CP-5).
    UnicodeASCIICodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0080, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00E9, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0391, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10000, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10FFFF, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(unicodeASCIIReturnsSentinelForInvalidInput)
{
    // Invalid scalar inputs (lone surrogate code points, values above
    // 0x10FFFF) encode as the replacement character; surrogate units in
    // input decode to the sentinel consuming one unit; empty input yields
    // the sentinel without consuming.
    UnicodeASCIICodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xD800, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == Sentinel).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x110000, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == Sentinel).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0xD800 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0xDFFF }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({}), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 0).isTrue();
}