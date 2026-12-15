// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/tdd/tdd.h"

#include <stdexcept>
#include "src/qor/essentials/datastructures/frozen/bits/basic_types.h"

using namespace qor;

struct TestFrozenCArray {};

qor_pp_test_suite_case(TestFrozenCArray, CArrayValidAccess)
{
    constexpr frozen::bits::carray<int, 4> arr{1, 2, 3, 4};

    qor_pp_assert_that(arr.size() == 4);
    qor_pp_assert_that(arr.max_size() == 4);

    qor_pp_assert_that(arr.at(0) == 1);
    qor_pp_assert_that(arr.at(1) == 2);
    qor_pp_assert_that(arr.at(2) == 3);
    qor_pp_assert_that(arr.at(3) == 4);

    qor_pp_assert_that(arr.front() == 1);
    qor_pp_assert_that(arr.back() == 4);

    qor_pp_assert_that(arr[0] == 1);
    qor_pp_assert_that(arr[3] == 4);
}

qor_pp_test_suite_case(TestFrozenCArray, CArrayAtOutOfBoundsThrows)
{
    frozen::bits::carray<int, 4> arr{1, 2, 3, 4};

    // index == N is one past the last valid element and must throw,
    // not read past the end of the storage.
    qor_pp_test_assert_throw(arr.at(4), std::out_of_range);
    qor_pp_test_assert_throw(arr.at(5), std::out_of_range);
    qor_pp_test_assert_throw(arr.at(10), std::out_of_range);

    const auto& c_arr = arr;
    qor_pp_test_assert_throw(c_arr.at(4), std::out_of_range);
    qor_pp_test_assert_throw(c_arr.at(5), std::out_of_range);
}

qor_pp_test_suite_case(TestFrozenCArray, CArraySingletonAt)
{
    constexpr frozen::bits::carray<int, 1> arr{42};

    qor_pp_assert_that(arr.size() == 1);
    qor_pp_assert_that(arr.at(0) == 42);

    frozen::bits::carray<int, 1> runtime{42};
    qor_pp_test_assert_throw(runtime.at(1), std::out_of_range);
}