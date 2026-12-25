// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/gb18030.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;

    // The WHATWG gb18030 two-byte index is a dense grid with no holes:
    // lead 0x81-0xFE (126), trail 0x40-0x7E / 0x80-0xFE (190), so every one of
    // the 126 x 190 = 23940 positions maps. The grid holds 23939 distinct code
    // points; exactly one is duplicated - U+3000 IDEOGRAPHIC SPACE at both
    // 0xA1 0xA1 and 0xA3 0xA0 (the index maps 0xA3 0xA0 to U+3000 for
    // compatibility with deployed content). Encode resolves U+3000 to the first
    // pointer (0xA1 0xA1), so the two-byte round-trip is byte-exact everywhere
    // except 0xA3 0xA0.
    constexpr uint32_t TwoByteGridCount = 23940;
    constexpr uint32_t TwoByteDistinctCount = 23939;

    // The four-byte domain of the index gb18030 ranges is 207 anchors plus
    // trivial limit checks. Mapped pointers: [0, 39419] (39420) and [189000,
    // 1237575] (1048576). Pointer (39419, 189000) and pointers above 1237575
    // are unmapped. One special case: pointer 7457 maps to U+E7C7.
    constexpr uint32_t LowDomainMax = 39419;
    constexpr uint32_t AstralAnchorPointer = 189000;
    constexpr uint32_t AstralAnchorCodePoint = 0x10000;
    constexpr uint32_t MaxPointer = 1237575;
    constexpr uint32_t SpecialPointer = 7457;
    constexpr uint32_t SpecialCodePoint = 0xE7C7;

    // pointer -> the four bytes that encode it: b1 0x81-0xFE, b2 0x30-0x39,
    // b3 0x81-0xFE, b4 0x30-0x39 (strides 12600, 1260, 10).
    void pointerToUnits(uint32_t pointer, std::vector< char8_t >& units)
    {
        units.clear();
        units.push_back(static_cast< char8_t >(0x81 + pointer / 12600));
        units.push_back(static_cast< char8_t >(0x30 + (pointer / 1260) % 10));
        units.push_back(static_cast< char8_t >(0x81 + (pointer / 10) % 126));
        units.push_back(static_cast< char8_t >(0x30 + pointer % 10));
    }

    CodePoint decodeUnits(const GB18030CodePage& page, const std::vector< char8_t >& units)
    {
        const char8_t* chars = units.data();
        size_t available = units.size();
        return page.Decode(chars, available);
    }

    size_t decodeConsumed(const GB18030CodePage& page, const std::vector< char8_t >& units)
    {
        const char8_t* chars = units.data();
        size_t available = units.size();
        page.Decode(chars, available);
        return units.size() - available;
    }
}

qor_pp_test_case(gb18030RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::GB18030, "GB18030", "GB18030",
        std::vector< std::string >{ "csGB18030" })).isTrue();
}

qor_pp_test_case(gb18030RoundTripsSingleByteDomain)
{
    // Single-byte domain: 0x01-0x7F is the ASCII identity. 0x00 is excluded
    // (U+0000 collides with the zero unmapped marker, the repo convention).
    // 0x80 is an invalid lead here - a deviation from the WHATWG decoder (which
    // maps 0x80 to U+20AC) and from the GBK codec; the GB18030 standard defines
    // no single-byte euro sign and U+20AC remains encodable as 0xA2 0xE3.
    // 0x81-0xFE are two-/four-byte leads (a lone byte is truncated); 0xFF is an
    // invalid lead. Every byte in this domain consumes exactly one unit.
    GB18030CodePage page;

    for(uint32_t b = 0; b < 0x100; ++b)
    {
        const std::vector< char8_t > unit = { static_cast< char8_t >(b) };

        const CodePoint cp = decodeUnits(page, unit);
        qor_pp_assert_that(decodeConsumed(page, unit) == 1).isTrue();

        if(b == 0x00 || b == 0x80 || b >= 0x81)
        {
            // 0x00 excluded, 0x80 invalid lead (deviation), 0x81-0xFE truncated
            // lead, 0xFF invalid lead.
            qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
            continue;
        }

        // 0x01-0x7F: ASCII identity.
        qor_pp_assert_that(cp.Value() == b).isTrue();

        std::vector< char8_t > units;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, b, units)).isTrue();
        qor_pp_assert_that(units.size() == 1).isTrue();
        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();
    }
}

qor_pp_test_case(gb18030RoundTripsFullTwoByteDomain)
{
    // Exhaustive sweep over the full two-byte grid: leads 0x81-0xFE, trails
    // 0x40-0x7E / 0x80-0xFE (0x7F never a trail). The WHATWG index is dense -
    // all 23940 positions map (no holes), so every position decodes consuming
    // two units. The round-trip is byte-exact everywhere except 0xA3 0xA0
    // (U+3000), which Encode resolves to the first pointer 0xA1 0xA1.
    GB18030CodePage page;

    uint32_t mappedCount = 0;
    uint32_t nonByteExactCount = 0;

    for(uint32_t lead = 0x81; lead <= 0xFE; ++lead)
    {
        for(uint32_t trail = 0x40; trail <= 0xFE; ++trail)
        {
            if(trail == 0x7F)
            {
                continue;   // 0x7F is never a trail
            }

            const std::vector< char8_t > pair = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };

            const CodePoint cp = decodeUnits(page, pair);
            qor_pp_assert_that(decodeConsumed(page, pair) == 2).isTrue();
            qor_pp_assert_that(cp.Value() != Sentinel).isTrue();
            ++mappedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();
            qor_pp_assert_that(units.size() == 2).isTrue();

            if(static_cast< uint32_t >(units[0]) == lead && static_cast< uint32_t >(units[1]) == trail)
            {
                // Byte-exact.
            }
            else
            {
                // The single known exception: U+3000 at 0xA3 0xA0 encodes to the
                // first pointer 0xA1 0xA1.
                ++nonByteExactCount;
                qor_pp_assert_that(cp.Value() == 0x3000).isTrue();
                qor_pp_assert_that(lead == 0xA1 && trail == 0xA1).isFalse();
                qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
                qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();
            }

            size_t consumedAgain = 0;
            const CodePoint redecoded = codepage_harness::DecodeUnits(page, units, consumedAgain);
            qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();
            qor_pp_assert_that(consumedAgain == 2).isTrue();
        }
    }

    qor_pp_assert_that(mappedCount == TwoByteGridCount).isTrue();
    qor_pp_assert_that(nonByteExactCount == 1).isTrue();
}

qor_pp_test_case(gb18030RoundTripsFourByteDomain)
{
    // The four-byte domain: every mapped pointer decodes to a code point that
    // re-encodes and re-decodes to the same code point. The low domain
    // [0, 39419] is swept exhaustively; the astral domain [189000, 1237575] is
    // sampled across its planes plus the boundary pointers. The eighteen
    // "two-byte shadow" code points (U+9FB4-U+9FBB, U+FE10-U+FE19) are present
    // in both the two-byte grid and the four-byte domain; Encode resolves them
    // to the two-byte form (first match), which still round-trips.
    GB18030CodePage page;

    // Low domain sweep: [0, 39419], all mapped, none null.
    for(uint32_t pointer = 0; pointer <= LowDomainMax; ++pointer)
    {
        std::vector< char8_t > units;
        pointerToUnits(pointer, units);

        const CodePoint cp = decodeUnits(page, units);
        qor_pp_assert_that(decodeConsumed(page, units) == 4).isTrue();

        if(pointer != 39417)
        {
            // Every low-domain pointer maps to a real code point; the sole
            // exception is pointer 39417, which legitimately maps to U+FFFD -
            // the same value as the error sentinel (a documented quirk of the
            // index, asserted separately in the boundary goldens below).
            qor_pp_assert_that(cp.Value() != Sentinel).isTrue();
        }

        std::vector< char8_t > encoded;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), encoded)).isTrue();
        qor_pp_assert_that(encoded.size() == 2 || encoded.size() == 4).isTrue();

        size_t consumedAgain = 0;
        const CodePoint redecoded = codepage_harness::DecodeUnits(page, encoded, consumedAgain);
        qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();
    }

    // Astral sampling: plane-1 start, the plane-1/plane-2 boundary, a mid
    // point, and the top of the domain. The astral region is linear:
    // code point = 0x10000 + pointer - 189000.
    const uint32_t astralPoints[] = {
        AstralAnchorPointer, AstralAnchorPointer + 1, AstralAnchorPointer + 255,
        254535, 254536, 254536 + 255,
        600000, 900000,
        MaxPointer - 255, MaxPointer - 1, MaxPointer,
    };

    for(uint32_t pointer : astralPoints)
    {
        std::vector< char8_t > units;
        pointerToUnits(pointer, units);

        const CodePoint cp = decodeUnits(page, units);
        qor_pp_assert_that(decodeConsumed(page, units) == 4).isTrue();
        qor_pp_assert_that(cp.Value() == AstralAnchorCodePoint + pointer - AstralAnchorPointer).isTrue();

        std::vector< char8_t > encoded;
        qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), encoded)).isTrue();
        qor_pp_assert_that(encoded.size() == 4).isTrue();

        size_t consumedAgain = 0;
        const CodePoint redecoded = codepage_harness::DecodeUnits(page, encoded, consumedAgain);
        qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();
        qor_pp_assert_that(consumedAgain == 4).isTrue();
    }

    // Boundary goldens: ptr 0 -> U+0080, ptr 39417 -> U+FFFD, ptr 39419 ->
    // U+FFFF (last mapped BMP pointer), ptr 189000 -> U+10000, ptr 1237575 ->
    // U+10FFFF, and the special case ptr 7457 -> U+E7C7.
    std::vector< char8_t > units;

    pointerToUnits(0, units);
    qor_pp_assert_that(decodeUnits(page, units).Value() == 0x0080).isTrue();

    pointerToUnits(39417, units);
    qor_pp_assert_that(decodeUnits(page, units).Value() == 0xFFFD).isTrue();

    pointerToUnits(39419, units);
    qor_pp_assert_that(decodeUnits(page, units).Value() == 0xFFFF).isTrue();

    pointerToUnits(SpecialPointer, units);
    qor_pp_assert_that(decodeUnits(page, units).Value() == SpecialCodePoint).isTrue();

    pointerToUnits(MaxPointer, units);
    qor_pp_assert_that(decodeUnits(page, units).Value() == 0x10FFFF).isTrue();

    // Encode goldens: U+0080 -> ptr 0, U+FFFD -> ptr 39417, U+E7C7 -> ptr 7457,
    // U+10000 -> ptr 189000, U+10FFFF -> ptr 1237575.
    std::vector< char8_t > encoded;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0080, encoded)).isTrue();
    qor_pp_assert_that(encoded.size() == 4).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[1]) == 0x30).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[2]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[3]) == 0x30).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xFFFD, encoded)).isTrue();
    qor_pp_assert_that(encoded.size() == 4).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[0]) == 0x84).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[1]) == 0x31).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[2]) == 0xA4).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[3]) == 0x37).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, SpecialCodePoint, encoded)).isTrue();
    qor_pp_assert_that(encoded.size() == 4).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[1]) == 0x35).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[2]) == 0xF4).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[3]) == 0x37).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10000, encoded)).isTrue();
    qor_pp_assert_that(encoded.size() == 4).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[0]) == 0x90).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[1]) == 0x30).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[2]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[3]) == 0x30).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x10FFFF, encoded)).isTrue();
    qor_pp_assert_that(encoded.size() == 4).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[0]) == 0xE3).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[1]) == 0x32).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[2]) == 0x9A).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(encoded[3]) == 0x35).isTrue();
}

qor_pp_test_case(gb18030MatchesTwoByteGoldens)
{
    // Two-byte goldens from the WHATWG index, including codes that prove the
    // index fills GBK's holes (0xA8 0xBC is unmapped in GBK/CP936 but maps to
    // U+1E3F here) and the single-byte euro sign via 0xA2 0xE3:
    //   0x8140 -> U+4E02 (lowest two-byte code)
    //   0xA1A1 -> U+3000 IDEOGRAPHIC SPACE
    //   0xB0A1 -> U+554A (first GB2312 hanzi)
    //   0xFE4F -> U+FA29 (highest two-byte code)
    //   0xA2E3 -> U+20AC EURO SIGN (the euro sign is two-byte here, not 0x80)
    //   0xA8BC -> U+1E3F (a GBK hole the WHATWG index fills)
    GB18030CodePage page;

    const uint32_t leadTrail[][2] = {
        { 0x81, 0x40 }, { 0xA1, 0xA1 }, { 0xB0, 0xA1 },
        { 0xFE, 0x4F }, { 0xA2, 0xE3 }, { 0xA8, 0xBC },
    };
    const uint32_t expected[] = { 0x4E02, 0x3000, 0x554A, 0xFA29, 0x20AC, 0x1E3F };

    for(size_t i = 0; i < 6; ++i)
    {
        const std::vector< char8_t > pair = {
            static_cast< char8_t >(leadTrail[i][0]),
            static_cast< char8_t >(leadTrail[i][1]),
        };
        qor_pp_assert_that(decodeUnits(page, pair).Value() == expected[i]).isTrue();
        qor_pp_assert_that(decodeConsumed(page, pair) == 2).isTrue();
    }

    // Encode U+20AC back to 0xA2 0xE3 (not the single byte 0x80).
    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x20AC, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xE3).isTrue();

    // Encode U+1E3F back to 0xA8 0xBC.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x1E3F, units)).isTrue();
    qor_pp_assert_that(units.size() == 2).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA8).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xBC).isTrue();
}

qor_pp_test_case(gb18030ReturnsSentinelOnTruncatedAndInvalidInput)
{
    GB18030CodePage page;

    // Truncated two-byte sequence: a lead with nothing after it.
    const std::vector< char8_t > loneLead = { static_cast< char8_t >(0x81) };
    qor_pp_assert_that(decodeUnits(page, loneLead).Value() == Sentinel).isTrue();
    qor_pp_assert_that(decodeConsumed(page, loneLead) == 1).isTrue();

    // Truncated four-byte sequence: lead + digit trail with fewer than four
    // units available. Resynchronise at the second byte (consume the lead only).
    const std::vector< char8_t > truncatedFour = {
        static_cast< char8_t >(0x81), static_cast< char8_t >(0x30), static_cast< char8_t >(0x81),
    };
    qor_pp_assert_that(decodeUnits(page, truncatedFour).Value() == Sentinel).isTrue();
    qor_pp_assert_that(decodeConsumed(page, truncatedFour) == 1).isTrue();

    const std::vector< char8_t > truncatedTwo = {
        static_cast< char8_t >(0x81), static_cast< char8_t >(0x30),
    };
    qor_pp_assert_that(decodeUnits(page, truncatedTwo).Value() == Sentinel).isTrue();
    qor_pp_assert_that(decodeConsumed(page, truncatedTwo) == 1).isTrue();

    // Invalid third byte of a four-byte sequence (not 0x81-0xFE): resynchronise
    // at the second byte (consume the lead only).
    const std::vector< char8_t > badThird = {
        static_cast< char8_t >(0x81), static_cast< char8_t >(0x30),
        static_cast< char8_t >(0x41), static_cast< char8_t >(0x30),
    };
    qor_pp_assert_that(decodeUnits(page, badThird).Value() == Sentinel).isTrue();
    qor_pp_assert_that(decodeConsumed(page, badThird) == 1).isTrue();

    // Invalid fourth byte of a four-byte sequence (not 0x30-0x39):
    // resynchronise at the second byte (consume the lead only).
    const std::vector< char8_t > badFourth = {
        static_cast< char8_t >(0x81), static_cast< char8_t >(0x30),
        static_cast< char8_t >(0x81), static_cast< char8_t >(0x41),
    };
    qor_pp_assert_that(decodeUnits(page, badFourth).Value() == Sentinel).isTrue();
    qor_pp_assert_that(decodeConsumed(page, badFourth) == 1).isTrue();

    // Well-formed four-byte sequence in a null region (pointer 39420, in
    // (39419, 189000)): unmapped, consume all four units.
    const std::vector< char8_t > nullRegion = {
        static_cast< char8_t >(0x84), static_cast< char8_t >(0x31),
        static_cast< char8_t >(0xA5), static_cast< char8_t >(0x30),
    };
    qor_pp_assert_that(decodeUnits(page, nullRegion).Value() == Sentinel).isTrue();
    qor_pp_assert_that(decodeConsumed(page, nullRegion) == 4).isTrue();

    // Pointer above the maximum (1237576): unmapped, consume all four units.
    const std::vector< char8_t > aboveMax = {
        static_cast< char8_t >(0xE3), static_cast< char8_t >(0x32),
        static_cast< char8_t >(0x9A), static_cast< char8_t >(0x36),
    };
    qor_pp_assert_that(decodeUnits(page, aboveMax).Value() == Sentinel).isTrue();
    qor_pp_assert_that(decodeConsumed(page, aboveMax) == 4).isTrue();

    // Invalid trail bytes (0x00-0x2F, 0x3A-0x3F, 0x7F): resynchronise at the
    // trail byte (consume the lead only).
    const uint32_t invalidTrails[] = { 0x7F, 0x3F, 0x2F, 0x00 };
    for(uint32_t trail : invalidTrails)
    {
        const std::vector< char8_t > pair = { static_cast< char8_t >(0x81), static_cast< char8_t >(trail) };
        qor_pp_assert_that(decodeUnits(page, pair).Value() == Sentinel).isTrue();
        qor_pp_assert_that(decodeConsumed(page, pair) == 1).isTrue();
    }

    // Invalid leads: 0x00 (excluded), 0x80 (deviation - invalid here), 0xFF.
    const uint32_t invalidLeads[] = { 0x00, 0x80, 0xFF };
    for(uint32_t lead : invalidLeads)
    {
        const std::vector< char8_t > unit = { static_cast< char8_t >(lead) };
        qor_pp_assert_that(decodeUnits(page, unit).Value() == Sentinel).isTrue();
        qor_pp_assert_that(decodeConsumed(page, unit) == 1).isTrue();
    }

    // No input: sentinel, available unchanged.
    const char8_t* chars = nullptr;
    size_t available = 0;
    const CodePoint cpEmpty = page.Decode(chars, available);
    qor_pp_assert_that(cpEmpty.Value() == Sentinel).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(gb18030EncodeRejectsUnmappedCodePoints)
{
    // Encode rejects code points that are not in the mapping and do not
    // round-trip: U+0000 (excluded), the surrogate halves, code points beyond
    // U+10FFFF, and the nineteen private-use code points the WHATWG encoder
    // maps through its asymmetric side table (which this codec does not
    // implement, because they would not round-trip).
    GB18030CodePage page;

    std::vector< char8_t > units;

    const bool null = codepage_harness::EncodeCodePoint(page, 0x0000, units);
    qor_pp_assert_that(null == false).isTrue();

    const bool lowSurrogate = codepage_harness::EncodeCodePoint(page, 0xD800, units);
    qor_pp_assert_that(lowSurrogate == false).isTrue();

    const bool highSurrogate = codepage_harness::EncodeCodePoint(page, 0xDFFF, units);
    qor_pp_assert_that(highSurrogate == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x110000, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();

    // Side-table code points: U+E5E5, U+E78D-U+E796, U+E81E, U+E826, U+E82B,
    // U+E82C, U+E832, U+E843, U+E854, U+E864.
    const uint32_t sideTable[] = {
        0xE5E5, 0xE78D, 0xE78E, 0xE78F, 0xE790, 0xE791, 0xE792, 0xE793,
        0xE794, 0xE795, 0xE796, 0xE81E, 0xE826, 0xE82B, 0xE82C, 0xE832,
        0xE843, 0xE854, 0xE864,
    };
    for(uint32_t cp : sideTable)
    {
        const bool rejected = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(rejected == false).isTrue();
    }
}

qor_pp_test_case(gb18030EncodeNeedsCorrectUnits)
{
    GB18030CodePage page;

    // ASCII needs one unit.
    char8_t buffer[4] = {};
    char8_t* space = buffer;
    size_t available = 1;
    const bool ascii = page.Encode(CodePoint(0x41), space, available);
    qor_pp_assert_that(ascii == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0x41).isTrue();

    // A two-byte code point needs two units.
    space = buffer;
    available = 1;
    const bool twoTooSmall = page.Encode(CodePoint(0x4E02), space, available);
    qor_pp_assert_that(twoTooSmall == false).isTrue();
    qor_pp_assert_that(available == 1).isTrue();
    qor_pp_assert_that(space == buffer).isTrue();

    available = 2;
    const bool twoFits = page.Encode(CodePoint(0x4E02), space, available);
    qor_pp_assert_that(twoFits == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0x40).isTrue();

    // A four-byte code point needs four units.
    space = buffer;
    available = 3;
    const bool fourTooSmall = page.Encode(CodePoint(0x10000), space, available);
    qor_pp_assert_that(fourTooSmall == false).isTrue();
    qor_pp_assert_that(available == 3).isTrue();
    qor_pp_assert_that(space == buffer).isTrue();

    available = 4;
    const bool fourFits = page.Encode(CodePoint(0x10000), space, available);
    qor_pp_assert_that(fourFits == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0x90).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0x30).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[2]) == 0x81).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[3]) == 0x30).isTrue();
}