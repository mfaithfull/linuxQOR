// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/windows31j.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
}

qor_pp_test_case(windows31jRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::Windows31J, "Windows-31J", "Windows-31J",
        std::vector< std::string >{ "csWindows31J" })).isTrue();
}

qor_pp_test_case(windows31jRoundTripsMappedSingleByteDomain)
{
    // Single-byte domain: 0x01-0x7F (ASCII and C0 controls, with 0x5C ->
    // U+005C REVERSE SOLIDUS and 0x7E -> U+007E TILDE as plain ASCII) and
    // 0xA1-0xDF half-width katakana. Every mapped byte decodes to a code
    // point that re-encodes to the same byte. Byte 0x00 maps to U+0000 in
    // the source, but U+0000 collides with the zero unmapped marker of the
    // Shift_JIS machinery, so it is treated as unmapped (sentinel); the C0
    // 0x80, 0xA0 and 0xFD-0xFF bytes are undefined in the source and also
    // return the sentinel.
    Windows31JCodePage page;

    for(uint32_t b = 0; b < 0x100; ++b)
    {
        const bool mapped = (b >= 0x01 && b <= 0x7F) || (b >= 0xA1 && b <= 0xDF);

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

    // Source-specific single-byte goldens: CP932 maps the ASCII bytes
    // plainly (unlike Shift_JIS, where 0x5C is U+00A5 YEN SIGN and 0x7E is
    // U+203E OVERLINE).
    const char8_t solidus[1] = { static_cast< char8_t >(0x5C) };
    const char8_t* chars = solidus;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x005C).isTrue();

    const char8_t tilde[1] = { static_cast< char8_t >(0x7E) };
    chars = tilde;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x007E).isTrue();

    const char8_t katakanaA[1] = { static_cast< char8_t >(0xB1) };
    chars = katakanaA;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFF71).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x005C, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x5C).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x007E, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x7E).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF71, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB1).isTrue();
}

qor_pp_test_case(windows31jRoundTripsFullTwoByteDomain)
{
    // Scan every lead/trail pair the documented ranges cover (leads
    // 0x81-0x9F / 0xE0-0xFC, trails 0x40-0x7E / 0x80-0xFC, 0x7F never a
    // trail). Each mapped sequence decodes to a code point; because the
    // CP932 source is not injective (396 code points are duplicated between
    // the base area and the NEC/IBM extension areas), Encode returns the
    // first-match byte sequence, so the round-trip is asserted at the
    // code-point level (Decode(Encode(cp)) == cp) rather than byte-exact.
    // The mapped count is exact.
    Windows31JCodePage page;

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

            size_t consumed = 0;
            const CodePoint reparsed = codepage_harness::DecodeUnits(page, units, consumed);
            qor_pp_assert_that(reparsed.Value() == cp.Value()).isTrue();
            qor_pp_assert_that(consumed == 2).isTrue();
        }
    }

    qor_pp_assert_that(mappedCount == 7724).isTrue();
}

qor_pp_test_case(windows31jExtensionRangesBeyondShiftJisRoundTrip)
{
    // The Windows-31J extensions beyond Shift_JIS live in the 0xED-0xEE and
    // 0xFA-0xFC lead ranges. U+7E8A appears at both an 0xED-lead (0xED40)
    // and an 0xFA-lead (0xFA5C); the 0xED-lead is the first match, so Encode
    // emits 0xED40 and the code point round-trips through it. The 0xFA-lead
    // occurrence also decodes to the same code point, proving both extension
    // leads are covered by the table.
    Windows31JCodePage page;

    const char8_t edLead[2] = { static_cast< char8_t >(0xED), static_cast< char8_t >(0x40) };
    const char8_t* chars = edLead;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x7E8A).isTrue();
    qor_pp_assert_that(chars - edLead == 2).isTrue();

    const char8_t faLead[2] = { static_cast< char8_t >(0xFA), static_cast< char8_t >(0x5C) };
    chars = faLead;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x7E8A).isTrue();
    qor_pp_assert_that(chars - faLead == 2).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x7E8A, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xED).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x40).isTrue();

    // A second extension code point reached through a 0xFA-lead decodes and
    // re-encodes to the same code point (U+2170 sits at 0xFA40, duplicated
    // with the 0xEE-lead 0xEEEF, so Encode emits the earlier 0xEEEF).
    const char8_t fa40[2] = { static_cast< char8_t >(0xFA), static_cast< char8_t >(0x40) };
    chars = fa40;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x2170).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x2170, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xEE).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xEF).isTrue();
}

qor_pp_test_case(windows31jMatchesUnicodeTableGoldens)
{
    // Goldens taken from the source table's named rows (CP932.TXT):
    // U+3000 IDEOGRAPHIC SPACE at 0x8140, U+6CB3 (CJK) at 0x89CD, and the
    // DBCS quirk where trail bytes 0x5C and 0x7E are valid (the lead
    // disambiguates): 0x81 0x5C -> U+FF3C FULLWIDTH REVERSE SOLIDUS and
    // 0x81 0x60 -> U+FF5E FULLWIDTH TILDE (both present in CP932, unlike
    // the Shift_JIS table where they are absent).
    Windows31JCodePage page;

    const char8_t ideographicSpace[2] = { 0x81, 0x40 };
    const char8_t* chars = ideographicSpace;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();
    qor_pp_assert_that(chars - ideographicSpace == 2).isTrue();

    const char8_t river[2] = { 0x89, 0xCD };
    chars = river;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x6CB3).isTrue();

    const char8_t fullwidthSolidus[2] = { 0x81, 0x5F };
    chars = fullwidthSolidus;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFF3C).isTrue();

    const char8_t fullwidthTilde[2] = { 0x81, 0x60 };
    chars = fullwidthTilde;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFF5E).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x40).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x6CB3, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x89).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xCD).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF3C, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x5F).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFF5E, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x60).isTrue();
}

qor_pp_test_case(windows31jReturnsSentinelOnTruncatedAndInvalidInput)
{
    Windows31JCodePage page;

    // Truncated two-byte sequence: lead with nothing after it.
    const char8_t loneLead[1] = { static_cast< char8_t >(0x81) };
    const char8_t* chars = loneLead;
    size_t available = 1;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneLead == 1).isTrue();

    // Invalid lead 0x80 (undefined in the source).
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

    // Trail 0x7F: never a trail byte.
    const char8_t trail7F[2] = { static_cast< char8_t >(0x81), static_cast< char8_t >(0x7F) };
    chars = trail7F;
    available = 2;
    const CodePoint cp7F = page.Decode(chars, available);
    qor_pp_assert_that(cp7F.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trail7F == 1).isTrue();

    // Unmapped single byte (C0 control 0x00, excluded because U+0000 collides
    // with the zero unmapped marker).
    const char8_t nullByte[1] = { static_cast< char8_t >(0x00) };
    chars = nullByte;
    available = 1;
    const CodePoint cpNull = page.Decode(chars, available);
    qor_pp_assert_that(cpNull.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - nullByte == 1).isTrue();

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

qor_pp_test_case(windows31jEncodeRejectsUnmappedCodePoints)
{
    Windows31JCodePage page;

    std::vector< char8_t > units;

    // U+0000: mapped at byte 0x00 in the source but excluded (collides with
    // the zero unmapped marker), so it has no encoding.
    const bool null = codepage_harness::EncodeCodePoint(page, 0x0000, units);
    qor_pp_assert_that(null == false).isTrue();

    // U+00A0: the source leaves byte 0xA0 undefined and maps no two-byte code
    // to U+00A0.
    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    // U+00A5 YEN SIGN: absent from CP932 (Shift_JIS maps 0x5C to it, CP932
    // maps 0x5C to U+005C instead).
    const bool yen = codepage_harness::EncodeCodePoint(page, 0x00A5, units);
    qor_pp_assert_that(yen == false).isTrue();

    // U+203E OVERLINE: absent from CP932.
    const bool overline = codepage_harness::EncodeCodePoint(page, 0x203E, units);
    qor_pp_assert_that(overline == false).isTrue();

    // U+0080: C1 control, unmapped.
    const bool c1 = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(c1 == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(windows31jEncodeNeedsTwoUnitsForDoubleByteCodePoint)
{
    Windows31JCodePage page;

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