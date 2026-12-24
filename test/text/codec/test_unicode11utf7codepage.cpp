// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/unicode11utf7.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;

    std::vector< char8_t > FromAscii(const std::string& text)
    {
        std::vector< char8_t > units;
        for(const char c : text)
        {
            units.push_back(static_cast< char8_t >(c));
        }
        return units;
    }
}

qor_pp_test_case(unicode11UTF7RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::Unicode11UTF7, "UNICODE-1-1-UTF-7", "UNICODE-1-1-UTF-7",
        std::vector< std::string >{ "csUnicode11UTF7" })).isTrue();
}

qor_pp_test_case(unicode11UTF7MatchesRFC1642Goldens)
{
    // RFC 1642 examples; one code point per shifted sequence (CP-3). The
    // algorithm is the in-tree RFC 2152 transform, so the goldens match the
    // UTF-7 page's '+' shifted sequences.
    Unicode11UTF7CodePage page;

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x263A, units)).isTrue();
    qor_pp_assert_that(units == FromAscii("+Jjo-")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x00A3, units)).isTrue();
    qor_pp_assert_that(units == FromAscii("+AKM-")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, '+', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("+-")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, '~', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("+AH4-")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x0000, units)).isTrue();
    qor_pp_assert_that(units == FromAscii("+AAA-")).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+Jjo-"), consumed).Value() == 0x263A).isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+AKM-"), consumed).Value() == 0x00A3).isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+-"), consumed).Value() == '+').isTrue();
    qor_pp_assert_that(consumed == 2).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+AH4-"), consumed).Value() == '~').isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+AAA-"), consumed).Value() == 0x0000).isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();
}

qor_pp_test_case(unicode11UTF7EncodesDirectCharactersUnshifted)
{
    // Set D and set O characters pass through directly; '&' is direct here
    // (unlike UTF-7-IMAP, where '&' is the shift character).
    Unicode11UTF7CodePage page;

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 'A', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("A")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, '&', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("&")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, ' ', units)).isTrue();
    qor_pp_assert_that(units == FromAscii(" ")).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("&"), consumed).Value() == '&').isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(unicode11UTF7RoundTripsSampleCodePoints)
{
    Unicode11UTF7CodePage page;

    const uint32_t samples[] = { 0x0009, 0x000A, 0x000D, 0x0020, 0x0041, 0x007E, 0x00A3, 0x263A, 0x0391, 0xAC00, 0x10000, 0x10FFFD };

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

qor_pp_test_case(unicode11UTF7RoundTripsExhaustiveScalarSpace)
{
    Unicode11UTF7CodePage page;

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

qor_pp_test_case(unicode11UTF7DocumentedLimitationMultiCodePointSequences)
{
    // RFC 2152's grouping example: +ZeVnLIqe- encodes three Han characters.
    // The CP-3 codec yields one code point per shifted sequence, so only the
    // first is returned; the rest are a documented limitation.
    Unicode11UTF7CodePage page;

    size_t consumed = 0;
    const CodePoint cp = codepage_harness::DecodeUnits(page, FromAscii("+ZeVnLIqe-"), consumed);

    qor_pp_assert_that(cp.Value() == 0x65E5).isTrue();
    qor_pp_assert_that(consumed == 10).isTrue();
}

qor_pp_test_case(unicode11UTF7ReturnsSentinelOnMalformedInput)
{
    Unicode11UTF7CodePage page;

    size_t consumed = 0;

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+"), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+\n"), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    // "+ImID": discarded trailing bits are non-zero, so the sequence is
    // ill-formed.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("+ImID"), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();

    // Bytes above 0x7F are ill-formed in UTF-7.
    std::vector< char8_t > high = { static_cast< char8_t >(0x80) };
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, high, consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(unicode11UTF7RejectsInvalidScalarValues)
{
    // The in-tree UTF-7 algorithm fails (returns false) on invalid scalar
    // values rather than substituting the replacement character — the
    // documented deviation from the transform-family substitution rule.
    Unicode11UTF7CodePage page;

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xD800, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x110000, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();
}