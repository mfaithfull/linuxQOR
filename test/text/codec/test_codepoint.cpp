// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepoint.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(codePointComparisonOperators)
{
    CodePoint a(5);
    CodePoint b(10);
    CodePoint same(5);

    qor_pp_assert_that(a == same).isTrue();
    qor_pp_assert_that(a == b).isFalse();
    qor_pp_assert_that(a != b).isTrue();
    qor_pp_assert_that(a != same).isFalse();
    qor_pp_assert_that(a < b).isTrue();
    qor_pp_assert_that(b < a).isFalse();
    qor_pp_assert_that(a <= same).isTrue();
    qor_pp_assert_that(a <= b).isTrue();
    qor_pp_assert_that(b <= a).isFalse();
    qor_pp_assert_that(a > b).isFalse();
    qor_pp_assert_that(b > a).isTrue();
    qor_pp_assert_that(a >= same).isTrue();
    qor_pp_assert_that(a >= b).isFalse();
    qor_pp_assert_that(b >= a).isTrue();
}

qor_pp_test_case(codePointValueAndUChar)
{
    CodePoint cp(0x1F600);

    qor_pp_assert_that(cp.Value()).isEqualTo(0x1F600);
    qor_pp_assert_that(static_cast<uint32_t>(cp.UChar())).isEqualTo(0x1F600);
}