// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/utf7imap.h"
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

qor_pp_test_case(utf7IMAPRegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::UTF7IMAP, "UTF-7-IMAP", "UTF-7-IMAP",
        std::vector< std::string >{ "csUTF7IMAP" })).isTrue();
}

qor_pp_test_case(utf7IMAPMatchesRFC3501Goldens)
{
    // RFC 3501 §5.1.3: '&' shift character, "&-" literal, ',' in the base64
    // alphabet. One code point per shifted sequence (CP-3).
    UTF7IMAPCodePage page;

    std::vector< char8_t > units;

    // "&-" encodes '&'.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, '&', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("&-")).isTrue();

    // "&Jjo-" encodes U+263A.
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x263A, units)).isTrue();
    qor_pp_assert_that(units == FromAscii("&Jjo-")).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("&-"), consumed).Value() == '&').isTrue();
    qor_pp_assert_that(consumed == 2).isTrue();

    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("&Jjo-"), consumed).Value() == 0x263A).isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();
}

qor_pp_test_case(utf7IMAPDocumentedLimitationMultiCodePointSequences)
{
    // RFC 3501's own example "&U,BTFw-" encodes two code points (U+53F0,
    // U+5317) in one run. The CP-3 codec returns the first and consumes the
    // whole run — a documented limitation, not a statefulness problem.
    UTF7IMAPCodePage page;

    size_t consumed = 0;
    const CodePoint cp = codepage_harness::DecodeUnits(page, FromAscii("&U,BTFw-"), consumed);

    qor_pp_assert_that(cp.Value() == 0x53F0).isTrue();
    qor_pp_assert_that(consumed == 8).isTrue();
}

qor_pp_test_case(utf7IMAPDirectSetAndShiftEncodedControls)
{
    // Direct set: printable ASCII 0x20-0x25 and 0x27-0x7E. '&' is the shift
    // character; tab, LF and CR are not direct and shift-encode.
    UTF7IMAPCodePage page;

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 'A', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("A")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, '+', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("+")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, ',', units)).isTrue();
    qor_pp_assert_that(units == FromAscii(",")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, ' ', units)).isTrue();
    qor_pp_assert_that(units == FromAscii(" ")).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, '~', units)).isTrue();
    qor_pp_assert_that(units == FromAscii("~")).isTrue();

    // Tab (0x09) is not direct: UTF-16BE 0009 base64-encodes to "AAk".
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x09, units)).isTrue();
    qor_pp_assert_that(units == FromAscii("&AAk-")).isTrue();

    size_t consumed = 0;
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("&AAk-"), consumed).Value() == 0x09).isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();
}

qor_pp_test_case(utf7IMAPRoundTripsSampleCodePoints)
{
    UTF7IMAPCodePage page;

    const uint32_t samples[] = { 0x0009, 0x000A, 0x000D, 0x0020, 0x0026, 0x0041, 0x007E, 0x00A3, 0x263A, 0x0391, 0xAC00, 0x10000, 0x10FFFD };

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

qor_pp_test_case(utf7IMAPRoundTripsExhaustiveScalarSpace)
{
    UTF7IMAPCodePage page;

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

qor_pp_test_case(utf7IMAPReturnsSentinelOnMalformedInput)
{
    UTF7IMAPCodePage page;

    size_t consumed = 0;

    // Truncated shift character.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("&"), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    // '&' followed by a character outside set B and not '-'.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("&\n"), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();

    // "&ImID": discarded trailing bits are non-zero, so ill-formed.
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, FromAscii("&ImID"), consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 5).isTrue();

    // Bytes above 0x7F are ill-formed in UTF-7-IMAP.
    std::vector< char8_t > high = { static_cast< char8_t >(0x80) };
    qor_pp_assert_that(codepage_harness::DecodeUnits(page, high, consumed).Value() == Sentinel).isTrue();
    qor_pp_assert_that(consumed == 1).isTrue();
}

qor_pp_test_case(utf7IMAPRejectsInvalidScalarValues)
{
    // The in-tree UTF-7 algorithm fails (returns false) on invalid scalar
    // values rather than substituting the replacement character — the
    // documented deviation from the transform-family substitution rule.
    UTF7IMAPCodePage page;

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xD800, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x110000, units)).isFalse();
    qor_pp_assert_that(units.empty()).isTrue();
}