// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/shiftjis.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
}

qor_pp_test_case(shiftjisRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::ShiftJIS, "Shift_JIS", "Shift_JIS",
        std::vector< std::string >{ "MS_Kanji", "csShiftJIS" })).isTrue();
}

qor_pp_test_case(shiftjisRoundTripsMappedSingleByteDomain)
{
    // Single-byte domain: 0x20-0x7E (ASCII, with the source's 0x5C -> U+00A5
    // YEN SIGN and 0x7E -> U+203E OVERLINE) and 0xA1-0xDF half-width
    // katakana. Every mapped byte decodes to a code point that re-encodes to
    // the same byte; unmapped bytes (C0 controls, 0x7F, 0x80, 0xA0, 0xFD-0xFF)
    // return the sentinel consuming one unit.
    ShiftJISCodePage page;

    for(uint32_t b = 0; b < 0x100; ++b)
    {
        const bool mapped = (b >= 0x20 && b <= 0x7E) || (b >= 0xA1 && b <= 0xDF);

        const char8_t unit[1] = { static_cast< char8_t >(b) };
        const char8_t* chars = unit;
        size_t available = 1;

        const CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(chars - unit == 1).isTrue();

        if(!mapped)
        {
            qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
            continue;
        }

        std::vector< char8_t > units;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();
    }

    // Source-specific single-byte goldens: yen sign and overline.
    const char8_t yen[1] = { static_cast< char8_t >(0x5C) };
    const char8_t* chars = yen;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x00A5).isTrue();

    const char8_t overline[1] = { static_cast< char8_t >(0x7E) };
    chars = overline;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x203E).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00A5, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x5C).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x203E, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x7E).isTrue();
}

qor_pp_test_case(shiftjisRoundTripsFullTwoByteDomain)
{
    // Scan every lead/trail pair the documented ranges cover (leads
    // 0x81-0x9F / 0xE0-0xFC, trails 0x40-0x7E / 0x80-0xFC, 0x7F never a
    // trail); each mapped sequence must decode to a code point that
    // re-encodes to the same pair. The source table is injective, so the
    // mapped count is exact.
    ShiftJISCodePage page;

    uint32_t mappedCount = 0;

    for(uint32_t lead = 0x81; lead <= 0xFC; ++lead)
    {
        if(lead >= 0xA0 && lead <= 0xDF)
        {
            continue;   // not a two-byte lead (0xA1-0xDF are single-byte katakana)
        }

        for(uint32_t trail = 0x40; trail <= 0xFC; ++trail)
        {
            if(trail == 0x7F)
            {
                continue;
            }

            const char8_t pair[2] = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };
            const char8_t* chars = pair;
            size_t available = 2;

            const CodePoint cp = page.Decode(chars, available);

            if(cp.Value() == Sentinel)
            {
                continue;   // unmapped position inside the lead/trail grid
            }

            qor_pp_assert_that(chars - pair == 2).isTrue();
            ++mappedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();
            qor_pp_assert_that(units.size() == 2).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == lead).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[1]) == trail).isTrue();
        }
    }

    qor_pp_assert_that(mappedCount == 6879).isTrue();
}

qor_pp_test_case(shiftjisMatchesUnicodeTableGoldens)
{
    // Goldens taken from the source table's named rows (SHIFTJIS.TXT v2.0):
    // U+3000 IDEOGRAPHIC SPACE at 0x8140, U+6CB3 at 0x89CD, U+FF71
    // HALFWIDTH KATAKANA LETTER A at 0xB1, and the documented DBCS quirk
    // where trail bytes 0x5C and 0x7E are valid (the lead disambiguates):
    // 0x81 0x5C -> U+2015 HORIZONTAL BAR, 0x81 0x7E -> U+00D7
    // MULTIPLICATION SIGN.
    ShiftJISCodePage page;

    const char8_t ideographicSpace[2] = { 0x81, 0x40 };
    const char8_t* chars = ideographicSpace;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();
    qor_pp_assert_that(chars - ideographicSpace == 2).isTrue();

    const char8_t river[2] = { 0x89, 0xCD };
    chars = river;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x6CB3).isTrue();

    const char8_t katakanaA[1] = { static_cast< char8_t >(0xB1) };
    chars = katakanaA;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFF71).isTrue();

    const char8_t backslashTrail[2] = { 0x81, 0x5C };
    chars = backslashTrail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x2015).isTrue();

    const char8_t tildeTrail[2] = { 0x81, 0x7E };
    chars = tildeTrail;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x00D7).isTrue();

    // U+005C REVERSE SOLIDUS sits at 0x815F in the source table (the ASCII
    // backslash byte 0x5C alone decodes to U+00A5 YEN SIGN).
    const char8_t solidus[2] = { 0x81, 0x5F };
    chars = solidus;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x005C).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x40).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x6CB3, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x89).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xCD).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF71, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x005C, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x5F).isTrue();
}

qor_pp_test_case(shiftjisReturnsSentinelOnTruncatedAndInvalidInput)
{
    ShiftJISCodePage page;

    // Truncated two-byte sequence: lead with nothing after it.
    const char8_t loneLead[1] = { static_cast< char8_t >(0x81) };
    const char8_t* chars = loneLead;
    size_t available = 1;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneLead == 1).isTrue();

    // Invalid lead 0x80.
    const char8_t lead80[1] = { static_cast< char8_t >(0x80) };
    chars = lead80;
    available = 1;
    const CodePoint cp80 = page.Decode(chars, available);
    qor_pp_assert_that(cp80.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead80 == 1).isTrue();

    // Invalid lead 0xA0 (between the katakana block and the lead ranges).
    const char8_t leadA0[1] = { static_cast< char8_t >(0xA0) };
    chars = leadA0;
    available = 1;
    const CodePoint cpA0 = page.Decode(chars, available);
    qor_pp_assert_that(cpA0.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadA0 == 1).isTrue();

    // Invalid lead 0xFD (above the documented lead range).
    const char8_t leadFD[1] = { static_cast< char8_t >(0xFD) };
    chars = leadFD;
    available = 1;
    const CodePoint cpFD = page.Decode(chars, available);
    qor_pp_assert_that(cpFD.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadFD == 1).isTrue();

    // Trail below the trail range (0x21 < 0x40): resynchronise at the trail.
    const char8_t lowTrail[2] = { static_cast< char8_t >(0x81), static_cast< char8_t >(0x21) };
    chars = lowTrail;
    available = 2;
    const CodePoint cpLowTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpLowTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

    // Trail 0x7F: never a trail byte in Shift-JIS.
    const char8_t trail7F[2] = { static_cast< char8_t >(0x81), static_cast< char8_t >(0x7F) };
    chars = trail7F;
    available = 2;
    const CodePoint cp7F = page.Decode(chars, available);
    qor_pp_assert_that(cp7F.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trail7F == 1).isTrue();

    // Valid lead and trail but an unmapped position (lead 0xEB carries no
    // entries in the source table): resynchronise at the trail byte.
    const char8_t hole[2] = { static_cast< char8_t >(0xEB), static_cast< char8_t >(0x40) };
    chars = hole;
    available = 2;
    const CodePoint cpHole = page.Decode(chars, available);
    qor_pp_assert_that(cpHole.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - hole == 1).isTrue();

    // Unmapped single byte (C0 control 0x09).
    const char8_t control[1] = { static_cast< char8_t >(0x09) };
    chars = control;
    available = 1;
    const CodePoint cpControl = page.Decode(chars, available);
    qor_pp_assert_that(cpControl.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - control == 1).isTrue();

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

qor_pp_test_case(shiftjisEncodeRejectsUnmappedCodePoints)
{
    ShiftJISCodePage page;

    std::vector< char8_t > units;

    // C0 control: unmapped in the source table.
    const bool control = codepage_harness::EncodeCodePoint(page, 0x0009, units);
    qor_pp_assert_that(control == false).isTrue();

    // ASCII tilde: the source maps the byte 0x7E to U+203E instead, so
    // U+007E has no encoding. (U+005C IS mapped - the source puts it at
    // 0x815F - so it is asserted in the goldens test, not here.)
    const bool tilde = codepage_harness::EncodeCodePoint(page, 0x007E, units);
    qor_pp_assert_that(tilde == false).isTrue();

    // Latin-1 supplement gap: 0xA1-0xDF are katakana, not U+00A0-U+00FF.
    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    // Fullwidth forms absent from this table (U+FF3C, U+FF5E).
    const bool fullwidthSolidus = codepage_harness::EncodeCodePoint(page, 0xFF3C, units);
    qor_pp_assert_that(fullwidthSolidus == false).isTrue();

    const bool fullwidthTilde = codepage_harness::EncodeCodePoint(page, 0xFF5E, units);
    qor_pp_assert_that(fullwidthTilde == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(shiftjisEncodeNeedsTwoUnitsForDoubleByteCodePoint)
{
    ShiftJISCodePage page;

    char8_t buffer[2] = {};
    char8_t* space = buffer;
    size_t available = 1;

    const bool tooSmall = page.Encode(CodePoint(0x3000), space, available);
    qor_pp_assert_that(tooSmall == false).isTrue();
    qor_pp_assert_that(available == 1).isTrue();
    qor_pp_assert_that(space == buffer).isTrue();

    available = 2;
    const bool fits = page.Encode(CodePoint(0x3000), space, available);
    qor_pp_assert_that(fits == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0x40).isTrue();
}
