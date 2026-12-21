// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Interface tests for the exported ShapeBreaking: text-property guessing, whole
// string breaking and the incremental break flow.

#include "src/configuration/configuration.h"

#include <string>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_breaking.h"

using namespace qor;
using namespace qor::test;
using namespace qor::textshaping;

qor_pp_test_case(shapeBreakingGuessesLatinAsLeftToRight)
{
    const int Utf32[] = {'H', 'e', 'l', 'l', 'o'};
    TS_direction Direction = QOR_PP_TS_DIRECTION_DONT_KNOW;
    TS_script Script = QOR_PP_TS_SCRIPT_DONT_KNOW;

    ShapeBreaking::GuessTextPropertiesUtf32(Utf32, 5, &Direction, &Script);

    qor_pp_test_check(Direction == QOR_PP_TS_DIRECTION_LTR);
    qor_pp_test_check(Script == QOR_PP_TS_SCRIPT_LATIN);
}

qor_pp_test_case(shapeBreakingGuessesArabicAsRightToLeft)
{
    const int Utf32[] = {0x0645, 0x0631, 0x062D};
    TS_direction Direction = QOR_PP_TS_DIRECTION_DONT_KNOW;
    TS_script Script = QOR_PP_TS_SCRIPT_DONT_KNOW;

    ShapeBreaking::GuessTextPropertiesUtf32(Utf32, 3, &Direction, &Script);

    qor_pp_test_check(Direction == QOR_PP_TS_DIRECTION_RTL);
    qor_pp_test_check(Script == QOR_PP_TS_SCRIPT_ARABIC);
}

qor_pp_test_case(shapeBreakingBreakEntireStringUtf8ProducesBreaks)
{
    TS_break Breaks[16];
    TS_break_flags BreakFlags[16];
    int BreakCount = 0;
    int BreakFlagCount = 0;

    const char *Utf8 = "a b";
    ShapeBreaking::BreakEntireStringUtf8(QOR_PP_TS_DIRECTION_LTR,
        QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL, QOR_PP_TS_BREAK_CONFIG_FLAG_NONE,
        Utf8, 3, Breaks, 16, &BreakCount, BreakFlags, 16, &BreakFlagCount);

    qor_pp_test_check(BreakCount >= 1);
    qor_pp_test_check(BreakCount <= 16);
}

qor_pp_test_case(shapeBreakingIncrementalFlowProducesBreaks)
{
    ShapeBreaking Breaking;
    Breaking.Begin(QOR_PP_TS_DIRECTION_LTR, QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL, QOR_PP_TS_BREAK_CONFIG_FLAG_NONE);
    Breaking.AddCodepoint('a', 1, 0);
    Breaking.AddCodepoint(' ', 1, 0);
    Breaking.AddCodepoint('b', 1, 1);
    Breaking.End();

    int BreakCount = 0;
    TS_break Br;
    while(Breaking.Break(&Br))
    {
        ++BreakCount;
        qor_pp_test_check(BreakCount <= 16);
    }

    qor_pp_test_check(BreakCount >= 1);
}

qor_pp_test_case(shapeBreakingMoveConstructionRetainsTheBreakState)
{
    ShapeBreaking Breaking;
    Breaking.Begin(QOR_PP_TS_DIRECTION_LTR, QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL, QOR_PP_TS_BREAK_CONFIG_FLAG_NONE);
    Breaking.AddCodepoint('a', 1, 0);
    Breaking.AddCodepoint(' ', 1, 0);
    Breaking.AddCodepoint('b', 1, 1);
    Breaking.End();

    ShapeBreaking Moved(std::move(Breaking));

    int BreakCount = 0;
    TS_break Br;
    while(Moved.Break(&Br))
    {
        ++BreakCount;
        qor_pp_test_check(BreakCount <= 16);
    }

    qor_pp_test_check(BreakCount >= 1);
}