// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/extracodecs/codepages/ibm862.h"
#include "../codec/codepage_harness.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(ibm862codepageRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::IBM862, "IBM862", "IBM862",
        std::vector< std::string >{ "cp862", "862", "csPC862LatinHebrew" })).isTrue();
}

qor_pp_test_case(ibm862codepageEveryByteDecodesAndReencodes)
{
    IBM862CodePage page;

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
    }
}

qor_pp_test_case(ibm862codepageMappedCodePointsRoundTripThroughEncode)
{
    IBM862CodePage page;

    for(uint32_t b = 0; b <= 0xFF; ++b)
    {
        const char8_t unit[1] = { static_cast< char8_t >(b) };
        const char8_t* chars = unit;
        size_t available = 1;
        const uint32_t cp = page.Decode(chars, available).Value();

        if(cp == 0) continue;

        std::vector< char8_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);

        qor_pp_assert_that(ok).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();

        const char8_t* encoded = units.data();
        size_t readAvailable = 1;
        const CodePoint decoded = page.Decode(encoded, readAvailable);

        qor_pp_assert_that(decoded.Value() == cp).isTrue();
    }
}

qor_pp_test_case(ibm862codepageEncodeRejectsUnmappedCodePoints)
{
    IBM862CodePage page;

    std::vector< char8_t > units;

    const bool unmappedLow = codepage_harness::EncodeCodePoint(page, 0x0100, units);
    qor_pp_assert_that(unmappedLow == false).isTrue();

    const bool unmappedHigh = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(unmappedHigh == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(ibm862codepageDecodeReturnsSentinelWithNoInput)
{
    IBM862CodePage page;

    const char8_t* chars = nullptr;
    size_t available = 0;
    const CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(ibm862codepageGoldenVectors)
{
    IBM862CodePage page;

    const struct GoldenVector
    {
        uint32_t byte;
        uint32_t codePoint;
    } vectors[] = {
        { 0x80, 0x05D0 },
        { 0x9B, 0x00A2 },
        { 0xE0, 0x03B1 },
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