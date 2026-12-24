// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/unicodejapanese.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;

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

qor_pp_test_case(unicodeJapaneseRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char16_t>(
        Mib::UnicodeJapanese, "ISO-10646-J-1", "ISO-10646-J-1",
        std::vector< std::string >{ "csUnicodeJapanese" })).isTrue();
}

qor_pp_test_case(unicodeJapaneseMatchesUnitGoldens)
{
    // RFC 1815 ISO 10646 Japanese profiles the BMP to a non-contiguous set
    // (Basic Latin, Latin-1, Greek, Cyrillic, Hiragana, Katakana, restricted
    // CJK). The codec implements the full BMP transform and documents the
    // profile without enforcing membership; unit goldens span three of the
    // profiled collections.
    UnicodeJapaneseCodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x0041).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0391, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x0391).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0410, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x0410).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x0391 }), consumed).Value() == 0x0391).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(unicodeJapaneseRoundTripsSampleCodePoints)
{
    UnicodeJapaneseCodePage page;

    const uint32_t samples[] = { 0x0000, 0x0041, 0x0391, 0x0410, 0x263A, 0xAC00, 0xD7FF, 0xE000, 0xFFFD, 0xFFFF };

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

qor_pp_test_case(unicodeJapaneseRoundTripsExhaustiveBMP)
{
    // Full BMP transform: non-surrogate units round-trip exactly; surrogate
    // code points encode as the replacement character (CP-5). The RFC 1815
    // repertoire is documented, not enforced.
    UnicodeJapaneseCodePage page;

    for(uint32_t cp = 0; cp <= 0xFFFF; ++cp)
    {
        std::vector< char16_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(ok).isTrue();

        if(cp >= 0xD800 && cp <= 0xDFFF)
        {
            qor_pp_assert_that(units.size() == 1).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == Sentinel).isTrue();
        }
        else
        {
            qor_pp_assert_that(units.size() == 1).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == cp).isTrue();
        }

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(consumed == 1).isTrue();

        if(cp >= 0xD800 && cp <= 0xDFFF)
        {
            qor_pp_assert_that(decoded.Value() == Sentinel).isTrue();
        }
        else
        {
            qor_pp_assert_that(decoded.Value() == cp).isTrue();
        }
    }
}

qor_pp_test_case(unicodeJapaneseRejectsAstralCodePoints)
{
    // The J-1 transform carries only the BMP: a valid scalar above 0xFFFF
    // cannot be represented and Encode fails (CP-5).
    UnicodeJapaneseCodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10000, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x12345, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10FFFF, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(unicodeJapaneseReturnsSentinelForInvalidInput)
{
    UnicodeJapaneseCodePage page;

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