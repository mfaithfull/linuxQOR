// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/eucjp.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
}

qor_pp_test_case(eucjpRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::EUCPkdFmtJapanese, "EUC-JP", "EUC-JP",
        std::vector< std::string >{ "csEUCPkdFmtJapanese" })).isTrue();
}

qor_pp_test_case(eucjpRoundTripsAsciiDomain)
{
    // ASCII (JIS X 0201 roman) is plain 0x00-0x7F: there is NO JIS X 0201
    // roman substitution, so 0x5C stays U+005C REVERSE SOLIDUS (not U+00A5
    // YEN SIGN) and 0x7E stays U+007E TILDE (not U+203E OVERLINE). Every
    // byte decodes to the code point with the same value and re-encodes to
    // the same byte.
    EUCJPCodePage page;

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

    // Goldens: plain ASCII, no yen-sign/overline substitution.
    const char8_t solidus[1] = { static_cast< char8_t >(0x5C) };
    const char8_t* chars = solidus;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x005C).isTrue();

    const char8_t tilde[1] = { static_cast< char8_t >(0x7E) };
    chars = tilde;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x007E).isTrue();
}

qor_pp_test_case(eucjpRoundTripsFullJis0208Domain)
{
    // Scan every lead/trail pair the EUC framing covers (lead 0xA1-0xFE,
    // trail 0xA1-0xFE). Each mapped sequence decodes to a code point that
    // re-encodes and re-decodes to the same code point. Decode->Encode is
    // byte-exact where the map is injective (code point >= 0x80); the single
    // exception is coordinate 0x2140, which the source maps to U+005C
    // REVERSE SOLIDUS - an ASCII code point that the ASCII domain shadows, so
    // Encode emits the 1-byte ASCII form, not the 2-byte JIS sequence (the
    // first-match asymmetry the plan §8 asserts rather than round-trips).
    EUCJPCodePage page;

    uint32_t decodedCount = 0;
    uint32_t byteExactCount = 0;

    for(uint32_t lead = 0xA1; lead <= 0xFE; ++lead)
    {
        for(uint32_t trail = 0xA1; trail <= 0xFE; ++trail)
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
                qor_pp_assert_that(units.size() == 1).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == cp.Value()).isTrue();
            }
        }
    }

    qor_pp_assert_that(decodedCount == 6879).isTrue();
    qor_pp_assert_that(byteExactCount == 6878).isTrue();
}

qor_pp_test_case(eucjpRoundTripsHalfwidthKatakanaDomain)
{
    // Half-width katakana / punctuation (JIS X 0201) U+FF61-U+FF9F encode as
    // 0x8E (SS2) + the raw JIS X 0201 byte 0xA1-0xDF; decode is the inverse.
    // The block is contiguous, so the byte is code point - 0xFEC0.
    EUCJPCodePage page;

    for(uint32_t cp = 0xFF61; cp <= 0xFF9F; ++cp)
    {
        std::vector< char8_t > units;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp, units)).isTrue();
        qor_pp_assert_that(units.size() == 2).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x8E).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[1]) == cp - 0xFEC0).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == 2).isTrue();
    }

    // Golden: ｶ (U+FF76, JIS X 0201 katakana byte 0xB6) -> 0x8E 0xB6.
    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF76, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x8E).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xB6).isTrue();
}

qor_pp_test_case(eucjpRoundTripsFullJis0212Domain)
{
    // Scan every SS3 (0x8F) three-byte sequence the EUC framing covers
    // (0x8F + 0xA1-0xFE + 0xA1-0xFE). Each mapped sequence decodes to a code
    // point that re-encodes and re-decodes to the same code point.
    // Decode->Encode is byte-exact where the map is injective (code point
    // >= 0x80); the single exception is coordinate 0x2237, which the source
    // maps to U+007E TILDE - an ASCII code point that the ASCII domain
    // shadows, so Encode emits the 1-byte ASCII form, not the 3-byte SS3
    // sequence (the first-match asymmetry the plan §8 asserts rather than
    // round-trips).
    EUCJPCodePage page;

    uint32_t decodedCount = 0;
    uint32_t byteExactCount = 0;

    for(uint32_t b1 = 0xA1; b1 <= 0xFE; ++b1)
    {
        for(uint32_t b2 = 0xA1; b2 <= 0xFE; ++b2)
        {
            const char8_t triple[3] = { static_cast< char8_t >(0x8F), static_cast< char8_t >(b1), static_cast< char8_t >(b2) };
            const char8_t* chars = triple;
            size_t available = 3;

            const CodePoint cp = page.Decode(chars, available);

            if(cp.Value() == Sentinel)
            {
                continue;   // unmapped position in the JIS X 0212 grid
            }

            qor_pp_assert_that(chars - triple == 3).isTrue();
            ++decodedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();

            size_t consumed = 0;
            const CodePoint redecoded = codepage_harness::DecodeUnits(page, units, consumed);
            qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();

            if(cp.Value() >= 0x80)
            {
                qor_pp_assert_that(units.size() == 3).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x8F).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[1]) == b1).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[2]) == b2).isTrue();
                ++byteExactCount;
            }
            else
            {
                // Coordinate 0x2237 -> U+007E: shadowed by the ASCII domain.
                qor_pp_assert_that(units.size() == 1).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == cp.Value()).isTrue();
            }
        }
    }

    qor_pp_assert_that(decodedCount == 6067).isTrue();
    qor_pp_assert_that(byteExactCount == 6066).isTrue();
}

qor_pp_test_case(eucjpMatchesUnicodeTableGoldens)
{
    // Goldens from the sources of truth:
    // - 河 U+6CB3 (JIS X 0208 coordinate 0x324F) -> EUC 0xB2 0xCF.
    // - ｶ U+FF76 (JIS X 0201 katakana byte 0xB6) -> 0x8E 0xB6.
    // - U+4E02 (JIS X 0212 coordinate 0x3021) -> 0x8F 0xB0 0xA1.
    EUCJPCodePage page;

    const char8_t river[2] = { static_cast< char8_t >(0xB2), static_cast< char8_t >(0xCF) };
    const char8_t* chars = river;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x6CB3).isTrue();
    qor_pp_assert_that(chars - river == 2).isTrue();

    const char8_t ka[2] = { static_cast< char8_t >(0x8E), static_cast< char8_t >(0xB6) };
    chars = ka;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFF76).isTrue();
    qor_pp_assert_that(chars - ka == 2).isTrue();

    const char8_t cjk[3] = { static_cast< char8_t >(0x8F), static_cast< char8_t >(0xB0), static_cast< char8_t >(0xA1) };
    chars = cjk;
    available = 3;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x4E02).isTrue();
    qor_pp_assert_that(chars - cjk == 3).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x6CB3, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xCF).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF76, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x8E).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xB6).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x4E02, units)).isTrue();
    qor_pp_assert_that(units.size() == 3).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x8F).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[2]) == 0xA1).isTrue();
}

qor_pp_test_case(eucjpReturnsSentinelOnTruncatedAndInvalidInput)
{
    EUCJPCodePage page;

    // Invalid lead 0x80 (between ASCII and the SS2/SS3 prefixes).
    const char8_t lead80[1] = { static_cast< char8_t >(0x80) };
    const char8_t* chars = lead80;
    size_t available = 1;
    const CodePoint cp80 = page.Decode(chars, available);
    qor_pp_assert_that(cp80.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead80 == 1).isTrue();

    // Invalid lead 0x90 (above SS3, below the JIS X 0208 lead range).
    const char8_t lead90[1] = { static_cast< char8_t >(0x90) };
    chars = lead90;
    available = 1;
    const CodePoint cp90 = page.Decode(chars, available);
    qor_pp_assert_that(cp90.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead90 == 1).isTrue();

    // Invalid lead 0xA0 (just below the JIS X 0208 lead range).
    const char8_t leadA0[1] = { static_cast< char8_t >(0xA0) };
    chars = leadA0;
    available = 1;
    const CodePoint cpA0 = page.Decode(chars, available);
    qor_pp_assert_that(cpA0.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadA0 == 1).isTrue();

    // Truncated two-byte JIS X 0208 sequence: lead with nothing after it.
    const char8_t loneLead[1] = { static_cast< char8_t >(0xB2) };
    chars = loneLead;
    available = 1;
    const CodePoint cpLone = page.Decode(chars, available);
    qor_pp_assert_that(cpLone.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneLead == 1).isTrue();

    // Truncated two-byte SS2 sequence: 0x8E with nothing after it.
    const char8_t loneSS2[1] = { static_cast< char8_t >(0x8E) };
    chars = loneSS2;
    available = 1;
    const CodePoint cpSS2 = page.Decode(chars, available);
    qor_pp_assert_that(cpSS2.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneSS2 == 1).isTrue();

    // Truncated three-byte SS3 sequence: 0x8F with only one byte after it.
    const char8_t shortSS3[2] = { static_cast< char8_t >(0x8F), static_cast< char8_t >(0xB0) };
    chars = shortSS3;
    available = 2;
    const CodePoint cpSS3 = page.Decode(chars, available);
    qor_pp_assert_that(cpSS3.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - shortSS3 == 1).isTrue();

    // SS2 trail outside the katakana range (0x20 < 0xA1): resynchronise.
    const char8_t badSS2Trail[2] = { static_cast< char8_t >(0x8E), static_cast< char8_t >(0x20) };
    chars = badSS2Trail;
    available = 2;
    const CodePoint cpBadSS2 = page.Decode(chars, available);
    qor_pp_assert_that(cpBadSS2.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - badSS2Trail == 1).isTrue();

    // JIS X 0208 trail below the trail range (0x20 < 0xA1): resynchronise.
    const char8_t lowTrail[2] = { static_cast< char8_t >(0xB2), static_cast< char8_t >(0x20) };
    chars = lowTrail;
    available = 2;
    const CodePoint cpLowTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpLowTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

    // SS3 first coordinate byte below the trail range (0x20 < 0xA1).
    const char8_t badSS3B1[3] = { static_cast< char8_t >(0x8F), static_cast< char8_t >(0x20), static_cast< char8_t >(0xA1) };
    chars = badSS3B1;
    available = 3;
    const CodePoint cpBadSS3 = page.Decode(chars, available);
    qor_pp_assert_that(cpBadSS3.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - badSS3B1 == 1).isTrue();

    // Unmapped position inside the JIS X 0208 grid (coordinate 0x2245 is not
    // mapped in either JIS table): resynchronise at the trail byte.
    const char8_t hole[2] = { static_cast< char8_t >(0xA2), static_cast< char8_t >(0xC5) };
    chars = hole;
    available = 2;
    const CodePoint cpHole = page.Decode(chars, available);
    qor_pp_assert_that(cpHole.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - hole == 1).isTrue();

    // No input: sentinel, available unchanged.
    chars = nullptr;
    available = 0;
    const CodePoint cpEmpty = page.Decode(chars, available);
    qor_pp_assert_that(cpEmpty.Value() == Sentinel).isTrue();
    qor_pp_assert_that(available == 0).isTrue();

    const char8_t nothing[1] = {};
    chars = nothing;
    available = 0;
    const CodePoint cpZero = page.Decode(chars, available);
    qor_pp_assert_that(cpZero.Value() == Sentinel).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(eucjpEncodeRejectsUnmappedCodePoints)
{
    EUCJPCodePage page;

    std::vector< char8_t > units;

    // C1 control: unmapped (the ASCII domain is 0x00-0x7F only, so U+0080 is
    // not encodable; unlike the Shift_JIS codec, U+0009 IS plain ASCII here).
    const bool c1 = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(c1 == false).isTrue();

    // Latin-1 supplement: unmapped (not in any EUC-JP code set).
    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    // U+00A5 YEN SIGN: unmapped — EUC-JP keeps 0x5C as U+005C (no JIS X 0201
    // roman substitution), so the yen sign has no encoding.
    const bool yen = codepage_harness::EncodeCodePoint(page, 0x00A5, units);
    qor_pp_assert_that(yen == false).isTrue();

    // U+203E OVERLINE: unmapped — EUC-JP keeps 0x7E as U+007E.
    const bool overline = codepage_harness::EncodeCodePoint(page, 0x203E, units);
    qor_pp_assert_that(overline == false).isTrue();

    // Fullwidth forms absent from the JIS tables used here.
    const bool fullwidthSolidus = codepage_harness::EncodeCodePoint(page, 0xFF3C, units);
    qor_pp_assert_that(fullwidthSolidus == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(eucjpEncodeNeedsThreeUnitsForJis0212CodePoint)
{
    EUCJPCodePage page;

    char8_t buffer[3] = {};
    char8_t* space = buffer;
    size_t available = 2;

    const bool tooSmall = page.Encode(CodePoint(0x4E02), space, available);
    qor_pp_assert_that(tooSmall == false).isTrue();
    qor_pp_assert_that(available == 2).isTrue();
    qor_pp_assert_that(space == buffer).isTrue();

    available = 3;
    const bool fits = page.Encode(CodePoint(0x4E02), space, available);
    qor_pp_assert_that(fits == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0x8F).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[2]) == 0xA1).isTrue();
}