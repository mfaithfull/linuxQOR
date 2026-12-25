// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/gb231280.h"
#include "src/qor/essentials/text/codec/codepages/gb2312.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
    // The verified GB2312 region mapped by the CP936-derived table: lead
    // 0xA1-0xF7, trail 0xA1-0xFE. The CP936 region holds 7478 codes (the
    // GB2312-80 standard count is 7445; the +33 divergence is documented in
    // the contract doc and the table provenance header).
    constexpr uint32_t MappedRegionCount = 7478;
}

qor_pp_test_case(gb231280RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::ISO58GB231280, "GB_2312-80", "GB_2312-80",
        std::vector< std::string >{ "iso-ir-58", "chinese", "csISO58GB231280" })).isTrue();
}

qor_pp_test_case(gb231280AndGB2312ResolveToDifferentInstancesButShareOneTable)
{
    // Twin policy: MIB 57 (GB_2312-80) and MIB 2025 (GB2312) are two
    // registrations of one transform sharing ONE generated table
    // (tables/gb2312.h). They must resolve to distinct instances, and the two
    // instances must behave identically on the same bytes (same table).
    CodePageRegistry* registry = TheCodePageRegistry();

    AbstractCharacterCodec< char8_t >* by57 = registry->GetCodePage(Mib::ISO58GB231280);
    AbstractCharacterCodec< char8_t >* by2025 = registry->GetCodePage(Mib::GB2312);

    qor_pp_assert_that(by57 != nullptr).isTrue();
    qor_pp_assert_that(by2025 != nullptr).isTrue();
    qor_pp_assert_that(by57 != by2025).isTrue();

    // Same table bytes: identical decode and encode behaviour.
    GB231280CodePage page57;
    GB2312CodePage page2025;

    const char8_t pair[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA1) };
    const char8_t* chars = pair;
    size_t available = 2;
    const CodePoint cp57 = page57.Decode(chars, available);

    chars = pair;
    available = 2;
    const CodePoint cp2025 = page2025.Decode(chars, available);

    qor_pp_assert_that(cp57.Value() == cp2025.Value()).isTrue();
    qor_pp_assert_that(cp57.Value() == 0x3000).isTrue();

    std::vector< char8_t > units57;
    std::vector< char8_t > units2025;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page57, 0x3000, units57)).isTrue();
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page2025, 0x3000, units2025)).isTrue();
    qor_pp_assert_that(units57 == units2025).isTrue();
}

qor_pp_test_case(gb231280RoundTripsMappedSingleByteDomain)
{
    // Single-byte domain: 0x01-0x7F is the structural ASCII identity (GB2312
    // is ASCII-compatible; the source table lists no single-byte entries beyond
    // the ASCII range and the generator emits the identity). Byte 0x00 would
    // map to U+0000, but U+0000 collides with the zero unmapped marker, so it
    // is excluded and returns the sentinel. Bytes 0x80-0xA0 and 0xF8-0xFF are
    // invalid leads; 0xA1-0xF7 are two-byte leads (a lone byte is truncated).
    GB231280CodePage page;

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

    // Source-specific golden: the ASCII identity bytes decode and re-encode
    // plainly (GB2312 never substitutes ASCII).
    const char8_t letterA[1] = { static_cast< char8_t >(0x41) };
    chars = letterA;
    available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x0041).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x41).isTrue();
}

qor_pp_test_case(gb231280RoundTripsFullTwoByteDomain)
{
    // Scan every lead/trail pair the GB2312 region covers (leads 0xA1-0xF7,
    // trails 0xA1-0xFE). Each mapped sequence decodes to a code point that
    // re-encodes byte-exactly and re-decodes to itself. The CP936-derived
    // region is INJECTIVE (7478 distinct code points, no duplicates, no
    // U+FFFD), so there is no first-match asymmetry and the round-trip is
    // byte-exact everywhere. The mapped count is the verified region count.
    GB231280CodePage page;

    uint32_t mappedCount = 0;

    for(uint32_t lead = 0xA1; lead <= 0xF7; ++lead)
    {
        for(uint32_t trail = 0xA1; trail <= 0xFE; ++trail)
        {
            const char8_t pair[2] = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };
            const char8_t* chars = pair;
            size_t available = 2;

            const CodePoint cp = page.Decode(chars, available);

            const size_t consumed = 2 - available;

            if(consumed == 1)
            {
                // Unmapped position inside the lead/trail grid: resynchronise
                // at the trail byte.
                qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
                continue;
            }

            qor_pp_assert_that(consumed == 2).isTrue();
            ++mappedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();
            qor_pp_assert_that(units.size() == 2).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == lead).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[1]) == trail).isTrue();

            size_t consumedAgain = 0;
            const CodePoint redecoded = codepage_harness::DecodeUnits(page, units, consumedAgain);
            qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();
            qor_pp_assert_that(consumedAgain == 2).isTrue();
        }
    }

    qor_pp_assert_that(mappedCount == MappedRegionCount).isTrue();
}

qor_pp_test_case(gb231280MatchesUnicodeTableGoldens)
{
    // Goldens taken from the source table's named rows (CP936.TXT v2.01) within
    // the GB2312 region: U+3000 IDEOGRAPHIC SPACE at 0xA1A1 (the first code;
    // lead 0xA1 and trail 0xA1 boundaries), U+9F44 at 0xF7FE (the last code;
    // lead 0xF7 and trail 0xFE boundaries), U+3013 GETA MARK at 0xA1FE (trail
    // 0xFE, the last trail of the region), U+9CCC at 0xF7A1 (lead 0xF7, the
    // first trail of the last lead), U+554A at 0xB0A1 (the first hanzi row),
    // U+00B7 MIDDLE DOT at 0xA1A4 and U+2014 EM DASH at 0xA1AA (the two symbol
    // positions where CP936 diverges from a strict-GB2312 reading - documented
    // in the contract doc), and U+2170 SMALL ROMAN NUMERAL ONE at 0xA2A1 (one
    // of the 33 GBK-extension codes the CP936 region carries beyond GB2312-80).
    GB231280CodePage page;

    const char8_t ideographicSpace[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA1) };
    const char8_t* chars = ideographicSpace;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();
    qor_pp_assert_that(chars - ideographicSpace == 2).isTrue();

    const char8_t lastCode[2] = { static_cast< char8_t >(0xF7), static_cast< char8_t >(0xFE) };
    chars = lastCode;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x9F44).isTrue();

    const char8_t trailEdge[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xFE) };
    chars = trailEdge;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3013).isTrue();

    const char8_t leadEdge[2] = { static_cast< char8_t >(0xF7), static_cast< char8_t >(0xA1) };
    chars = leadEdge;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x9CCC).isTrue();

    const char8_t firstHanzi[2] = { static_cast< char8_t >(0xB0), static_cast< char8_t >(0xA1) };
    chars = firstHanzi;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x554A).isTrue();

    const char8_t middleDot[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA4) };
    chars = middleDot;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x00B7).isTrue();

    const char8_t emDash[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xAA) };
    chars = emDash;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x2014).isTrue();

    const char8_t romanNumeral[2] = { static_cast< char8_t >(0xA2), static_cast< char8_t >(0xA1) };
    chars = romanNumeral;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x2170).isTrue();

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x9F44, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xF7).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xFE).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x554A, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00B7, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA4).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x2014, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xAA).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x2170, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();
}

qor_pp_test_case(gb231280ReturnsSentinelOnTruncatedAndInvalidInput)
{
    GB231280CodePage page;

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

    // Invalid lead 0xF8 (above the documented lead range).
    const char8_t leadF8[1] = { static_cast< char8_t >(0xF8) };
    chars = leadF8;
    available = 1;
    const CodePoint cpF8 = page.Decode(chars, available);
    qor_pp_assert_that(cpF8.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadF8 == 1).isTrue();

    // Invalid lead 0xFF.
    const char8_t leadFF[1] = { static_cast< char8_t >(0xFF) };
    chars = leadFF;
    available = 1;
    const CodePoint cpFF = page.Decode(chars, available);
    qor_pp_assert_that(cpFF.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadFF == 1).isTrue();

    // Trail below the trail range (0x40 < 0xA1): resynchronise at the trail.
    const char8_t lowTrail[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x40) };
    chars = lowTrail;
    available = 2;
    const CodePoint cpLowTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpLowTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

    // Trail 0x7E (last byte below the trail range): resynchronise.
    const char8_t trail7E[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x7E) };
    chars = trail7E;
    available = 2;
    const CodePoint cp7E = page.Decode(chars, available);
    qor_pp_assert_that(cp7E.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trail7E == 1).isTrue();

    // Trail 0x80 (in the gap below the trail range): resynchronise.
    const char8_t trail80[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0x80) };
    chars = trail80;
    available = 2;
    const CodePoint cp80Trail = page.Decode(chars, available);
    qor_pp_assert_that(cp80Trail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trail80 == 1).isTrue();

    // Trail 0xA0 (in the gap below the trail range): resynchronise.
    const char8_t trailA0[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA0) };
    chars = trailA0;
    available = 2;
    const CodePoint cpA0Trail = page.Decode(chars, available);
    qor_pp_assert_that(cpA0Trail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trailA0 == 1).isTrue();

    // Trail 0xFF (above the trail range): resynchronise.
    const char8_t trailFF[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xFF) };
    chars = trailFF;
    available = 2;
    const CodePoint cpFFTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpFFTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trailFF == 1).isTrue();

    // Valid lead and trail but an unmapped position (row 0xA9 ends at trail
    // 0xEF, so 0xA9F0 carries no entry): resynchronise at the trail byte.
    const char8_t hole[2] = { static_cast< char8_t >(0xA9), static_cast< char8_t >(0xF0) };
    chars = hole;
    available = 2;
    const CodePoint cpHole = page.Decode(chars, available);
    qor_pp_assert_that(cpHole.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - hole == 1).isTrue();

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

qor_pp_test_case(gb231280EncodeRejectsUnmappedCodePoints)
{
    GB231280CodePage page;

    std::vector< char8_t > units;

    // U+0000: excluded (collides with the zero unmapped marker).
    const bool null = codepage_harness::EncodeCodePoint(page, 0x0000, units);
    qor_pp_assert_that(null == false).isTrue();

    // U+0080: C1 control, unmapped (the source maps no code to it).
    const bool c1 = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(c1 == false).isTrue();

    // U+00A0: no-break space, unmapped (the source maps no code to it).
    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    // U+30FB KATAKANA INTERPOINT: a strict-GB2312 reading maps 0xA1A4 to this,
    // but CP936 (the derivation source) maps 0xA1A4 to U+00B7 instead, so
    // U+30FB is unmapped here (documented divergence).
    const bool katakanaInterpoint = codepage_harness::EncodeCodePoint(page, 0x30FB, units);
    qor_pp_assert_that(katakanaInterpoint == false).isTrue();

    // U+2015 HORIZONTAL BAR: a strict-GB2312 reading maps 0xA1AA to this, but
    // CP936 maps 0xA1AA to U+2014 instead, so U+2015 is unmapped here
    // (documented divergence).
    const bool horizontalBar = codepage_harness::EncodeCodePoint(page, 0x2015, units);
    qor_pp_assert_that(horizontalBar == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(gb231280EncodeNeedsTwoUnitsForDoubleByteCodePoint)
{
    GB231280CodePage page;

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
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0xA1).isTrue();
}