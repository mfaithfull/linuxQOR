// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/gbk.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
    // The full CP936 two-byte domain mapped by the GBK table: lead 0x81-0xFE,
    // trail 0x40-0x7E / 0x80-0xFE (0x7F never a trail). The source is injective
    // (21791 distinct code points, no duplicates, no U+FFFD), so the round-trip
    // is byte-exact and the mapped count is exact.
    constexpr uint32_t MappedTwoByteCount = 21791;
}

qor_pp_test_case(gbkRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::GBK, "GBK", "GBK",
        std::vector< std::string >{ "CP936", "MS936", "windows-936", "csGBK" })).isTrue();
}

qor_pp_test_case(gbkRoundTripsMappedSingleByteDomain)
{
    // Single-byte domain: 0x01-0x7F is the ASCII identity; 0x80 is the euro
    // sign (U+20AC), a GBK single-byte extension absent from GB2312-80; 0x00 is
    // excluded (U+0000 collides with the zero unmapped marker); 0x81-0xFE are
    // two-byte leads (a lone byte is truncated); 0xFF is an invalid lead. Every
    // byte in this domain consumes exactly one unit.
    GBKCodePage page;

    for(uint32_t b = 0; b < 0x100; ++b)
    {
        const char8_t unit[1] = { static_cast< char8_t >(b) };
        const char8_t* chars = unit;
        size_t available = 1;

        const CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(chars - unit == 1).isTrue();

        if(b == 0x00)
        {
            // Excluded: U+0000 collides with the zero unmapped marker.
            qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
            continue;
        }

        if(b >= 0x01 && b <= 0x7F)
        {
            // ASCII identity.
            qor_pp_assert_that(cp.Value() == b).isTrue();

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, b, units)).isTrue();
            qor_pp_assert_that(units.size() == 1).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();
            continue;
        }

        if(b == 0x80)
        {
            // Euro sign: the GBK single-byte extension (U+20AC).
            qor_pp_assert_that(cp.Value() == 0x20AC).isTrue();

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x20AC, units)).isTrue();
            qor_pp_assert_that(units.size() == 1).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x80).isTrue();
            continue;
        }

        // 0x81-0xFE: two-byte lead, lone byte is truncated; 0xFF: invalid lead.
        qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
    }
}

qor_pp_test_case(gbkRoundTripsFullTwoByteDomain)
{
    // Exhaustive sweep over the full CP936 two-byte domain: leads 0x81-0xFE,
    // trails 0x40-0x7E / 0x80-0xFE (0x7F never a trail). The source is injective
    // (21791 distinct code points, no duplicates, no U+FFFD), so the round-trip
    // is byte-exact everywhere and the mapped count is exact. The 2149 unmapped
    // grid positions decode to the sentinel consuming one unit. GBK is the FULL
    // CP936 table, the superset of the GB2312 subset (lead 0xA1-0xF7 / trail
    // 0xA1-0xFE, 7478 codes) - this sweep covers that region too.
    GBKCodePage page;

    uint32_t mappedCount = 0;

    for(uint32_t lead = 0x81; lead <= 0xFE; ++lead)
    {
        for(uint32_t trail = 0x40; trail <= 0xFE; ++trail)
        {
            if(trail == 0x7F)
            {
                continue;   // 0x7F is never a trail
            }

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

    qor_pp_assert_that(mappedCount == MappedTwoByteCount).isTrue();
}

qor_pp_test_case(gbkMatchesUnicodeTableGoldens)
{
    // Goldens taken from the source table's named rows (CP936.TXT v2.01),
    // including the 0x80 euro sign and GB2312-region codes that prove the GBK
    // superset covers the GB2312 subset:
    //   0x80   -> U+20AC EURO SIGN (single byte, the GBK extension)
    //   0x8140 -> U+4E02 (the lowest two-byte code)
    //   0xFE4F -> U+FA29 (the highest two-byte code)
    //   0xA1A1 -> U+3000 IDEOGRAPHIC SPACE (GB2312 region)
    //   0xB0A1 -> U+554A (GB2312 region, first hanzi)
    GBKCodePage page;

    // 0x80 euro sign (single byte).
    const char8_t euro[1] = { static_cast< char8_t >(0x80) };
    const char8_t* chars = euro;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x20AC).isTrue();
    qor_pp_assert_that(chars - euro == 1).isTrue();

    // 0x8140 -> U+4E02 (lowest two-byte code).
    const char8_t lowest[2] = { static_cast< char8_t >(0x81), static_cast< char8_t >(0x40) };
    chars = lowest;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x4E02).isTrue();
    qor_pp_assert_that(chars - lowest == 2).isTrue();

    // 0xFE4F -> U+FA29 (highest two-byte code).
    const char8_t highest[2] = { static_cast< char8_t >(0xFE), static_cast< char8_t >(0x4F) };
    chars = highest;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xFA29).isTrue();

    // 0xA1A1 -> U+3000 (GB2312 region: superset covers subset).
    const char8_t ideographicSpace[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA1) };
    chars = ideographicSpace;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();

    // 0xB0A1 -> U+554A (GB2312 region, first hanzi: superset covers subset).
    const char8_t firstHanzi[2] = { static_cast< char8_t >(0xB0), static_cast< char8_t >(0xA1) };
    chars = firstHanzi;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x554A).isTrue();

    std::vector< char8_t > units;

    // Encode the euro sign back to the single byte 0x80.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x20AC, units)).isTrue();
    qor_pp_assert_that(units.size() == 1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x80).isTrue();

    // Encode U+4E02 back to 0x8140.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x4E02, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x40).isTrue();

    // Encode U+FA29 back to 0xFE4F.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFA29, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xFE).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0x4F).isTrue();

    // Encode U+3000 back to 0xA1A1 (GB2312 region).
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();

    // Encode U+554A back to 0xB0A1 (GB2312 region).
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x554A, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();
}

qor_pp_test_case(gbkReturnsSentinelOnTruncatedAndInvalidInput)
{
    GBKCodePage page;

    // Truncated two-byte sequence: lead with nothing after it.
    const char8_t loneLead[1] = { static_cast< char8_t >(0x81) };
    const char8_t* chars = loneLead;
    size_t available = 1;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneLead == 1).isTrue();

    // Invalid lead 0xFF (above the 0x81-0xFE lead range).
    const char8_t leadFF[1] = { static_cast< char8_t >(0xFF) };
    chars = leadFF;
    available = 1;
    const CodePoint cpFF = page.Decode(chars, available);
    qor_pp_assert_that(cpFF.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - leadFF == 1).isTrue();

    // Trail 0x7F: never a trail byte in GBK.
    const char8_t trail7F[2] = { static_cast< char8_t >(0x81), static_cast< char8_t >(0x7F) };
    chars = trail7F;
    available = 2;
    const CodePoint cp7F = page.Decode(chars, available);
    qor_pp_assert_that(cp7F.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - trail7F == 1).isTrue();

    // Trail below the trail range (0x3F < 0x40): resynchronise at the trail.
    const char8_t lowTrail[2] = { static_cast< char8_t >(0x81), static_cast< char8_t >(0x3F) };
    chars = lowTrail;
    available = 2;
    const CodePoint cpLowTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpLowTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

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

qor_pp_test_case(gbkEncodeRejectsUnmappedCodePoints)
{
    GBKCodePage page;

    std::vector< char8_t > units;

    // U+0000: excluded (collides with the zero unmapped marker).
    const bool null = codepage_harness::EncodeCodePoint(page, 0x0000, units);
    qor_pp_assert_that(null == false).isTrue();

    // U+0080: C1 control, unmapped (the source maps no code to it).
    const bool c1 = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(c1 == false).isTrue();

    // U+00A0: no-break space, unmapped.
    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    // U+00AD: soft hyphen, unmapped.
    const bool softHyphen = codepage_harness::EncodeCodePoint(page, 0x00AD, units);
    qor_pp_assert_that(softHyphen == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(gbkEncodeNeedsTwoUnitsForDoubleByteCodePoint)
{
    GBKCodePage page;

    char8_t buffer[2] = {};
    char8_t* space = buffer;
    size_t available = 1;

    const bool tooSmall = page.Encode(CodePoint(0x4E02), space, available);
    qor_pp_assert_that(tooSmall == false).isTrue();
    qor_pp_assert_that(available == 1).isTrue();
    qor_pp_assert_that(space == buffer).isTrue();

    available = 2;
    const bool fits = page.Encode(CodePoint(0x4E02), space, available);
    qor_pp_assert_that(fits == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0x40).isTrue();
}