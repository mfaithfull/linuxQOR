// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <string>
#include <vector>
#include <cstdio>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/unicode/collation.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"

using namespace qor;
using namespace qor::test;
using namespace qor::unicode;

static std::vector<codepoint_t> Input(std::initializer_list<unsigned int> cps)
{
    std::vector<codepoint_t> out;
    out.reserve(cps.size());
    for (unsigned int c : cps) out.push_back((codepoint_t) c);
    return out;
}

static std::vector<uint16_t> Weights(std::initializer_list<unsigned int> ws)
{
    std::vector<uint16_t> out;
    out.reserve(ws.size());
    for (unsigned int w : ws) out.push_back((uint16_t) w);
    return out;
}

static std::vector<uint16_t> KeyOf(const std::vector<codepoint_t>& in)
{
    std::vector<uint16_t> key;
    CollationSortKey(key, in);
    return key;
}

qor_pp_test_case(sortKeyPinsTheLevelStructure)
{
    // allkeys.txt: 0061 ; [.2485.0020.0002]. UTS #10 7.3 S3.2: the level
    // separator 0000 precedes level 2 and level 3.
    qor_pp_assert_that(KeyOf(Input({0x0061u})) ==
        Weights({0x2485u, 0x0000u, 0x0020u, 0x0000u, 0x0002u})).isTrue();
}

qor_pp_test_case(sortKeyOrdersBaseLettersAtLevelOne)
{
    // allkeys.txt: 0061 ; [.2485.0020.0002] and 005A ; [.27C3.0020.0008]:
    // U+0061 sorts before U+005A at level 1 against the codepoint order.
    qor_pp_assert_that(KeyOf(Input({0x0061u}))[0] < KeyOf(Input({0x005Au}))[0]).isTrue();
}

qor_pp_test_case(sortKeyOrdersAccentsAtLevelTwo)
{
    // allkeys.txt: 006F ; [.2650.0020.0002] and 00F4 ; [.2650.0020.0002][.0000.0027.0002].
    // U+00F4 decomposes to U+006F U+0302, so the accent is level 2 only.
    qor_pp_assert_that(KeyOf(Input({0x006Fu})) ==
        Weights({0x2650u, 0x0000u, 0x0020u, 0x0000u, 0x0002u})).isTrue();
    qor_pp_assert_that(KeyOf(Input({0x00F4u})) ==
        Weights({0x2650u, 0x0000u, 0x0020u, 0x0027u, 0x0000u, 0x0002u, 0x0002u})).isTrue();
}

qor_pp_test_case(sortKeyOrdersCaseAtLevelThree)
{
    // allkeys.txt: 0072 ; [.26B1.0020.0002] and 0052 ; [.26B1.0020.0008]:
    // the case difference is tertiary only, so levels 1 and 2 are identical.
    qor_pp_assert_that(KeyOf(Input({0x0072u, 0x006Fu, 0x006Cu, 0x0065u})) ==
        Weights({0x26B1u, 0x2650u, 0x25DBu, 0x24F8u, 0x0000u,
                 0x0020u, 0x0020u, 0x0020u, 0x0020u, 0x0000u,
                 0x0002u, 0x0002u, 0x0002u, 0x0002u})).isTrue();
    qor_pp_assert_that(KeyOf(Input({0x0052u, 0x006Fu, 0x006Cu, 0x0065u})) ==
        Weights({0x26B1u, 0x2650u, 0x25DBu, 0x24F8u, 0x0000u,
                 0x0020u, 0x0020u, 0x0020u, 0x0020u, 0x0000u,
                 0x0008u, 0x0002u, 0x0002u, 0x0002u})).isTrue();
}

qor_pp_test_case(sortKeyTreatsCanonicallyEquivalentSequencesAsEqual)
{
    // allkeys.txt: 00C5 ; [.2485.0020.0008][.0000.0029.0002] and
    // 030A ; [.0000.0029.0002]: U+00C5 decomposes to U+0041 U+030A (UTS #10 7.1 S1.1).
    qor_pp_assert_that(KeyOf(Input({0x00C5u})) == KeyOf(Input({0x0041u, 0x030Au}))).isTrue();
}

qor_pp_test_case(sortKeyWeightsVariableCodepointsNonIgnorably)
{
    // allkeys.txt: 0020 ; [*0209.0020.0002]. Non-ignorable weighting keeps the
    // listed variable primary, so "a b" sorts before "ab".
    qor_pp_assert_that(KeyOf(Input({0x0061u, 0x0020u, 0x0062u})) <
        KeyOf(Input({0x0061u, 0x0062u}))).isTrue();
}

qor_pp_test_case(sortKeyAppliesContractions)
{
    // allkeys.txt: 0E40 0E01 ; [.3815.0020.0002][.384F.0020.0002]: the Thai
    // Logical_Order_Exception contraction (UTS #10 6.1).
    qor_pp_assert_that(KeyOf(Input({0x0E40u, 0x0E01u})) ==
        Weights({0x3815u, 0x384Fu, 0x0000u, 0x0020u, 0x0020u, 0x0000u, 0x0002u, 0x0002u})).isTrue();
}

qor_pp_test_case(sortKeyDerivesCoreHanWeights)
{
    // UTS #10 10.1.3 Table 16 and its own example: U+4E00 (core Han) derives
    // [.FB40.0020.0002][.CE00.0000.0000].
    qor_pp_assert_that(KeyOf(Input({0x4E00u})) ==
        Weights({0xFB40u, 0xCE00u, 0x0000u, 0x0020u, 0x0000u, 0x0002u})).isTrue();
}

qor_pp_test_case(sortKeyDerivesWeightsForUnassignedCodepoints)
{
    // UTS #10 10.1.3 Table 16: U+1CFF is unassigned and derives
    // [.FBC0.0020.0002][.9CFF.0000.0000].
    qor_pp_assert_that(KeyOf(Input({0x1CFFu})) ==
        Weights({0xFBC0u, 0x9CFFu, 0x0000u, 0x0020u, 0x0000u, 0x0002u})).isTrue();
}

qor_pp_test_case(sortKeyOfAnEmptyInputIsEmpty)
{
    // collation.md totality: the empty input yields an empty key, and the key
    // replaces the contents of out rather than appending to it.
    std::vector<codepoint_t> in;
    std::vector<uint16_t> key;
    key.push_back(0xFFFFu);
    CollationSortKey(key, in);
    qor_pp_assert_that(key.empty()).isTrue();
}

qor_pp_test_case(compareOrdersAtLevelOne)
{
    // allkeys.txt: 0061 ; [.2485.0020.0002] and 005A ; [.27C3.0020.0008].
    qor_pp_assert_that(CollationCompare(Input({0x0061u}), Input({0x005Au})) < 0).isTrue();
    qor_pp_assert_that(CollationCompare(Input({0x005Au}), Input({0x0061u})) > 0).isTrue();
}

qor_pp_test_case(compareOrdersAtLevelThree)
{
    // allkeys.txt: 0072 ; [.26B1.0020.0002] and 0052 ; [.26B1.0020.0008].
    qor_pp_assert_that(CollationCompare(Input({0x0072u}), Input({0x0052u})) < 0).isTrue();
    qor_pp_assert_that(CollationCompare(Input({0x0052u}), Input({0x0072u})) > 0).isTrue();
}

qor_pp_test_case(compareTreatsCanonicallyEquivalentSequencesAsEqual)
{
    // allkeys.txt: 00C5 ; [.2485.0020.0008][.0000.0029.0002]: the precomposed
    // and decomposed forms compare equal at every level.
    qor_pp_assert_that(CollationCompare(Input({0x00C5u}), Input({0x0041u, 0x030Au})) == 0).isTrue();
    qor_pp_assert_that(CollationCompare(Input({0x0041u, 0x030Au}), Input({0x00C5u})) == 0).isTrue();
}

qor_pp_test_case(diagnoseTibetanConformanceFailure)
{
    // Conformance test line 119251: prev=0FB2 0F73 003F should sort before
    // cur=0FB2 0001 0F71 0F72 0061
    std::vector<codepoint_t> prev = Input({0x0FB2u, 0x0F73u, 0x003Fu});
    std::vector<codepoint_t> cur = Input({0x0FB2u, 0x0001u, 0x0F71u, 0x0F72u, 0x0061u});

    std::vector<uint16_t> prevKey = KeyOf(prev);
    std::vector<uint16_t> curKey = KeyOf(cur);

    qor_pp_test_check(CollationCompare(prev, cur) < 0);
}