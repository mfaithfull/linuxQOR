// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <string>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/datastructures/fifomap.h"

using namespace qor;
using namespace qor::test;

namespace test_fifomap {

    static std::string orderOf(const fifo_map<std::string, int>& map)
    {
        std::string order;
        for (const auto& entry : map)
        {
            order += entry.first;
            order += ",";
        }
        return order;
    }

    qor_pp_test_case(canPreserveInsertionOrder)
    {
        fifo_map<std::string, int> map;
        map.insert({ "a1", 1 });
        map.insert({ "a2", 2 });
        map.insert({ "a3", 3 });

        qor_pp_assert_that(orderOf(map)).isEqualTo("a1,a2,a3,");
    }

    qor_pp_test_case(canSwapFifoMapsPreserveInsertionOrder)
    {
        fifo_map<std::string, int> a;
        a.insert({ "a1", 1 });
        a.insert({ "a2", 2 });
        a.insert({ "a3", 3 });

        fifo_map<std::string, int> b;
        b.insert({ "b1", 10 });
        b.insert({ "b2", 20 });

        std::swap(a, b);

        qor_pp_assert_that(orderOf(a)).isEqualTo("b1,b2,");
        qor_pp_assert_that(orderOf(b)).isEqualTo("a1,a2,a3,");

        a.insert({ "b3", 30 });
        b.insert({ "a4", 40 });

        qor_pp_assert_that(orderOf(a)).isEqualTo("b1,b2,b3,");
        qor_pp_assert_that(orderOf(b)).isEqualTo("a1,a2,a3,a4,");
    }

    qor_pp_test_case(canEraseAndReinsertAfterSwapMovesKeyToBack)
    {
        fifo_map<std::string, int> a;
        a.insert({ "a1", 1 });
        a.insert({ "a2", 2 });
        a.insert({ "a3", 3 });

        fifo_map<std::string, int> b;
        b.insert({ "b1", 10 });
        b.insert({ "b2", 20 });

        std::swap(a, b);

        a.erase("b2");
        a.insert({ "b2", 20 });

        qor_pp_assert_that(orderOf(a)).isEqualTo("b1,b2,");
    }

}//test_fifomap