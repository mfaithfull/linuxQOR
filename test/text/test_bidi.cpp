// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Tests for qor_bidi: the UCD BIDI_CLASS ordinal pin, the P2/P3 paragraph
// level (auto-detection, explicit override, isolate skip), the X1-X8
// explicit-level pass (embedding/override/isolate nesting, PDF/PDI termination,
// depth clamp, overflow isolates, unmatched terminators), weak/neutral/isolate
// resolution, and the L1-L4 visual ordering (level-run reversal and mirroring).

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string_view>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"
#include "src/qor/essentials/text/bidi/api.h"

using namespace qor;
using namespace qor::test;
using namespace qor::bidi;

qor_pp_test_case(bidiClassOrdinalMappingPinsUcdNames)
{
    qor::unicode::UCDFunctions ucd;
    static const char* Expected[23] =
    {
        "AL", "AN", "B", "BN", "CS", "EN", "ES", "ET", "FSI", "L", "LRE", "LRI",
        "LRO", "NSM", "ON", "PDF", "PDI", "R", "RLE", "RLI", "RLO", "S", "WS",
    };
    for (uint32_t Ordinal = 0; Ordinal < 23; ++Ordinal)
    {
        const char* Name = ucd.property_value_name(qor::unicode::unicode_property_t::BIDI_CLASS, Ordinal);
        qor_pp_assert_that(Name != nullptr).isTrue();
        qor_pp_assert_that(std::string_view(Name) == std::string_view(Expected[Ordinal])).isTrue();
    }
}

qor_pp_test_case(paragraphLevelDetectsLeftToRight)
{
    const int Utf32[] = {'H', 'e', 'l', 'l', 'o'};
    qor_pp_assert_that(BidiResolver::ParagraphLevel(Utf32, 5, -1) == 0).isTrue();
}

qor_pp_test_case(paragraphLevelDetectsRightToLeft)
{
    const int Utf32[] = {0x05D0, 0x05DC};
    qor_pp_assert_that(BidiResolver::ParagraphLevel(Utf32, 2, -1) == 1).isTrue();
}

qor_pp_test_case(paragraphLevelDetectsArabicAsRightToLeft)
{
    const int Utf32[] = {0x0627};
    qor_pp_assert_that(BidiResolver::ParagraphLevel(Utf32, 1, -1) == 1).isTrue();
}

qor_pp_test_case(paragraphLevelExplicitOverrideWins)
{
    const int Utf32[] = {'H', 'e', 'l', 'l', 'o'};
    qor_pp_assert_that(BidiResolver::ParagraphLevel(Utf32, 5, 1) == 1).isTrue();
    qor_pp_assert_that(BidiResolver::ParagraphLevel(Utf32, 5, 0) == 0).isTrue();
}

qor_pp_test_case(paragraphLevelSkipsIsolateContent)
{
    const int Utf32[] = {0x2067, 0x05D0, 0x05DC, 0x2069, 'H', 'i'};
    qor_pp_assert_that(BidiResolver::ParagraphLevel(Utf32, 6, -1) == 0).isTrue();
}

qor_pp_test_case(explicitLevelsEmbeddingNestAndPdfPopPops)
{
    // 'a' RLE 'b' LRE 'c' PDF PDF 'd' at paragraph level 0: RLE opens 1, LRE
    // opens 2; the first PDF pops 2, the second pops 1. Resolved levels: 'b'
    // sits inside the RLE at odd explicit level 1, so I2 lifts it to 2; 'c'
    // inside the LRE at even level 2 stays; the PDFs bring 'd' back to 0.
    const int Utf32[] = {'a', 0x202B, 'b', 0x202A, 'c', 0x202C, 0x202C, 'd'};
    static const uint8_t Expected[] = {0, 0, 2, 1, 2, 1, 0, 0};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 8, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(explicitLevelsOverrideNestsAndPdfPopsOne)
{
    // 'a' RLO 'b' LRO 'c' PDF 'd': RLO opens 1 (RTL override), LRO opens 2;
    // the PDF pops only LRO, so 'd' stays inside the RLO scope at level 1.
    const int Utf32[] = {'a', 0x202E, 'b', 0x202D, 'c', 0x202C, 'd'};
    static const uint8_t Expected[] = {0, 0, 1, 1, 2, 1, 1};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 7, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(explicitLevelsIsolatesNestAndPdiCloses)
{
    // 'a' LRI 'b' RLI 'c' PDI PDI 'd': LRI opens 2, RLI opens 3; the first PDI
    // closes the RLI (level 2), the second closes the LRI (level 0). The
    // isolates and PDIs resolve to L under N1 and stay at their even levels;
    // 'c' inside the RLI at odd explicit level 3 is lifted to 4 by I2.
    const int Utf32[] = {'a', 0x2066, 'b', 0x2067, 'c', 0x2069, 0x2069, 'd'};
    static const uint8_t Expected[] = {0, 0, 2, 2, 4, 2, 0, 0};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 8, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(explicitLevelsFsiTreatsLeftToRightSpanAsLri)
{
    // 'a' FSI 'b' 'c' PDI 'd': the FSI span is LTR, so P2/P3 give 0 and the
    // FSI behaves as an LRI opening level 2.
    const int Utf32[] = {'a', 0x2068, 'b', 'c', 0x2069, 'd'};
    static const uint8_t Expected[] = {0, 0, 2, 2, 0, 0};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 6, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(explicitLevelsFsiTreatsRightToLeftSpanAsRli)
{
    // FSI <Hebrew> PDI 'a': the FSI span is RTL, so P2/P3 give 1 and the FSI
    // behaves as an RLI opening level 1. The explicit paragraph level does not
    // influence FSI resolution (HL1 exclusion).
    const int Utf32[] = {0x2068, 0x05D0, 0x05DC, 0x2069, 'a'};
    static const uint8_t Expected[] = {0, 1, 1, 0, 0};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 5, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(explicitLevelsDepthLimitClampsAtMaxDepth)
{
    // 70 RLEs at paragraph level 0: RLE k opens 2k+1 while valid, so RLE 62
    // reaches 123 and pushes 125; every later RLE overflows the depth limit and
    // stays at 125. The trailing 'a' sits at odd level 125, so I2 lifts it to
    // 126 (max_depth+1, which I1/I2 may reach). The RLEs themselves never exceed
    // MAX_DEPTH (125).
    std::vector<int> Utf32(70, 0x202B);
    Utf32.push_back('a');
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32.data(), 71, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == 71).isTrue();
    qor_pp_assert_that(Levels[62] == 123).isTrue();
    qor_pp_assert_that(Levels[63] == 125).isTrue();
    qor_pp_assert_that(Levels[69] == 125).isTrue();
    qor_pp_assert_that(Levels[70] == 126).isTrue();
    for (size_t i = 0; i < 70; ++i)
    {
        qor_pp_assert_that(Levels[i] <= 125).isTrue();
    }
}

qor_pp_test_case(explicitLevelsOverflowIsolatePdiDoesNotPop)
{
    // 63 LRIs at paragraph level 0: LRI k opens 2k+2 while valid, so LRI 61
    // reaches 124 and LRI 62 overflows (overflow isolate count 1). The PDI then
    // decrements the overflow isolate count instead of popping the stack, so 'b'
    // stays at 124 rather than dropping to the entry below.
    std::vector<int> Utf32(63, 0x2066);
    Utf32.push_back('a');
    Utf32.push_back(0x2069);
    Utf32.push_back('b');
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32.data(), 66, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == 66).isTrue();
    qor_pp_assert_that(Levels[62] == 124).isTrue();
    qor_pp_assert_that(Levels[63] == 124).isTrue();
    qor_pp_assert_that(Levels[64] == 124).isTrue();
    qor_pp_assert_that(Levels[65] == 124).isTrue();
}

qor_pp_test_case(explicitLevelsUnmatchedPdfAndPdiAreIgnored)
{
    // 'a' PDF 'b' PDI 'c': the PDF matches no embedding (stack has only the
    // paragraph entry) and the PDI matches no isolate, so all levels stay 0 and
    // nothing crashes.
    const int Utf32[] = {'a', 0x202C, 'b', 0x2069, 'c'};
    static const uint8_t Expected[] = {0, 0, 0, 0, 0};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 5, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(weakTypesHebrewThenEuropeanDigitInLtr)
{
    // 'א' (Hebrew, strong R) then '1' (EN), LTR paragraph 0. I1 lifts the R by
    // one level and the EN by two: 'א' -> 1, '1' -> 2. (Hebrew is R, not AL, so
    // W2 does not fire; the digit stays EN and still lifts by two.)
    const int Utf32[] = {0x05D0, '1'};
    static const uint8_t Expected[] = {1, 2};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 2, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(weakTypesEuropeanDigitAloneInLtrTakesLeftToRight)
{
    // '1' (EN) alone in an LTR paragraph: W7 finds sos = L and turns the EN
    // into L; I1 leaves L at the even level.
    const int Utf32[] = {'1'};
    static const uint8_t Expected[] = {0};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 1, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == 1).isTrue();
    qor_pp_assert_that(Levels[0] == 0).isTrue();
}

qor_pp_test_case(weakTypesEuropeanDigitAloneInRtlTakesOddLevel)
{
    // '1' (EN) alone in an RTL paragraph: W7 finds sos = R (not L), so the EN
    // stays EN; I2 lifts EN by one on the odd level.
    const int Utf32[] = {'1'};
    static const uint8_t Expected[] = {2};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 1, Levels, nullptr, 1);
    qor_pp_assert_that(Levels.size() == 1).isTrue();
    qor_pp_assert_that(Levels[0] == 2).isTrue();
}

qor_pp_test_case(neutralBetweenSameStrongTakesThatDirectionInRtl)
{
    // 'a' WS 'b' (L WS L) in an RTL paragraph: N1 resolves the WS to L (both
    // sides L); I2 lifts L by one on the odd level, so the neutral lands at 2
    // rather than the N2 embedding level 1.
    const int Utf32[] = {'a', ' ', 'b'};
    static const uint8_t Expected[] = {2, 2, 2};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 3, Levels, nullptr, 1);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(neutralBetweenOpposingStrongTakesEmbeddingDirectionInRtl)
{
    // 'a' WS 'א' (L WS R) in an RTL paragraph: the WS sides conflict, so N2
    // gives it the embedding direction R, which I2 leaves at the odd level 1;
    // the leading L rises to 2.
    const int Utf32[] = {'a', ' ', 0x05D0};
    static const uint8_t Expected[] = {2, 1, 1};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 3, Levels, nullptr, 1);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(nonSpacingMarkTakesPrecedingTypeInRtl)
{
    // 'a' + U+0300 (NSM) in an RTL paragraph: W1 resolves the NSM to the
    // preceding L; I2 lifts L by one on the odd level, so the mark lands at 2
    // rather than staying at the embedding level 1.
    const int Utf32[] = {'a', 0x0300};
    static const uint8_t Expected[] = {2, 2};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 2, Levels, nullptr, 1);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(bracketPairResolvesUniformlyAgainstEnclosedOpposite)
{
    // 'a' [ 'א' ] 'א' in an LTR paragraph. N0 pairs the brackets and resolves
    // both to the embedding direction L (the enclosed R is opposite, but the
    // preceding context is L). The closing bracket therefore stays at level 0;
    // had it resolved individually (N1, between two R's) it would rise to 1.
    const int Utf32[] = {'a', '[', 0x05D0, ']', 0x05D0};
    static const uint8_t Expected[] = {0, 0, 1, 0, 1};
    std::vector<uint8_t> Levels;
    BidiResolver::Resolve(Utf32, 5, Levels, nullptr, 0);
    qor_pp_assert_that(Levels.size() == sizeof(Expected)).isTrue();
    for (size_t i = 0; i < sizeof(Expected); ++i)
    {
        qor_pp_assert_that(Levels[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(visualOrderReversesRightToLeftRun)
{
    // L2 reverses a pure RTL run. At paragraph level 1 the whole run sits at an
    // odd level, so the visual order is the logical order reversed. Hebrew
    // letters carry no mirror, so L4 leaves them unchanged.
    const int Utf32[] = {0x05D0, 0x05D1, 0x05D2};
    static const int Expected[] = {0x05D2, 0x05D1, 0x05D0};
    const size_t Count = sizeof(Expected) / sizeof(Expected[0]);
    std::vector<uint8_t> Levels;
    std::vector<int> VisualOrder;
    BidiResolver::Resolve(Utf32, 3, Levels, &VisualOrder, 1);
    qor_pp_assert_that(VisualOrder.size() == Count).isTrue();
    for (size_t i = 0; i < Count; ++i)
    {
        qor_pp_assert_that(VisualOrder[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(visualOrderEmbeddingReversesSubRun)
{
    // 'a' RLE (Hebrew) PDF 'd' at paragraph level 0: the RLE embedding opens an
    // odd level, so the two Hebrew characters form a reversed sub-run while 'a'
    // and 'd' stay at level 0. RLE and PDF are X9-removed, so they are absent
    // from the visual order.
    const int Utf32[] = {'a', 0x202B, 0x05D0, 0x05D1, 0x202C, 'd'};
    static const int Expected[] = {0x61, 0x05D1, 0x05D0, 0x64};
    const size_t Count = sizeof(Expected) / sizeof(Expected[0]);
    std::vector<uint8_t> Levels;
    std::vector<int> VisualOrder;
    BidiResolver::Resolve(Utf32, 6, Levels, &VisualOrder, 0);
    qor_pp_assert_that(VisualOrder.size() == Count).isTrue();
    for (size_t i = 0; i < Count; ++i)
    {
        qor_pp_assert_that(VisualOrder[i] == Expected[i]).isTrue();
    }
}

qor_pp_test_case(mirroredCodepointFlipsUnderRightToLeft)
{
    // L4 mirrors codepoints whose resolved level is odd. A lone '(' resolves to
    // the embedding direction (sos/eos); at paragraph level 1 (odd) it becomes
    // R and is mirrored to ')', while at paragraph level 0 (even) it becomes L
    // and is not mirrored.
    const int Open = '(';
    {
        std::vector<uint8_t> Levels;
        std::vector<int> VisualOrder;
        BidiResolver::Resolve(&Open, 1, Levels, &VisualOrder, 1);
        qor_pp_assert_that(VisualOrder.size() == 1).isTrue();
        qor_pp_assert_that(VisualOrder[0] == 0x29).isTrue();
    }
    {
        std::vector<uint8_t> Levels;
        std::vector<int> VisualOrder;
        BidiResolver::Resolve(&Open, 1, Levels, &VisualOrder, 0);
        qor_pp_assert_that(VisualOrder.size() == 1).isTrue();
        qor_pp_assert_that(VisualOrder[0] == 0x28).isTrue();
    }
}