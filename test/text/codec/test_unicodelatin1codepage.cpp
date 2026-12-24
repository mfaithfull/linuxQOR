// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/unicodelatin1.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
    constexpr uint32_t ProfileMax = 0xFF;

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

qor_pp_test_case(unicodeLatin1RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char16_t>(
        Mib::UnicodeLatin1, "ISO-10646-Unicode-Latin1", "ISO-10646-Unicode-Latin1",
        std::vector< std::string >{ "csUnicodeLatin1", "ISO-10646" })).isTrue();
}

qor_pp_test_case(unicodeLatin1MatchesUnitGoldens)
{
    // RFC 1815 Unicode-Latin1: Basic Latin + Latin-1 Supplement, collections
    // 1-2 (contiguous U+0000-U+00FF). Each code point stores as its own
    // 16-bit unit; U+00E9 is the Latin-1 Supplement exemplar.
    UnicodeLatin1CodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x0041).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00E9, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00E9).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00FF, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00FF).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x00E9 }), consumed).Value() == 0x00E9).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(unicodeLatin1RoundTripsSampleCodePoints)
{
    UnicodeLatin1CodePage page;

    const uint32_t samples[] = { 0x0000, 0x0041, 0x007F, 0x0080, 0x00A0, 0x00E9, 0x00FF };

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

qor_pp_test_case(unicodeLatin1RoundTripsExhaustiveBMP)
{
    // Sweep the whole 16-bit domain: in-profile non-surrogates round-trip;
    // surrogate code points encode as the replacement character (CP-5);
    // valid out-of-profile code points fail; decode accepts any BMP unit
    // (the profile is an Encode-side rule — documented asymmetry).
    UnicodeLatin1CodePage page;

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

qor_pp_test_case(unicodeLatin1RejectsOutOfProfileCodePoints)
{
    // Collections 1-2 are the whole repertoire: every valid code point above
    // U+00FF — including astral scalar values — fails (CP-5).
    UnicodeLatin1CodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0100, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0391, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xAC00, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10000, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10FFFF, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(unicodeLatin1ReturnsSentinelForInvalidInput)
{
    UnicodeLatin1CodePage page;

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