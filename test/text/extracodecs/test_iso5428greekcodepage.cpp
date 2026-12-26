// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/extracodecs/codepages/iso5428greek.h"
#include "../codec/codepage_harness.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(iso5428greekCodePageRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::ISO5428Greek, "ISO_5428:1980", "ISO_5428:1980",
        std::vector< std::string >{ "iso-ir-55", "csISO5428Greek" })).isTrue();
}

qor_pp_test_case(iso5428greekCodePageEveryByteDecodesAndReencodes)
{
    ISO5428GreekCodePage page;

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

qor_pp_test_case(iso5428greekCodePageMappedCodePointsRoundTripThroughEncode)
{
    ISO5428GreekCodePage page;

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

qor_pp_test_case(iso5428greekCodePageEncodeRejectsUnmappedCodePoints)
{
    ISO5428GreekCodePage page;

    std::vector< char8_t > units;

    const bool unmappedNull = codepage_harness::EncodeCodePoint(page, 0x0000, units);
    qor_pp_assert_that(unmappedNull == false).isTrue();

    const bool unmappedCyrillic = codepage_harness::EncodeCodePoint(page, 0x0410, units);
    qor_pp_assert_that(unmappedCyrillic == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(iso5428greekCodePageDecodeReturnsSentinelWithNoInput)
{
    ISO5428GreekCodePage page;

    const char8_t* chars = nullptr;
    size_t available = 0;
    const CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(iso5428greekCodePageGoldenVectors)
{
    ISO5428GreekCodePage page;

    const struct GoldenVector
    {
        uint32_t byte;
        uint32_t codePoint;
    } vectors[] = {
        { 0x20, 0x0020 },
        { 0x30, 0x00AB },
        { 0x31, 0x00BB },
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