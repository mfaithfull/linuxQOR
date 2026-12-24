// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/utf32be.h"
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

qor_pp_test_case(utf32BERegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char32_t>(
        Mib::UTF32BE, "UTF-32BE", "UTF-32BE",
        std::vector< std::string >{ "csUTF32BE" })).isTrue();
}

qor_pp_test_case(utf32BEMatchesTR19BigEndianGolden)
{
    // Unicode TR #19: U+12345 serialises big-endian as 00 01 23 45. The page
    // byte-swaps every unit it writes, so on a little-endian host the stored
    // unit is the byte-swap of the scalar value: 0x45230100.
    UTF32BECodePage page;

    std::vector< char32_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x12345, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x45230100).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == 0x12345).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0000, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00000000).isTrue();
}

qor_pp_test_case(utf32BERoundTripsSampleCodePoints)
{
    UTF32BECodePage page;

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

qor_pp_test_case(utf32BERoundTripsExhaustiveScalarSpace)
{
    UTF32BECodePage page;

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

qor_pp_test_case(utf32BEReturnsSwappedSentinelForInvalidScalarValues)
{
    // Invalid scalar values encode as the replacement character, byte-swapped.
    UTF32BECodePage page;

    std::vector< char32_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xD800, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xFDFF0000).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x110000, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xFDFF0000).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(utf32BEReturnsSentinelForSurrogateUnits)
{
    // A surrogate code unit is not a scalar value in UTF-32. The byte-swapped
    // form of U+D800 is 0x00D80000; un-swapping it yields a surrogate, so the
    // unit decodes to the sentinel consuming one unit.
    UTF32BECodePage page;

    size_t consumed = 0;

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x00D80000 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({ 0x45DF0000 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromUnits({}), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 0).isTrue();
}