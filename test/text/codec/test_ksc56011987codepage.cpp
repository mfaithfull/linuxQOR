// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/ksc56011987.h"
#include "codepage_harness.h"

using namespace qor;
using namespace qor::test;

namespace
{
    constexpr uint32_t Sentinel = 0xFFFD;
}

qor_pp_test_case(ksc56011987RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::KSC56011987, "KS_C_5601-1987", "KS_C_5601-1987",
        std::vector< std::string >{ "iso-ir-149", "KS_C_5601-1989", "KSC_5601", "korean", "csKSC56011987" })).isTrue();
}

qor_pp_test_case(ksc56011987AndEUCKRResolveToDifferentInstances)
{
    // Twin policy: MIB 36 and MIB 38 are two registrations of one transform
    // (same table, same framing) - they must resolve to distinct instances.
    CodePageRegistry* registry = TheCodePageRegistry();

    AbstractCharacterCodec< char8_t >* byKsc = registry->GetCodePage(Mib::KSC56011987);
    AbstractCharacterCodec< char8_t >* byEukr = registry->GetCodePage(Mib::EUCKR);

    qor_pp_assert_that(byKsc != nullptr).isTrue();
    qor_pp_assert_that(byEukr != nullptr).isTrue();
    qor_pp_assert_that(byKsc != byEukr).isTrue();
}

qor_pp_test_case(ksc56011987RoundTripsAsciiRange)
{
    KSC56011987CodePage page;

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
}

qor_pp_test_case(ksc56011987RoundTripsFullTwoByteDomain)
{
    // Twin of EUC-KR: same KSX1001 table, same coordinate + 0x8080 framing.
    // Each mapped pair decodes to a code point that re-encodes byte-exactly
    // (injective) and re-decodes to itself.
    KSC56011987CodePage page;

    uint32_t mappedCount = 0;

    for(uint32_t lead = 0xA1; lead <= 0xFD; ++lead)
    {
        for(uint32_t trail = 0xA1; trail <= 0xFE; ++trail)
        {
            const char8_t pair[2] = { static_cast< char8_t >(lead), static_cast< char8_t >(trail) };
            const char8_t* chars = pair;
            size_t available = 2;

            const CodePoint cp = page.Decode(chars, available);

            if(cp.Value() == Sentinel)
            {
                continue;
            }

            qor_pp_assert_that(chars - pair == 2).isTrue();
            ++mappedCount;

            std::vector< char8_t > units;
            qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, cp.Value(), units)).isTrue();
            qor_pp_assert_that(units.size() == 2).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[0]) == lead).isTrue();
            qor_pp_assert_that(static_cast< uint32_t >(units[1]) == trail).isTrue();

            size_t consumed = 0;
            const CodePoint redecoded = codepage_harness::DecodeUnits(page, units, consumed);
            qor_pp_assert_that(redecoded.Value() == cp.Value()).isTrue();
            qor_pp_assert_that(consumed == 2).isTrue();
        }
    }

    qor_pp_assert_that(mappedCount == 8224).isTrue();
}

qor_pp_test_case(ksc56011987MatchesUnicodeTableGoldens)
{
    // Twin goldens: the same bytes as the EUC-KR goldens (same table, same
    // framing) asserted under the MIB 36 registration - U+3000 at 0xA1A1,
    // U+AC00 (HANGUL SYLLABLE KIYEOK-A) at 0xB0A1.
    KSC56011987CodePage page;

    const char8_t ideographicSpace[2] = { 0xA1, 0xA1 };
    const char8_t* chars = ideographicSpace;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();

    const char8_t kiyeokA[2] = { 0xB0, 0xA1 };
    chars = kiyeokA;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0xAC00).isTrue();

    std::vector< char8_t > units;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0xAC00, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();
}

qor_pp_test_case(ksc56011987ReturnsSentinelOnTruncatedAndInvalidInput)
{
    KSC56011987CodePage page;

    const char8_t loneLead[1] = { static_cast< char8_t >(0xB0) };
    const char8_t* chars = loneLead;
    size_t available = 1;
    const CodePoint cp = page.Decode(chars, available);
    qor_pp_assert_that(cp.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - loneLead == 1).isTrue();

    const char8_t lowTrail[2] = { static_cast< char8_t >(0xB0), static_cast< char8_t >(0x41) };
    chars = lowTrail;
    available = 2;
    const CodePoint cpLowTrail = page.Decode(chars, available);
    qor_pp_assert_that(cpLowTrail.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - lowTrail == 1).isTrue();

    const char8_t outOfRange[2] = { static_cast< char8_t >(0xFF), static_cast< char8_t >(0xA1) };
    chars = outOfRange;
    available = 2;
    const CodePoint cpRange = page.Decode(chars, available);
    qor_pp_assert_that(cpRange.Value() == Sentinel).isTrue();
    qor_pp_assert_that(chars - outOfRange == 1).isTrue();

    chars = nullptr;
    available = 0;
    const CodePoint cpEmpty = page.Decode(chars, available);
    qor_pp_assert_that(cpEmpty.Value() == Sentinel).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
}

qor_pp_test_case(ksc56011987EncodeRejectsUnmappedCodePoints)
{
    KSC56011987CodePage page;

    std::vector< char8_t > units;

    const bool control = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(control == false).isTrue();

    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}