// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/ucs4.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;

    std::vector< char32_t > FromUnits(const std::vector< uint32_t >& values)
    {
        std::vector< char32_t > units;
        for(const uint32_t value : values)
        {
            units.push_back(static_cast< char32_t >(value));
        }
        return units;
    }
}

qor_pp_test_case(ucs4RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char32_t>(
        Mib::UCS4, "ISO-10646-UCS-4", "ISO-10646-UCS-4",
        std::vector< std::string >{ "csUCS4" })).isTrue();
}

qor_pp_test_case(ucs4MatchesISO10646Golden)
{
    // ISO 10646 UCS-4: one 32-bit unit per code point, native order. The
    // IANA "31-bit numbers" note is a historical artefact of ISO/IEC
    // 10646-1:1993's code space; the codec implements the modern full scalar
    // space, as UTF-32 (Mib 1017) does.
    UCS4CodePage page;

    std::vector< char32_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00000041).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x12345, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00012345).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0000, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00000000).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x00012345 }), consumed).Value() == 0x12345).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(ucs4RoundTripsSampleCodePoints)
{
    UCS4CodePage page;

    const uint32_t samples[] = { 0x0000, 0x0041, 0x0391, 0x263A, 0xAC00, 0xD7FF, 0xE000, 0x10000, 0x12345, 0x10FFFD };

    for(const uint32_t cp : samples)
    {
        std::vector< char32_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(ok).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == units.size()).isTrue();
    }
}

qor_pp_test_case(ucs4RoundTripsExhaustiveScalarSpace)
{
    UCS4CodePage page;

    for(uint32_t cp = 0; cp <= 0x10FFFF; ++cp)
    {
        if(cp >= 0xD800 && cp <= 0xDFFF)
        {
            continue;
        }

        std::vector< char32_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(ok).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == units.size()).isTrue();
    }
}

qor_pp_test_case(ucs4ReturnsSentinelForInvalidScalarValues)
{
    // Invalid scalar values encode as the replacement character.
    UCS4CodePage page;

    std::vector< char32_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xD800, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == Sentinel).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x110000, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == Sentinel).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(ucs4ReturnsSentinelForSurrogateUnits)
{
    // A surrogate code unit is not a scalar value in UCS-4. It decodes to
    // the sentinel consuming one unit; empty input yields the sentinel.
    UCS4CodePage page;

    size_t consumed = 0;

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x0000D800 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x0000DFFF }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({}), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 0).isTrue();
}