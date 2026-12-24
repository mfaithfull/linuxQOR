// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/cesu8.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;

    std::vector< char8_t > FromBytes(const std::vector< uint8_t >& values)
    {
        std::vector< char8_t > units;
        for(const uint8_t value : values)
        {
            units.push_back(static_cast< char8_t >(value));
        }
        return units;
    }

    std::vector< uint32_t > ToBytes(const std::vector< char8_t >& units)
    {
        std::vector< uint32_t > bytes;
        for(const char8_t unit : units)
        {
            bytes.push_back(static_cast< uint8_t >(unit));
        }
        return bytes;
    }

    bool BytesEqual(const std::vector< uint32_t >& a, const std::vector< uint32_t >& b)
    {
        if(a.size() != b.size())
        {
            return false;
        }
        for(size_t i = 0; i < a.size(); ++i)
        {
            if(a[i] != b[i])
            {
                return false;
            }
        }
        return true;
    }
}

qor_pp_test_case(cesu8RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::CESU8, "CESU-8", "CESU-8",
        std::vector< std::string >{ "csCESU8", "csCESU-8" })).isTrue();
}

qor_pp_test_case(cesu8MatchesTR26Goldens)
{
    // Unicode TR #26: CESU-8 encodes each UTF-16 code unit as UTF-8. An
    // astral value becomes two 3-byte surrogate-half sequences (no 4-byte
    // sequences); a BMP value uses standard UTF-8 arithmetic.
    CESU8CodePage page;

    std::vector< char8_t > units;

    // U+12345 -> high half U+D808 (ED A0 88), low half U+DF45 (ED BD 85).
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x12345, units)).isTrue();
    qor_pp_assert_that(BytesEqual(ToBytes(units), std::vector< uint32_t >{ 0xED, 0xA0, 0x88, 0xED, 0xBD, 0x85 })).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == 0x12345).isTrue();
    qor_pp_assert_that(consumed == 6).isTrue();

    // U+00A9 -> C2 A9 (two-byte UTF-8).
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00A9, units)).isTrue();
    qor_pp_assert_that(BytesEqual(ToBytes(units), std::vector< uint32_t >{ 0xC2, 0xA9 })).isTrue();

    size_t consumed2 = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed2).Value() == 0x00A9).isTrue();
    qor_pp_assert_that(consumed2 == 2).isTrue();

    // U+0041 -> 41 (one byte).
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0041, units)).isTrue();
    qor_pp_assert_that(BytesEqual(ToBytes(units), std::vector< uint32_t >{ 0x41 })).isTrue();
}

qor_pp_test_case(cesu8RoundTripsSampleCodePoints)
{
    CESU8CodePage page;

    const uint32_t samples[] = { 0x0000, 0x0041, 0x007F, 0x0080, 0x07FF, 0x0800, 0x0391, 0x263A, 0xAC00, 0xD7FF, 0xE000, 0xFFFF, 0x10000, 0x12345, 0x1F600, 0x10FFFD };

    for(const uint32_t cp : samples)
    {
        std::vector< char8_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(ok).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == units.size()).isTrue();
    }
}

qor_pp_test_case(cesu8RoundTripsExhaustiveScalarSpace)
{
    CESU8CodePage page;

    for(uint32_t cp = 0; cp <= 0x10FFFF; ++cp)
    {
        if(cp >= 0xD800 && cp <= 0xDFFF)
        {
            continue;
        }

        std::vector< char8_t > units;
        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);
        qor_pp_assert_that(ok).isTrue();

        size_t consumed = 0;
        const CodePoint decoded = codepage_harness::DecodeUnits(page, units, consumed);
        qor_pp_assert_that(decoded.Value() == cp).isTrue();
        qor_pp_assert_that(consumed == units.size()).isTrue();
    }
}

qor_pp_test_case(cesu8ReturnsReplacementForInvalidScalarValues)
{
    // Invalid scalar inputs (lone surrogate code points, values above
    // 0x10FFFF) encode as the replacement character U+FFFD (EF BF BD).
    CESU8CodePage page;

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xD800, units)).isTrue();
    qor_pp_assert_that(BytesEqual(ToBytes(units), std::vector< uint32_t >{ 0xEF, 0xBF, 0xBD })).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x110000, units)).isTrue();
    qor_pp_assert_that(BytesEqual(ToBytes(units), std::vector< uint32_t >{ 0xEF, 0xBF, 0xBD })).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, units, consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 3).isTrue();
}

qor_pp_test_case(cesu8ReturnsSentinelForLoneSurrogateSequences)
{
    // A surrogate half with no valid partner is a lone surrogate: sentinel,
    // consuming the whole 3-byte sequence.
    CESU8CodePage page;

    size_t consumed = 0;

    // ED A0 80 = high half U+D800 alone.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromBytes({ 0xED, 0xA0, 0x80 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 3).isTrue();

    // ED B0 80 = low half U+DC00 alone.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromBytes({ 0xED, 0xB0, 0x80 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 3).isTrue();
}

qor_pp_test_case(cesu8RejectsFourByteSequences)
{
    // CESU-8 has no 4-byte sequences: a 0xF0 lead byte is invalid and
    // consumes one byte (the UTF-8 4-byte form of U+1F600 is not CESU-8).
    CESU8CodePage page;

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromBytes({ 0xF0, 0x9F, 0x98, 0x80 }), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(cesu8ReturnsSentinelForEmptyInput)
{
    CESU8CodePage page;

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromBytes(std::vector< uint8_t >{}), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 0).isTrue();
}