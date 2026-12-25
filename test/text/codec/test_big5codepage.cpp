// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/big5.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
}

qor_pp_test_case(big5RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::Big5, "Big5", "Big5",
        std::vector< std::string >{ "csBig5" })).isTrue();
}

qor_pp_test_case(big5RoundTripsMappedSingleByteDomain)
{
    // Single-byte domain: 0x01-0x7F is the structural ASCII identity (Big5
    // is ASCII-compatible; the source table lists no single-byte entries and
    // the generator emits the identity). Byte 0x00 would map to U+0000, but
    // U+0000 collides with the zero unmapped marker, so it is treated as
    // unmapped (sentinel). Bytes 0x80-0xA0 and 0xFA-0xFF are invalid leads
    // and 0xA1-0xF9 are two-byte leads, so every byte 0x80-0xFF returns the
    // sentinel consuming one unit as a lone byte.
    Big5CodePage page;

    for(uint32_t b = 0; b < 0x100; ++b)
    {
        const bool mapped = (b >= 0x01 && b <= 0x7F);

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

        qor_pp_assert_that(cp.Value() == b).isTrue();

        std::vector< char8_t > units;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, b, units)).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();
    }

    // Byte 0x00: excluded (U+0000 collides with the zero unmapped marker).
    const char8_t nullByte[1] = { static_cast< char8_t >(0x00) };
    const char8_t* chars = nullByte;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();

    // Source-specific goldens: the ASCII identity bytes decode and re-encode
    // plainly (Big5 never substitutes ASCII, unlike Shift_JIS).
    const char8_t letterA[1] = { static_cast< char8_t >(0x41) };
    chars = letterA;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x0041).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x41).isTrue();
}

qor_pp_test_case(big5RoundTripsFullTwoByteDomain)
{
    // Scan every lead/trail pair the documented ranges cover (leads
    // 0xA1-0xF9, trails 0x40-0x7E / 0xA1-0xFE, 0x7F never a trail). Each
    // mapped sequence decodes to a code point; the source is NOT injective -
    // 7 codes (0xA15A, 0xA1C3, 0xA1C5, 0xA1FE, 0xA240, 0xA2CC, 0xA2CE) map
    // to U+FFFD REPLACEMENT CHARACTER - so Encode returns the first-match
    // byte sequence (0xA15A) for U+FFFD. Everywhere else the mapping is
    // injective and the round-trip is byte-exact. The mapped count is exact.
    Big5CodePage page;

    uint32_t mappedCount = 0;

    for(uint32_t lead = 0xA1; lead <= 0xF9; ++lead)
    {
        for(uint32_t trail = 0x40; trail <= 0xFE; ++trail)
        {
            if(trail >= 0x7F && trail <= 0xA0)
            {
                continue;   // 0x7F is never a trail; 0x80-0xA0 are not trails
            }

            const char8_t pair[2] = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };
            const char8_t* chars = pair;
            size_t available = 2;

            const CodePoint cp = page.Decode(chars, available);

            const size_t consumed = 2 - available;

            if(consumed == 1)
            {
                // Unmapped position inside the lead/trail grid (including the
                // empty 0xC8 lead): resynchronise at the trail byte.
                qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
                continue;
            }

            qor_pp_assert_that(consumed == 2).isTrue();
            ++mappedCount;

            std::vector< char8_t > units;

            if(cp.Value() == Sentinel)
            {
                // One of the 7 codes the source maps to U+FFFD. Encode
                // resolves U+FFFD to the first match (0xA15A); the code-point
                // round-trip holds, the later duplicates are never re-emitted
                // (first-match asymmetry, asserted here).
                qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, Sentinel, units)).isTrue();
                qor_pp_assert_that(units.size() == 2).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x5A).isTrue();

                size_t consumedAgain = 0;
                const CodePoint reparsed = codepage_harness::DecodeUnits(page, units, consumedAgain);
                qor_pp_assert_that(reparsed.Value() == Sentinel).isTrue();
                qor_pp_assert_that(consumedAgain == 2).isTrue();
                continue;
            }

            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();
            qor_pp_assert_that(units.size() == 2).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == lead).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[1]) == trail).isTrue();
        }
    }

    qor_pp_assert_that(mappedCount == 13710).isTrue();
}

qor_pp_test_case(big5MatchesUnicodeTableGoldens)
{
    // Goldens taken from the source table's named rows (BIG5.TXT v2.0):
    // U+3000 IDEOGRAPHIC SPACE at 0xA140 (the first code; lead 0xA1 and
    // trail 0x40 boundaries), U+9F98 at 0xF9D5 (the last code; lead 0xF9
    // boundary), U+FE5A at 0xA17E (trail 0x7E, the last trail of the low
    // range), U+FE5B at 0xA1A1 (trail 0xA1, the first trail of the high
    // range), U+02C9 MODIFIER LETTER MACRON at 0xA3BC (the source's own
    // uncertainty note on this bopomofo tone mark), U+00A5 YEN SIGN at
    // 0xA244 (a Latin-1 symbol carried in the A2 block as a two-byte code),
    // U+203E OVERLINE at 0xA1C2 (Big5 carries it as a two-byte code in the
    // A1 block, unlike Shift_JIS where the ASCII 0x7E byte maps to it), and
    // U+FFFD at 0xA15A (the source's first-match target for the seven
    // conflicting codes).
    Big5CodePage page;

    const char8_t ideographicSpace[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x40) };
    const char8_t* chars = ideographicSpace;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();
    qor_pp_assert_that(chars - ideographicSpace == 2).isTrue();

    const char8_t lastCode[2] = { static_cast< char8_t >(0xF9), static_cast< char8_t >(0xD5) };
    chars = lastCode;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x9F98).isTrue();

    const char8_t lowTrailEdge[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x7E) };
    chars = lowTrailEdge;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFE5A).isTrue();

    const char8_t highTrailEdge[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA1) };
    chars = highTrailEdge;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFE5B).isTrue();

    const char8_t toneMark[2] = { static_cast< char8_t >(0xA3), static_cast< char8_t >(0xBC) };
    chars = toneMark;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x02C9).isTrue();

    const char8_t yenSign[2] = { static_cast< char8_t >(0xA2), static_cast< char8_t >(0x44) };
    chars = yenSign;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x00A5).isTrue();

    const char8_t overline[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xC2) };
    chars = overline;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x203E).isTrue();

    const char8_t noMapping[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x5A) };
    chars = noMapping;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - noMapping == 2).isTrue();

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x40).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x9F98, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xF9).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xD5).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00B7, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x50).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x02C9, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA3).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xBC).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00A5, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x44).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x203E, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xC2).isTrue();

    // U+FFFD resolves to the first match (0xA15A), not to any of the other
    // six codes the source maps to it.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, Sentinel, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x5A).isTrue();
}

qor_pp_test_case(big5ReturnsSentinelOnTruncatedAndInvalidInput)
{
    Big5CodePage page;

    // Truncated two-byte sequence: lead with nothing after it.
    const char8_t loneLead[1] = { static_cast< char8_t >(0xA1) };
    const char8_t* chars = loneLead;
    size_t available = 1;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneLead == 1).isTrue();

    // Invalid lead 0x80 (below the lead range).
    const char8_t lead80[1] = { static_cast< char8_t >(0x80) };
    chars = lead80;
    available = 1;
    const CodePoint cp80 = page.Decode(chars, available);
    qor_pp_assert_that(cp80.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lead80 == 1).isTrue();

    // Invalid lead 0xA0 (below the lead range).
    const char8_t leadA0[1] = { static_cast< char8_t >(0xA0) };
    chars = leadA0;
    available = 1;
    const CodePoint cpA0 = page.Decode(chars, available);
    qor_pp_assert_that(cpA0.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadA0 == 1).isTrue();

    // Invalid lead 0xFA (above the documented lead range).
    const char8_t leadFA[1] = { static_cast< char8_t >(0xFA) };
    chars = leadFA;
    available = 1;
    const CodePoint cpFA = page.Decode(chars, available);
    qor_pp_assert_that(cpFA.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadFA == 1).isTrue();

    // Invalid lead 0xFF.
    const char8_t leadFF[1] = { static_cast< char8_t >(0xFF) };
    chars = leadFF;
    available = 1;
    const CodePoint cpFF = page.Decode(chars, available);
    qor_pp_assert_that(cpFF.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadFF == 1).isTrue();

    // Trail below the trail range (0x21 < 0x40): resynchronise at the trail.
    const char8_t lowTrail[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x21) };
    chars = lowTrail;
    available = 2;
    const CodePoint cpLowTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpLowTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

    // Trail 0x7F: never a trail byte in Big5.
    const char8_t trail7F[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x7F) };
    chars = trail7F;
    available = 2;
    const CodePoint cp7F = page.Decode(chars, available);
    qor_pp_assert_that(cp7F.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trail7F == 1).isTrue();

    // Trail 0x80 (in the gap between the two trail ranges): resynchronise.
    const char8_t trail80[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x80) };
    chars = trail80;
    available = 2;
    const CodePoint cp80Trail = page.Decode(chars, available);
    qor_pp_assert_that(cp80Trail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trail80 == 1).isTrue();

    // Trail 0xFF (above the high trail range): resynchronise.
    const char8_t trailFF[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xFF) };
    chars = trailFF;
    available = 2;
    const CodePoint cpFFTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpFFTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trailFF == 1).isTrue();

    // Valid lead and trail but an unmapped position (0xA3C0 carries no entry
    // in the source table): resynchronise at the trail byte.
    const char8_t hole[2] = { static_cast< char8_t >(0xA3), static_cast< char8_t >(0xC0) };
    chars = hole;
    available = 2;
    const CodePoint cpHole = page.Decode(chars, available);
    qor_pp_assert_that(cpHole.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - hole == 1).isTrue();

    // Lead 0xC8 carries no entries at all in the source table (the source
    // header notes the C6A1-C8FE range is organised differently by ETEN):
    // every 0xC8 pair is an unmapped position.
    const char8_t emptyLead[2] = { static_cast< char8_t >(0xC8), static_cast< char8_t >(0x40) };
    chars = emptyLead;
    available = 2;
    const CodePoint cpEmptyLead = page.Decode(chars, available);
    qor_pp_assert_that(cpEmptyLead.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - emptyLead == 1).isTrue();

    // Unmapped single byte (0x00, excluded because U+0000 collides with the
    // zero unmapped marker).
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

qor_pp_test_case(big5EncodeRejectsUnmappedCodePoints)
{
    Big5CodePage page;

    std::vector< char8_t > units;

    // U+0000: excluded (collides with the zero unmapped marker).
    const bool null = codepage_harness::EncodeCodePoint(page, 0x0000, units);
    qor_pp_assert_that(null == false).isTrue();

    // U+0080: C1 control, unmapped (the source maps no code to it).
    const bool c1 = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(c1 == false).isTrue();

    // U+00A0: no-break space, unmapped (the source maps no code to it; the
    // A1 block carries U+00A2/U+00A3/U+00A5/U+00A7/etc. but not U+00A0).
    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    // U+2015 HORIZONTAL BAR: absent from Big5 (Shift_JIS maps 0x81 0x5C to
    // it; Big5 maps no code to U+2015).
    const bool horizontalBar = codepage_harness::EncodeCodePoint(page, 0x2015, units);
    qor_pp_assert_that(horizontalBar == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(big5EncodeNeedsTwoUnitsForDoubleByteCodePoint)
{
    Big5CodePage page;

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
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0x40).isTrue();
}