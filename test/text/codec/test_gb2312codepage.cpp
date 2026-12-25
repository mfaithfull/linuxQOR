// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/gb2312.h"
#include "src/qor/essentials/text/codec/codepages/gb231280.h"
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

qor_pp_test_case(gb2312RegistryCoversMibNameMimeAndAliases)
{
    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(
        Mib::GB2312, "GB2312", "GB2312",
        std::vector< std::string >{ "csGB2312" })).isTrue();
}

qor_pp_test_case(gb2312AndGB231280ResolveToDifferentInstancesButShareOneTable)
{
    // Twin policy: MIB 2025 (GB2312) and MIB 57 (GB_2312-80) are two
    // registrations of one transform sharing ONE generated table
    // (tables/gb2312.h). The IANA registry ties them (MIB 2025's note "See GB
    // 2312-80"; WHATWG labels GBK with gb2312/gb_2312-80). They must resolve
    // to distinct instances, and the two instances must behave identically on
    // the same bytes (same table).
    CodePageRegistry* registry = TheCodePageRegistry();

    AbstractCharacterCodec< char8_t >* by2025 = registry->GetCodePage(Mib::GB2312);
    AbstractCharacterCodec< char8_t >* by57 = registry->GetCodePage(Mib::ISO58GB231280);

    qor_pp_assert_that(by2025 != nullptr).isTrue();
    qor_pp_assert_that(by57 != nullptr).isTrue();
    qor_pp_assert_that(by2025 != by57).isTrue();

    // Same table bytes: identical decode and encode behaviour.
    GB2312CodePage page2025;
    GB231280CodePage page57;

    const char8_t pair[2] = { static_cast< char8_t >(0xB0), static_cast< char8_t >(0xA1) };
    const char8_t* chars = pair;
    size_t available = 2;
    const CodePoint cp2025 = page2025.Decode(chars, available);

    chars = pair;
    available = 2;
    const CodePoint cp57 = page57.Decode(chars, available);

    qor_pp_assert_that(cp2025.Value() == cp57.Value()).isTrue();
    qor_pp_assert_that(cp2025.Value() == 0x554A).isTrue();

    std::vector< char8_t > units2025;
    std::vector< char8_t > units57;
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page2025, 0x554A, units2025)).isTrue();
    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page57, 0x554A, units57)).isTrue();
    qor_pp_assert_that(units2025 == units57).isTrue();
}

qor_pp_test_case(gb2312RoundTripsMappedSingleByteDomain)
{
    // Twin of GB_2312-80: same table, same framing. Single-byte domain:
    // 0x01-0x7F ASCII identity; 0x00 excluded; 0x80-0xA0 and 0xF8-0xFF invalid
    // leads; 0xA1-0xF7 two-byte leads (a lone byte is truncated).
    GB2312CodePage page;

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

    const char8_t nullByte[1] = { static_cast< char8_t >(0x00) };
    const char8_t* chars = nullByte;
    size_t available = 1;
    qor_pp_assert_that(page.Decode(chars, available).Value() == Sentinel).isTrue();
}

qor_pp_test_case(gb2312RoundTripsFullTwoByteDomain)
{
    // Twin of GB_2312-80: same CP936-derived table, same framing. The region
    // is injective, so the round-trip is byte-exact everywhere and the mapped
    // count is the verified region count.
    GB2312CodePage page;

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

qor_pp_test_case(gb2312MatchesUnicodeTableGoldens)
{
    // Twin goldens: the same bytes as the GB_2312-80 goldens (same table, same
    // framing) asserted under the MIB 2025 registration - U+3000 at 0xA1A1,
    // U+554A at 0xB0A1, U+9F44 at 0xF7FE, U+00B7 at 0xA1A4, U+2014 at 0xA1AA.
    GB2312CodePage page;

    const char8_t ideographicSpace[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA1) };
    const char8_t* chars = ideographicSpace;
    size_t available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x3000).isTrue();

    const char8_t firstHanzi[2] = { static_cast< char8_t >(0xB0), static_cast< char8_t >(0xA1) };
    chars = firstHanzi;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x554A).isTrue();

    const char8_t lastCode[2] = { static_cast< char8_t >(0xF7), static_cast< char8_t >(0xFE) };
    chars = lastCode;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x9F44).isTrue();

    const char8_t middleDot[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xA4) };
    chars = middleDot;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x00B7).isTrue();

    const char8_t emDash[2] = { static_cast< char8_t >(0xA1), static_cast< char8_t >(0xAA) };
    chars = emDash;
    available = 2;
    qor_pp_assert_that(page.Decode(chars, available).Value() == 0x2014).isTrue();

    std::vector< char8_t > units;

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x3000, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xA1).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x554A, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xA1).isTrue();

    qor_pp_assert_that(codepage_harness::EncodeCodePoint(page, 0x9F44, units)).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[0]) == 0xF7).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(units[1]) == 0xFE).isTrue();
}

qor_pp_test_case(gb2312ReturnsSentinelOnTruncatedAndInvalidInput)
{
    GB2312CodePage page;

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

qor_pp_test_case(gb2312EncodeRejectsUnmappedCodePoints)
{
    GB2312CodePage page;

    std::vector< char8_t > units;

    const bool control = codepage_harness::EncodeCodePoint(page, 0x0080, units);
    qor_pp_assert_that(control == false).isTrue();

    const bool nbsp = codepage_harness::EncodeCodePoint(page, 0x00A0, units);
    qor_pp_assert_that(nbsp == false).isTrue();

    const bool beyond = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);
    qor_pp_assert_that(beyond == false).isTrue();
    qor_pp_assert_that(units.empty()).isTrue();
}

qor_pp_test_case(gb2312EncodeNeedsTwoUnitsForDoubleByteCodePoint)
{
    GB2312CodePage page;

    char8_t buffer[2] = {};
    char8_t* space = buffer;
    size_t available = 1;

    const bool tooSmall = page.Encode(CodePoint(0x554A), space, available);
    qor_pp_assert_that(tooSmall == false).isTrue();
    qor_pp_assert_that(available == 1).isTrue();
    qor_pp_assert_that(space == buffer).isTrue();

    available = 2;
    const bool fits = page.Encode(CodePoint(0x554A), space, available);
    qor_pp_assert_that(fits == true).isTrue();
    qor_pp_assert_that(available == 0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[0]) == 0xB0).isTrue();
    qor_pp_assert_that(static_cast< uint32_t >(buffer[1]) == 0xA1).isTrue();
}