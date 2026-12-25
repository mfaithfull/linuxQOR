// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/eucfixwidjapanese.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
}

qor_pp_test_case(eucfixwidJapaneseRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::EUCFixWidJapanese, "Extended_UNIX_Code_Fixed_Width_for_Japanese", "Extended_UNIX_Code_Fixed_Width_for_Japanese",
        std::vector< std::string >{ "csEUCFixWidJapanese" })).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseRoundTripsAsciiDomain)
{
    // ASCII (US-ASCII per the registry byte definition) is 0x00 + the plain
    // byte 0x20-0x7E. There is NO JIS X 0201 roman substitution, so 0x5C stays
    // U+005C REVERSE SOLIDUS (not U+00A5 YEN SIGN) and 0x7E stays U+007E TILDE
    // (not U+203E OVERLINE). Code points below 0x20 are outside the ASCII trail
    // range and are not encodable (asserted in the reject test).
    EUCFixWidJapaneseCodePage page;

    for(uint32_t b = 0x20; b <= 0x7E; ++b)
    {
        const char8_t pair[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(b) };
        const char8_t* chars = pair;
        size_t available = 2;

        const CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(cp.Value() == b).isTrue();
        qor_pp_assert_that(chars - pair == 2).isTrue();

        std::vector< char8_t > units;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, b, units)).isTrue();
        qor_pp_assert_that(units.size() == 2).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[1]) == b).isTrue();
    }

    // Goldens: plain ASCII, no yen-sign/overline substitution.
    const char8_t solidus[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0x5C) };
    const char8_t* chars = solidus;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x005C).isTrue();

    const char8_t tilde[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0x7E) };
    chars = tilde;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x007E).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseRoundTripsHalfwidthKatakanaDomain)
{
    // Half-width katakana / punctuation (JIS X 0201) U+FF61-U+FF9F encode as
    // 0x00 + the raw JIS X 0201 byte 0xA1-0xDF; decode is the inverse. The
    // registry's coarse trail range is A0-FF, but the mapping source defines
    // only the contiguous block 0xA1-0xDF, so bytes 0xA0 and 0xE0-0xFF are
    // narrowed out (sentinel) - asserted in the invalid-input test. The block
    // is contiguous, so the byte is code point - 0xFEC0.
    EUCFixWidJapaneseCodePage page;

    for(uint32_t cp = 0xFF61; cp <= 0xFF9F; ++cp)
    {
        std::vector< char8_t > units;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp, units)).isTrue();
        qor_pp_assert_that(units.size() == 2).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[1]) == cp - 0xFEC0).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == 2).isTrue();
    }

    // Golden: ｶ (U+FF76, JIS X 0201 katakana byte 0xB6) -> 0x00 0xB6.
    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF76, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xB6).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseRoundTripsFullJis0208Domain)
{
    // Scan every lead/trail pair the fixed-width framing covers for JIS X 0208
    // (lead 0xA0-0xFF, trail 0xA0-0xFF; coordinate = (lead-0x80)<<8 |
    // (trail-0x80)). Each mapped sequence decodes to a code point that
    // re-encodes and re-decodes to the same code point. Decode->Encode is
    // byte-exact where the map is injective (code point >= 0x80); the single
    // exception is coordinate 0x2140, which the source maps to U+005C
    // REVERSE SOLIDUS - an ASCII code point that the ASCII domain shadows, so
    // Encode emits the 2-byte ASCII form 0x00 0x5C, not the JIS sequence
    // (the first-match asymmetry the plan §8 asserts rather than round-trips).
    EUCFixWidJapaneseCodePage page;

    uint32_t decodedCount = 0;
    uint32_t byteExactCount = 0;

    for(uint32_t lead = 0xA0; lead <= 0xFF; ++lead)
    {
        for(uint32_t trail = 0xA0; trail <= 0xFF; ++trail)
        {
            const char8_t pair[2] = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };
            const char8_t* chars = pair;
            size_t available = 2;

            const CodePoint cp = page.Decode(chars, available);

            if(cp.Value() == Sentinel)
            {
                continue;   // unmapped position in the JIS X 0208 grid
            }

            qor_pp_assert_that(chars - pair == 2).isTrue();
            ++decodedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();

            size_t consumed = 0;
            const CodePoint redecoded = codepage_harness::DecodeUnits(page, units, consumed);
            qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();

            if(cp.Value() >= 0x80)
            {
                qor_pp_assert_that(units.size() == 2).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == lead).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[1]) == trail).isTrue();
                ++byteExactCount;
            }
            else
            {
                // Coordinate 0x2140 -> U+005C: shadowed by the ASCII domain.
                qor_pp_assert_that(units.size() == 2).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[1]) == cp.Value()).isTrue();
            }
        }
    }

    qor_pp_assert_that(decodedCount == 6879).isTrue();
    qor_pp_assert_that(byteExactCount == 6878).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseRoundTripsFullJis0212Domain)
{
    // Scan every lead/trail pair the fixed-width framing covers for JIS X 0212
    // (lead 0xA0-0xFF, trail 0x21-0x7E; coordinate = (lead-0x80)<<8 | trail,
    // the trail byte used raw). Each mapped sequence decodes to a code point
    // that re-encodes and re-decodes to the same code point. Decode->Encode is
    // byte-exact where the map is injective (code point >= 0x80); the single
    // exception is coordinate 0x2237, which the source maps to U+007E TILDE -
    // an ASCII code point that the ASCII domain shadows, so Encode emits the
    // 2-byte ASCII form 0x00 0x7E, not the JIS sequence (the first-match
    // asymmetry the plan §8 asserts rather than round-trips).
    EUCFixWidJapaneseCodePage page;

    uint32_t decodedCount = 0;
    uint32_t byteExactCount = 0;

    for(uint32_t lead = 0xA0; lead <= 0xFF; ++lead)
    {
        for(uint32_t trail = 0x21; trail <= 0x7E; ++trail)
        {
            const char8_t pair[2] = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };
            const char8_t* chars = pair;
            size_t available = 2;

            const CodePoint cp = page.Decode(chars, available);

            if(cp.Value() == Sentinel)
            {
                continue;   // unmapped position in the JIS X 0212 grid
            }

            qor_pp_assert_that(chars - pair == 2).isTrue();
            ++decodedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();

            size_t consumed = 0;
            const CodePoint redecoded = codepage_harness::DecodeUnits(page, units, consumed);
            qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();

            if(cp.Value() >= 0x80)
            {
                qor_pp_assert_that(units.size() == 2).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == lead).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[1]) == trail).isTrue();
                ++byteExactCount;
            }
            else
            {
                // Coordinate 0x2237 -> U+007E: shadowed by the ASCII domain.
                qor_pp_assert_that(units.size() == 2).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[1]) == cp.Value()).isTrue();
            }
        }
    }

    qor_pp_assert_that(decodedCount == 6067).isTrue();
    qor_pp_assert_that(byteExactCount == 6066).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseMatchesUnicodeTableGoldens)
{
    // Goldens from the sources of truth:
    // - 河 U+6CB3 (JIS X 0208 coordinate 0x324F) -> coordinate + 0x8080 = 0xB2 0xCF.
    // - ｶ U+FF76 (JIS X 0201 katakana byte 0xB6) -> 0x00 0xB6.
    // - U+4E02 (JIS X 0212 coordinate 0x3021) -> coord_hi + 0x80 = 0xB0,
    //   coord_lo raw = 0x21, i.e. 0xB0 0x21 (the X0212 sub-framing pinned by
    //   the plan §10 open item).
    // - 'A' U+0041 -> 0x00 0x41 (plain ASCII).
    EUCFixWidJapaneseCodePage page;

    const char8_t river[2] = { static_cast< char8_t >(0xB2), static_cast< char8_t >(0xCF) };
    const char8_t* chars = river;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x6CB3).isTrue();
    qor_pp_assert_that(chars - river == 2).isTrue();

    const char8_t ka[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0xB6) };
    chars = ka;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFF76).isTrue();
    qor_pp_assert_that(chars - ka == 2).isTrue();

    const char8_t cjk[2] = { static_cast< char8_t >(0xB0), static_cast< char8_t >(0x21) };
    chars = cjk;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x4E02).isTrue();
    qor_pp_assert_that(chars - cjk == 2).isTrue();

    const char8_t letterA[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0x41) };
    chars = letterA;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x0041).isTrue();
    qor_pp_assert_that(chars - letterA == 2).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x6CB3, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xCF).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF76, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xB6).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x4E02, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x21).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x00).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x41).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseReturnsSentinelOnTruncatedAndInvalidInput)
{
    EUCFixWidJapaneseCodePage page;

    // Invalid leads: 0x01-0x1F (above the 0x00 ASCII/kana lead) and 0x80-0x9F
    // (below the 0xA0-0xFF JIS lead range).
    const char8_t lead01[1] = { static_cast< char8_t >(0x01) };
    const char8_t* chars = lead01;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead01 == 1).isTrue();

    const char8_t lead1F[1] = { static_cast< char8_t >(0x1F) };
    chars = lead1F;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead1F == 1).isTrue();

    const char8_t lead80[1] = { static_cast< char8_t >(0x80) };
    chars = lead80;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead80 == 1).isTrue();

    const char8_t lead9F[1] = { static_cast< char8_t >(0x9F) };
    chars = lead9F;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead9F == 1).isTrue();

    // Truncated two-byte sequence: lead with nothing after it.
    const char8_t loneZero[1] = { static_cast< char8_t >(0x00) };
    chars = loneZero;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneZero == 1).isTrue();

    const char8_t loneB2[1] = { static_cast< char8_t >(0xB2) };
    chars = loneB2;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneB2 == 1).isTrue();

    // Lead 0x00 trail outside both ranges: 0x1F < 0x20 and 0x80 in the gap.
    const char8_t zeroLowTrail[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0x1F) };
    chars = zeroLowTrail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - zeroLowTrail == 1).isTrue();

    const char8_t zeroGapTrail[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0x80) };
    chars = zeroGapTrail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - zeroGapTrail == 1).isTrue();

    // Lead 0x00 trail 0xA0 / 0xE0: the registry's coarse A0-FF katakana range
    // is narrowed by the mapping source to the contiguous block 0xA1-0xDF, so
    // these bytes are outside the mapped block and resynchronise.
    const char8_t zeroA0Trail[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0xA0) };
    chars = zeroA0Trail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - zeroA0Trail == 1).isTrue();

    const char8_t zeroE0Trail[2] = { static_cast< char8_t >(0x00), static_cast< char8_t >(0xE0) };
    chars = zeroE0Trail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - zeroE0Trail == 1).isTrue();

    // Lead 0xA0-0xFF trail outside both X0212 (0x21-0x7E) and X0208 (0xA0-0xFF)
    // ranges: 0x20 and 0x7F.
    const char8_t lowTrail[2] = { static_cast< char8_t >(0xB2), static_cast< char8_t >(0x20) };
    chars = lowTrail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

    const char8_t highTrail[2] = { static_cast< char8_t >(0xB2), static_cast< char8_t >(0x7F) };
    chars = highTrail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - highTrail == 1).isTrue();

    // Unmapped position inside the JIS X 0208 grid (coordinate 0x2245 is not
    // mapped): resynchronise at the trail byte.
    const char8_t hole0208[2] = { static_cast< char8_t >(0xA2), static_cast< char8_t >(0xC5) };
    chars = hole0208;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - hole0208 == 1).isTrue();

    // Unmapped position inside the JIS X 0212 grid (coordinate 0x223a is not
    // mapped): resynchronise at the trail byte.
    const char8_t hole0212[2] = { static_cast< char8_t >(0xA2), static_cast< char8_t >(0x3A) };
    chars = hole0212;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - hole0212 == 1).isTrue();

    // No input: sentinel, available unchanged.
    chars = nullptr;
    available = 0;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(available == 0).isTrue();

    const char8_t nothing[1] = {};
    chars = nothing;
    available = 0;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseEncodeRejectsUnmappedCodePoints)
{
    EUCFixWidJapaneseCodePage page;

    std::vector< char8_t > units;

    // Code points below the ASCII trail range 0x20: the registry defines the
    // ASCII 2nd byte as 20-7E, so U+0000-U+001F (including TAB) are not
    // encodable - unlike EUC-JP, where plain ASCII 0x00-0x7F is one byte.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0000, units) == false).isTrue();
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0009, units) == false).isTrue();
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x001F, units) == false).isTrue();

    // C1 control: unmapped.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0080, units) == false).isTrue();

    // Latin-1 supplement: unmapped (not in any code set here).
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00A0, units) == false).isTrue();

    // U+00A5 YEN SIGN: unmapped - this codec keeps 0x5C as U+005C (no JIS
    // X 0201 roman substitution), so the yen sign has no encoding.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00A5, units) == false).isTrue();

    // U+203E OVERLINE: unmapped - keeps 0x7E as U+007E.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x203E, units) == false).isTrue();

    // Just outside the half-width katakana block.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF60, units) == false).isTrue();
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFFA0, units) == false).isTrue();

    // Fullwidth forms absent from the JIS tables used here.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF3C, units) == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(eucfixwidJapaneseEncodeNeedsTwoUnits)
{
    EUCFixWidJapaneseCodePage page;

    // Every output of this codec is exactly two bytes (fixed-width framing).
    char8_t buffer[2] = {};
    char8_t* space = buffer;
    size_t available = 1;

    const bool tooSmall = page.Encode(CodePoint(0x6CB3), space, available);
    qor_pp_assert_that(tooSmall == false).isTrue();
    qor_pp_assert_that(available == 1).isTrue();
    qor_pp_assert_that(space == buffer).isTrue();

    available = 2;
    const bool fits = page.Encode(CodePoint(0x6CB3), space, available);
    qor_pp_assert_that(fits == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0xB2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0xCF).isTrue();

    // ASCII also needs two units (0x00 + byte).
    char8_t asciiBuffer[2] = {};
    char8_t* asciiSpace = asciiBuffer;
    size_t asciiAvailable = 1;
    qor_pp_assert_that(page.Encode(CodePoint(0x0041), asciiSpace, asciiAvailable) == false).isTrue();
    qor_pp_assert_that(asciiAvailable == 1).isTrue();

    asciiAvailable = 2;
    qor_pp_assert_that(page.Encode(CodePoint(0x0041), asciiSpace, asciiAvailable) == true).isTrue();
    qor_pp_assert_that(asciiAvailable == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(asciiBuffer[0]) == 0x00).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(asciiBuffer[1]) == 0x41).isTrue();
}