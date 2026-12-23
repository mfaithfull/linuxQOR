// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/isolatin15.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(isolatin15RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::ISOLatin15, "ISO-8859-15", "ISO-8859-15",
        std::vector< std::string >{ "ISO_8859-15", "Latin-9", "csISO885915" })).isTrue();
}

qor_pp_test_case(isolatin15EveryByteDecodesAndReencodes)
{
    ISOLatin15CodePage page;

    for(uint32_t b = 0; b <= 0xFF; ++b)
    {
        const char8_t unit[1] = { static_cast< char8_t >(b) };
        const char8_t* chars = unit;
        size_t available = 1;

        const CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(chars - unit == 1).isTrue();
        qor_pp_assert_that(available == 0).isTrue();

        std::vector< char8_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp.Value(), units);

        qor_pp_assert_that(ok).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();
    }
}

qor_pp_test_case(isolatin15MappedCodePointsRoundTripThroughEncode)
{
    ISOLatin15CodePage page;

    for(uint32_t b = 0; b <= 0xFF; ++b)
    {
        const char8_t unit[1] = { static_cast< char8_t >(b) };
        const char8_t* chars = unit;
        size_t available = 1;
        const uint32_t cp = page.Decode(chars, available).Value();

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

qor_pp_test_case(isolatin15EncodeRejectsUnmappedCodePoints)
{
    ISOLatin15CodePage page;

    std::vector< char8_t > units;

    const bool unmappedLow = codepage_harness::EncodeCodePoint(page, 0x0100, units);
    qor_pp_assert_that(unmappedLow == false).isTrue();

    const bool unmappedHigh = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(unmappedHigh == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(isolatin15DecodeReturnsSentinelWithNoInput)
{
    ISOLatin15CodePage page;

    const char8_t* chars = nullptr;
    size_t available = 0;
    const CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(isolatin15EuroAndLigatureGoldens)
{
    ISOLatin15CodePage page;

    const char8_t euro[1] = { static_cast< char8_t >(0xA4) };
    const char8_t* chars = euro;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x20AC).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x20AC, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA4).isTrue();

    const char8_t oe[1] = { static_cast< char8_t >(0xBD) };
    chars = oe;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x0153).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0153, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xBD).isTrue();
}