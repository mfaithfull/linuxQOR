// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/utf16be.h"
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

qor_pp_test_case(utf16BERegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char16_t>(
        Mib::UTF16BE, "UTF-16BE", "UTF-16BE",
        std::vector< std::string >{ "csUTF16BE" })).isTrue();
}

qor_pp_test_case(utf16BEMatchesRFC2781BigEndianGolden)
{
    // RFC 2781 section 5: U+12345 is the surrogate pair D808 DF45 in the
    // big-endian stream. The page byte-swaps every unit it writes, so on a
    // little-endian host the buffer's bytes are the RFC 2781 BE stream and
    // the stored units are the byte-swaps of the RFC 2781 units.
    UTF16BECodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x12345, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x08D8).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x45DF).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == 0x12345).isTrue();
    qor_pp_assert_that(consumed == 2).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00A9, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA900).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == 0x00A9).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(utf16BERoundTripsSampleCodePoints)
{
    UTF16BECodePage page;

    const uint32_t samples[] = { 0x0000, 0x0041, 0x0391, 0x263A, 0xAC00, 0xD7FF, 0xE000, 0x10000, 0x12345, 0x10FFFD };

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

qor_pp_test_case(utf16BERoundTripsExhaustiveScalarSpace)
{
    // Every code point in the legal scalar space (0x0000-0x10FFFF excluding
    // the surrogate range) round-trips through Encode then Decode.
    UTF16BECodePage page;

    for(uint32_t cp = 0; cp <= 0x10FFFF; ++cp)
    {
        if(cp >= 0xD800 && cp <= 0xDFFF)
        {
            continue;
        }

        std::vector< char16_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(ok).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == units.size()).isTrue();
    }
}

qor_pp_test_case(utf16BEReturnsSwappedSentinelForInvalidScalarValues)
{
    // Invalid scalar values (lone surrogate code points, values above
    // 0x10FFFF) encode as the replacement character, stored byte-swapped.
    UTF16BECodePage page;

    std::vector< char16_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xD800, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xFDFF).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x110000, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xFDFF).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(utf16BEReturnsSentinelForLoneSurrogateUnits)
{
    UTF16BECodePage page;

    size_t consumed = 0;

    // A lone high half (byte-swapped D808) with no following low half.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x08D8 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    // A lone low half (byte-swapped DF45).
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x45DF }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    // A high half followed by a non-low half: only the high half is consumed.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x08D8, 0x4100 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    // No input: sentinel, nothing consumed.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({}), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 0).isTrue();
}