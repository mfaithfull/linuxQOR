// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/utf16le.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(utf16LERegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char16_t>(
        Mib::UTF16LE, "UTF-16LE", "UTF-16LE",
        std::vector< std::string >{ "csUTF16LE" })).isTrue();
}

qor_pp_test_case(utf16LERoundTripsBmpAndSupplementaryCodePoints)
{
    UTF16LECodePage page;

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

qor_pp_test_case(utf16LEMatchesRFC2781LittleEndianGolden)
{
    // RFC 2781 section 5: the phrase "*=Ra" with Ra at U+12345, serialised
    // little-endian without a BOM: 08 D8 45 DF 3D 00 52 00 61 00.
    UTF16LECodePage page;

    std::vector< char16_t > units;
    std::vector< char16_t > sequence;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x12345, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xD808).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xDF45).isTrue();
    sequence.insert(sequence.end(), units.begin(), units.end());

    const uint32_t tail[] = { 0x003D, 0x0052, 0x0061 };
    for(const uint32_t cp : tail)
    {
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp, units)).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        sequence.insert(sequence.end(), units.begin(), units.end());
    }

    std::vector< uint8_t > bytes;
    for(const char16_t unit : sequence)
    {
        bytes.push_back(static_cast< uint8_t >(unit & 0xFF));
        bytes.push_back(static_cast< uint8_t >((unit >> 8) & 0xFF));
    }

    const uint8_t golden[] = { 0x08, 0xD8, 0x45, 0xDF, 0x3D, 0x00, 0x52, 0x00, 0x61, 0x00 };
    qor_pp_assert_that(bytes.size() == sizeof(golden)).isTrue();
    for(size_t i = 0; i < bytes.size(); ++i)
    {
        qor_pp_assert_that(bytes[i] == golden[i]).isTrue();
    }
}

qor_pp_test_case(utf16LEReplacesLoneSurrogates)
{
    UTF16LECodePage page;

    const char16_t loneHigh[1] = { static_cast< char16_t >(0xD800) };
    const char16_t* chars = loneHigh;
    size_t available = 1;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(chars - loneHigh == 1).isTrue();
    qor_pp_assert_that(available == 0).isTrue();

    const char16_t loneLow[1] = { static_cast< char16_t >(0xDC00) };
    chars = loneLow;
    available = 1;
    const CodePoint cpLow = page.Decode(chars, available);
    qor_pp_assert_that(cpLow.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(chars - loneLow == 1).isTrue();

    const char16_t truncatedPair[1] = { static_cast< char16_t >(0xD808) };
    chars = truncatedPair;
    available = 1;
    const CodePoint cpTruncated = page.Decode(chars, available);
    qor_pp_assert_that(cpTruncated.Value() == 0xFFFD).isTrue();
    qor_pp_assert_that(chars - truncatedPair == 1).isTrue();
}

qor_pp_test_case(utf16LEEncodeReplacesOutOfRangeAndSurrogateCodePoints)
{
    // UTF-16 family behaviour (utf16.cpp): out-of-range and bare surrogate
    // code points encode as the replacement character, not as a failure.
    UTF16LECodePage page;

    std::vector< char16_t > units;
    const bool okHigh = codepage_harness::EncodeCodePoint(page, 0x110000, units);
    qor_pp_assert_that(okHigh == true).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xFFFD).isTrue();

    units.clear();
    const bool okSurrogate = codepage_harness::EncodeCodePoint(page, 0xD800, units);
    qor_pp_assert_that(okSurrogate == true).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xFFFD).isTrue();
}