// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/extracodecs/codepages/adobesymbolencoding.h"
#include "../codec/codepage_harness.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(adobesymbolencodingcodepageRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::AdobeSymbolEncoding, "Adobe-Symbol-Encoding", "Adobe-Symbol-Encoding",
        std::vector< std::string >{ "csHPPSMath" })).isTrue();
}

qor_pp_test_case(adobesymbolencodingcodepageEveryByteDecodesAndReencodes)
{
    AdobeSymbolEncodingCodePage page;

    for(uint32_t b = 0; b <= 0xFF; ++b)
    {
        const char8_t unit[1] = { static_cast< char8_t >(b) };
        const char8_t* chars = unit;
        size_t available = 1;

        const CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(chars - unit == 1).isTrue();
        qor_pp_assert_that(available == 0).isTrue();

        if(cp.Value() == 0) continue;

        std::vector< char8_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp.Value(), units);

        qor_pp_assert_that(ok).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();

        const char8_t* encoded = units.data();
        size_t readAvailable = 1;
        const CodePoint decoded = page.Decode(encoded, readAvailable);

        qor_pp_assert_that(decoded.Value() == cp.Value()).isTrue();
    }
}

qor_pp_test_case(adobesymbolencodingcodepageNonInjectiveBytesEncodeEitherValueToSameByte)
{
    AdobeSymbolEncodingCodePage page;

    const struct NonInjectiveByte
    {
        uint32_t byte;
        uint32_t first;
        uint32_t second;
    } multiValued[] = {
        { 0x20, 0x0020, 0x00A0 },
        { 0x44, 0x0394, 0x2206 },
        { 0x57, 0x03A9, 0x2126 },
        { 0x6D, 0x00B5, 0x03BC },
        { 0xA4, 0x2044, 0x2215 },
    };

    for(const NonInjectiveByte& entry : multiValued)
    {
        std::vector< char8_t > firstUnits;
        const bool firstOk = codepage_harness::EncodeCodePoint(page, entry.first, firstUnits);
        qor_pp_assert_that(firstOk).isTrue();
        qor_pp_assert_that(firstUnits.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(firstUnits[0]) == entry.byte).isTrue();

        std::vector< char8_t > secondUnits;
        const bool secondOk = codepage_harness::EncodeCodePoint(page, entry.second, secondUnits);
        qor_pp_assert_that(secondOk).isTrue();
        qor_pp_assert_that(secondUnits.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(secondUnits[0]) == entry.byte).isTrue();

        const char8_t* chars = firstUnits.data();
        size_t available = 1;
        const CodePoint decoded = page.Decode(chars, available);
        qor_pp_assert_that(decoded.Value() == entry.first).isTrue();

        const char8_t* secondChars = secondUnits.data();
        size_t secondAvailable = secondUnits.size();
        const CodePoint roundTrip = page.Decode(secondChars, secondAvailable);
        qor_pp_assert_that(roundTrip.Value() == entry.first).isTrue();
        qor_pp_assert_that(roundTrip.Value() != entry.second).isTrue();
    }
}

qor_pp_test_case(adobesymbolencodingcodepageEncodeRejectsUnmappedCodePoints)
{
    AdobeSymbolEncodingCodePage page;

    std::vector< char8_t > units;

    const bool unmappedNull = codepage_harness::EncodeCodePoint(page, 0x0000, units);
    qor_pp_assert_that(unmappedNull == false).isTrue();

    const bool unmappedHebrew = codepage_harness::EncodeCodePoint(page, 0x05D0, units);
    qor_pp_assert_that(unmappedHebrew == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(adobesymbolencodingcodepageDecodeReturnsSentinelWithNoInput)
{
    AdobeSymbolEncodingCodePage page;

    const char8_t* chars = nullptr;
    size_t available = 0;
    const CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(adobesymbolencodingcodepageGoldenVectors)
{
    AdobeSymbolEncodingCodePage page;

    const struct GoldenVector
    {
        uint32_t byte;
        uint32_t codePoint;
    } vectors[] = {
        { 0x20, 0x0020 },
        { 0x22, 0x2200 },
        { 0x41, 0x0391 },
        { 0x61, 0x03B1 },
        { 0x5C, 0x2234 },
    };

    for(const GoldenVector& vector : vectors)
    {
        const char8_t unit[1] = { static_cast< char8_t >(vector.byte) };
        const char8_t* chars = unit;
        size_t available = 1;
        const CodePoint decoded = page.Decode(chars, available);

        qor_pp_assert_that(decoded.Value() == vector.codePoint).isTrue();
        qor_pp_assert_that(available == 0).isTrue();

        std::vector< char8_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, vector.codePoint, units);

        qor_pp_assert_that(ok).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == vector.byte).isTrue();
    }
}