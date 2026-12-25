// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <string>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/viqr.h"
#include "src/qor/essentials/text/codec/codepages/tables/viqr.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(viqrCodePageRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::VIQR, "VIQR", "VIQR",
        std::vector< std::string >{ "csVIQR" })).isTrue();
}

qor_pp_test_case(viqrCodePageGoldenVectorsFromRfc1456)
{
    VIQRCodePage page;

    struct Golden { uint32_t codePoint; const char* sequence; };
    const Golden goldens[] = {
        { 0x0061, "a"   },  // a
        { 0x00E1, "a'"  },  // a acute
        { 0x0103, "a("  },  // a breve
        { 0x00E2, "a^"  },  // a circumflex
        { 0x1EA5, "a^'" },  // a circumflex acute
        { 0x01A1, "o+"  },  // o horn
        { 0x1EDB, "o+'" },  // o horn acute
        { 0x00EA, "e^"  },  // e circumflex
        { 0x1EC7, "e^." },  // e circumflex dot below
        { 0x1EE5, "u."  },  // u dot below
        { 0x01B0, "u+"  },  // u horn
        { 0x0111, "dd"  },  // d bar
        { 0x0110, "DD"  },  // D bar
        { 0x1EF5, "y."  },  // y dot below
        { 0x1EF7, "y?"  },  // y hook above
        { 0x1EF3, "y`"  },  // y grave
        { 0x1EF9, "y~"  },  // y tilde
    };

    for(const Golden& golden : goldens)
    {
        std::vector< char8_t > units;
        const bool encoded = codepage_harness::EncodeCodePoint(page, golden.codePoint, units);
        qor_pp_assert_that(encoded).isTrue();

        std::string sequence;
        for(const char8_t unit : units)
        {
            sequence += static_cast< char >(unit);
        }
        qor_pp_assert_that(sequence == golden.sequence).isTrue();

        std::vector< char8_t > bytes;
        for(const char* c = golden.sequence; *c != '\0'; ++c)
        {
            bytes.push_back(static_cast< char8_t >(*c));
        }
        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, bytes, consumed);
        qor_pp_assert_that(decoded.Value() == golden.codePoint).isTrue();
        qor_pp_assert_that(consumed == bytes.size()).isTrue();
    }
}

qor_pp_test_case(viqrCodePageDomainRoundTripsBothDirections)
{
    VIQRCodePage page;

    for(const auto& entry : qor::tables::viqrSequences)
    {
        std::vector< char8_t > units;
        const bool encoded = codepage_harness::EncodeCodePoint(page, entry.codePoint, units);
        qor_pp_assert_that(encoded).isTrue();
        qor_pp_assert_that(units.size() == entry.length).isTrue();

        for(uint8_t i = 0; i < entry.length; ++i)
        {
            qor_pp_assert_that(static_cast< uint32_t >(units[i]) == entry.sequence[i]).isTrue();
        }

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == entry.codePoint).isTrue();
        qor_pp_assert_that(consumed == units.size()).isTrue();
    }
}

qor_pp_test_case(viqrCodePageEncodeRejectsUnmappedCodePoints)
{
    VIQRCodePage page;
    std::vector< char8_t > units;

    const bool unmappedLow = codepage_harness::EncodeCodePoint(page, 0x0100, units);
    qor_pp_assert_that(unmappedLow == false).isTrue();

    const bool unmappedHigh = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(unmappedHigh == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(viqrCodePageEncodeRequiresEnoughSpaceForWholeSequence)
{
    VIQRCodePage page;

    char8_t buffer[4] = {};
    char8_t* space = buffer;
    size_t available = 1;

    // U+00E1 encodes to the two-unit sequence "a'"; one unit is not enough.
    const bool ok = page.Encode(CodePoint(0x00E1), space, available);
    qor_pp_assert_that(ok == false).isTrue();
    qor_pp_assert_that(available == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(space[0]) == 0).isTrue();
}

qor_pp_test_case(viqrCodePageDecodeNonBaseByteReturnsSentinelAndConsumesOne)
{
    VIQRCodePage page;

    const char8_t bytes[] = { static_cast< char8_t >('b'), static_cast< char8_t >('c') };
    const char8_t* chars = bytes;
    size_t available = 2;

    const CodePoint first = page.Decode(chars, available);
    qor_pp_assert_that(first.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(available == 1).isTrue();

    const CodePoint second = page.Decode(chars, available);
    qor_pp_assert_that(second.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(viqrCodePageDecodeBaseLetterAloneDecodesToItself)
{
    VIQRCodePage page;

    const char8_t bytes[] = { static_cast< char8_t >('a') };
    const char8_t* chars = bytes;
    size_t available = 1;

    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == 0x0061).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(viqrCodePageDecodeReturnsSentinelWithNoInput)
{
    VIQRCodePage page;

    const char8_t* chars = nullptr;
    size_t available = 0;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}