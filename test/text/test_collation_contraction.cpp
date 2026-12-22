// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Unit tests for UCDFunctions::collation_contraction (UTS #10 7.2 S2.1: the
// longest contiguous DUCET match). Every sequence and weight below is taken
// verbatim from the repo's allkeys.txt (UCA/UCD 18.0.0) at
// src/qor/essentials/text/unicode/ucd/allkeys.txt. collation_contraction is a
// CONTIGUOUS table lookup only; the discontiguous non-starter skipping that
// extends a match lives in the collation driver (collation.cpp collate_position)
// and is covered by the conformance suite, not here.

#include "src/configuration/configuration.h"
#include <initializer_list>
#include <span>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"

using namespace qor;
using namespace qor::test;
using namespace qor::unicode;

namespace {

    bool ElementsAre(const std::span<const collation_weight_t>& els,
                     std::initializer_list<collation_weight_t> expected)
    {
        if (els.size() != expected.size())
        {
            return false;
        }
        size_t i = 0;
        for (const collation_weight_t& w : expected)
        {
            if (els[i].primary != w.primary || els[i].secondary != w.secondary ||
                els[i].tertiary != w.tertiary)
            {
                return false;
            }
            ++i;
        }
        return true;
    }

    unsigned int Contract(UCDFunctions& funcs, const std::vector<codepoint_t>& seq,
                          std::span<const collation_weight_t>* els)
    {
        return funcs.collation_contraction(seq.data(), (unsigned int) seq.size(), els);
    }

}

qor_pp_test_case(contractionReturnsZeroBelowTwoCodepoints)
{
    // UTS #10 7.2 S2.1: a contraction needs at least two code points. Single
    // code points are weighted through collation_elements, never here.
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> single = { 0x0FB2u };
    qor_pp_assert_that(Contract(funcs, single, &els) == 0u).isTrue();
}

qor_pp_test_case(contractionReturnsZeroForNonContractionPair)
{
    // 0061 0062 (a b) has no DUCET contraction entry, so nothing matches and
    // the elements span is left untouched.
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0061u, 0x0062u };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 0u).isTrue();
    qor_pp_assert_that(els.empty()).isTrue();
}

qor_pp_test_case(contractionFindsThaiLogicalOrderException)
{
    // allkeys.txt: 0E40 0E01 ; [.3815.0020.0002][.384F.0020.0002]
    // The Thai/Lao Logical_Order_Exception rearrangement contraction (UTS #10 6.1.1).
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0E40u, 0x0E01u };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x3815, 0x0020, 0x0002 }, { 0x384F, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionFindsLatinLWithMiddleDotEitherSpacer)
{
    // allkeys.txt: 006C 00B7 and 006C 0387 both map to
    // [.25DB.0020.0002][.0000.011F.0002] (LATIN SMALL LETTER L WITH MIDDLE DOT).
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> middot = { 0x006Cu, 0x00B7u };
    qor_pp_assert_that(Contract(funcs, middot, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x25DB, 0x0020, 0x0002 }, { 0x0000, 0x011F, 0x0002 } })).isTrue();
    std::vector<codepoint_t> ypogegrammeni = { 0x006Cu, 0x0387u };
    qor_pp_assert_that(Contract(funcs, ypogegrammeni, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x25DB, 0x0020, 0x0002 }, { 0x0000, 0x011F, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionFindsCyrillicShortI)
{
    // allkeys.txt: 0438 0306 ; [.2939.0020.0002] (CYRILLIC SMALL LETTER SHORT I)
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0438u, 0x0306u };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, { { 0x2939, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionFindsArabicAlefWithMadda)
{
    // allkeys.txt: 0627 0653 ; [.2BAE.0020.0002] (ARABIC LETTER ALEF WITH MADDA ABOVE)
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0627u, 0x0653u };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, { { 0x2BAE, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionFindsBengaliVowelSignO)
{
    // allkeys.txt: 09C7 09BE ; [.2FEE.0020.0002] (BENGALI VOWEL SIGN O)
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x09C7u, 0x09BEu };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, { { 0x2FEE, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionFindsThreeCodepointKannadaVowelOo)
{
    // allkeys.txt: 0CC6 0CC2 0CD5 ; [.3175.0020.0002] (KANNADA VOWEL SIGN OO)
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0CC6u, 0x0CC2u, 0x0CD5u };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 3u).isTrue();
    qor_pp_assert_that(ElementsAre(els, { { 0x3175, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionFindsThreeCodepointSinhalaKombuva)
{
    // allkeys.txt: 0DD9 0DCF 0DCA ; [.320E.0020.0002]
    // (SINHALA VOWEL SIGN KOMBUVA HAA DIGA AELA-PILLA)
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0DD9u, 0x0DCFu, 0x0DCAu };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 3u).isTrue();
    qor_pp_assert_that(ElementsAre(els, { { 0x320E, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionFindsTibetanWf5PrefixContractions)
{
    // UTS #10 6.7 / WF5: the 18.0 DUCET adds these prefix contractions so that a
    // longer Tibetan contraction ending in a non-starter is well-formed.
    // allkeys.txt: 0FB2 0F71 ; [.3911.0020.0002][.3927.0020.0002]
    //              0FB3 0F71 ; [.3914.0020.0002][.3927.0020.0002]
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> subjoinedRa = { 0x0FB2u, 0x0F71u };
    qor_pp_assert_that(Contract(funcs, subjoinedRa, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x3911, 0x0020, 0x0002 }, { 0x3927, 0x0020, 0x0002 } })).isTrue();
    std::vector<codepoint_t> subjoinedLa = { 0x0FB3u, 0x0F71u };
    qor_pp_assert_that(Contract(funcs, subjoinedLa, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x3914, 0x0020, 0x0002 }, { 0x3927, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionPrefersLongestMatchOverWf5Prefix)
{
    // The hard case behind the Tibetan failure. Both 0FB2 0F71 (the WF5 prefix)
    // and 0FB2 0F71 0F80 are contractions. UTS #10 7.2 S2.1 requires the LONGEST
    // contiguous match, so this must consume all three code points, not stop at
    // the two-code point prefix.
    // allkeys.txt: 0FB2 0F71 0F80 ; [.392F.0020.0002] (TIBETAN VOWEL SIGN VOCALIC RR)
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0FB2u, 0x0F71u, 0x0F80u };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 3u).isTrue();
    qor_pp_assert_that(ElementsAre(els, { { 0x392F, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionMatchesTibetanDecomposedAndPrecomposedForms)
{
    // 0F73 canonically decomposes to 0F71 0F72, so the three-code point sequence
    // and the two-code point 0FB2 0F73 carry the same weights. Both must be found.
    // allkeys.txt: 0FB2 0F71 0F72 ; [.3911.0020.0002][.3929.0020.0002]
    //              0FB2 0F73      ; [.3911.0020.0002][.3929.0020.0002]
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> decomposed = { 0x0FB2u, 0x0F71u, 0x0F72u };
    qor_pp_assert_that(Contract(funcs, decomposed, &els) == 3u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x3911, 0x0020, 0x0002 }, { 0x3929, 0x0020, 0x0002 } })).isTrue();
    std::vector<codepoint_t> precomposed = { 0x0FB2u, 0x0F73u };
    qor_pp_assert_that(Contract(funcs, precomposed, &els) == 2u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x3911, 0x0020, 0x0002 }, { 0x3929, 0x0020, 0x0002 } })).isTrue();
}

qor_pp_test_case(contractionReturnsMatchLengthNotSequenceLength)
{
    // A four-code point input whose first three form a contraction must consume
    // only those three and leave the fourth for the next position (S2.5). The
    // return value is the matched contraction length, never the input length.
    // allkeys.txt: 0FB2 0F71 0F72 ; [.3911.0020.0002][.3929.0020.0002]
    UCDFunctions funcs;
    std::span<const collation_weight_t> els;
    std::vector<codepoint_t> seq = { 0x0FB2u, 0x0F71u, 0x0F72u, 0x0061u };
    qor_pp_assert_that(Contract(funcs, seq, &els) == 3u).isTrue();
    qor_pp_assert_that(ElementsAre(els, {
        { 0x3911, 0x0020, 0x0002 }, { 0x3929, 0x0020, 0x0002 } })).isTrue();
}