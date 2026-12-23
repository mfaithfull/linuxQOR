// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/euckr.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
}

qor_pp_test_case(euckrRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::EUCKR, "EUC-KR", "EUC-KR",
        std::vector< std::string >{ "csEUCKR" })).isTrue();
}

qor_pp_test_case(euckrRoundTripsAsciiRange)
{
    EUCKRCodePage page;

    for(uint32_t b = 0; b <= 0x7F; ++b)
    {
        const char8_t unit[1] = { static_cast< char8_t >(b) };
        const char8_t* chars = unit;
        size_t available = 1;

        const CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(cp.Value() == b).isTrue();
        qor_pp_assert_that(chars - unit == 1).isTrue();

        std::vector< char8_t > units;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, b, units)).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();
    }
}

qor_pp_test_case(euckrRoundTripsFullTwoByteDomain)
{
    // Scan every lead/trail pair the table's ranges cover; each mapped
    // sequence must decode to a code point that re-encodes to the same pair.
    EUCKRCodePage page;

    uint32_t mappedCount = 0;

    for(uint32_t lead = 0xA1; lead <= 0xFD; ++lead)
    {
        for(uint32_t trail = 0xA1; trail <= 0xFE; ++trail)
        {
            const char8_t pair[2] = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };
            const char8_t* chars = pair;
            size_t available = 2;

            const CodePoint cp = page.Decode(chars, available);

            if(cp.Value() == Sentinel)
            {
                continue;
            }

            qor_pp_assert_that(chars - pair == 2).isTrue();
            ++mappedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();
            qor_pp_assert_that(units.size() == 2).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == lead).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[1]) == trail).isTrue();
        }
    }

    qor_pp_assert_that(mappedCount == 8224).isTrue();
}

qor_pp_test_case(euckrMatchesUnicodeTableGoldens)
{
    // KS X 1001 via the Unicode public mapping: U+3000 at EUC 0xA1A1,
    // U+AC00 (HANGUL SYLLABLE KIYEOK-A) at EUC 0xB0A1.
    EUCKRCodePage page;

    const char8_t ideographicSpace[2] = { 0xA1, 0xA1 };
    const char8_t* chars = ideographicSpace;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();

    const char8_t kiyeokA[2] = { 0xB0, 0xA1 };
    chars = kiyeokA;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xAC00).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xAC00, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();
}

qor_pp_test_case(euckrReturnsSentinelOnTruncatedAndInvalidInput)
{
    EUCKRCodePage page;

    const char8_t loneLead[1] = { static_cast< char8_t >(0xB0) };
    const char8_t* chars = loneLead;
    size_t available = 1;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneLead == 1).isTrue();

    const char8_t lowTrail[2] = { static_cast< char8_t >(0xB0), static_cast< char8_t >(0x41) };
    chars = lowTrail;
    available = 2;
    const CodePoint cpLowTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpLowTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

    const char8_t outOfRange[2] = { static_cast< char8_t >(0xFF), static_cast< char8_t >(0xA1) };
    chars = outOfRange;
    available = 2;
    const CodePoint cpRange = page.Decode(chars, available);
    qor_pp_assert_that(cpRange.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - outOfRange == 1).isTrue();

    chars = nullptr;
    available = 0;
    const CodePoint cpEmpty = page.Decode(chars, available);
    qor_pp_assert_that(cpEmpty.Value() == Sentinel).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(euckrEncodeRejectsUnmappedCodePoints)
{
    EUCKRCodePage page;

    std::vector< char8_t > units;

    const bool control = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(control == false).isTrue();

    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}