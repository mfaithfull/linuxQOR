// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/ui/qurses/api_surface.md

#include "src/configuration/configuration.h"

#include "src/qor/tdd/tdd.h"
#include "src/framework/ui/qurses/qurses.h"

/* ERR/OK and the ACS, BUTTON1_PRESSED and MOUSE_MOVED families are still
 * macros in core/internal.h; undefine the ones referenced in qualified
 * form so the qor::ui::qurses constexpr constants resolve. KEY_MIN/KEY_MAX
 * stay bare macros (the values match keys.h). */
#undef ERR
#undef OK
#undef ACS_ULCORNER
#undef ACS_LLCORNER
#undef ACS_URCORNER
#undef ACS_LRCORNER
#undef ACS_RTEE
#undef ACS_LTEE
#undef ACS_BTEE
#undef ACS_TTEE
#undef ACS_HLINE
#undef ACS_VLINE
#undef ACS_PLUS
#undef ACS_S1
#undef ACS_S9
#undef ACS_DIAMOND
#undef ACS_CKBOARD
#undef ACS_DEGREE
#undef ACS_PLMINUS
#undef ACS_BULLET
#undef ACS_LARROW
#undef ACS_RARROW
#undef ACS_DARROW
#undef ACS_UARROW
#undef ACS_BOARD
#undef ACS_LANTERN
#undef ACS_BLOCK
#undef ACS_S3
#undef ACS_S7
#undef ACS_LEQUAL
#undef ACS_GEQUAL
#undef ACS_PI
#undef ACS_NEQUAL
#undef ACS_STERLING
#undef BUTTON1_PRESSED
#undef MOUSE_MOVED

using namespace qor;
using namespace qor::test;
using namespace qor::ui::qurses;

static_assert(sizeof(chtype) == 4);
static_assert(A_CHARTEXT == 0x0000ffffu);
static_assert(A_COLOR == 0xff000000u);

struct QursesApiSurfaceSuite {};

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiAttributeConstants)
{
    qor_pp_assert_that(A_NORMAL == 0u).isTrue();
    qor_pp_assert_that(A_CHARTEXT == 0x0000ffffu).isTrue();
    qor_pp_assert_that(A_COLOR == 0xff000000u).isTrue();
    qor_pp_assert_that(A_BOLD == 0x00800000u).isTrue();
    qor_pp_assert_that(A_ATTRIBUTES == 0xffff0000u).isTrue();
    qor_pp_assert_that(A_STANDOUT == (A_REVERSE | A_BOLD)).isTrue();
    qor_pp_assert_that((A_ATTRIBUTES & A_CHARTEXT) == 0u).isTrue();
    qor_pp_assert_that((A_COLOR & A_CHARTEXT) == 0u).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiColorPairInverse)
{
    for (int p = 0; p < 8; p++)
        qor_pp_assert_that(PAIR_NUMBER(COLOR_PAIR(p)) == p).isTrue();
    qor_pp_assert_that(COLOR_PAIR(3) == (3u << 24)).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiAcsConstants)
{
    qor_pp_assert_that((ACS_ULCORNER & A_ALTCHARSET) != 0u).isTrue();
    qor_pp_assert_that((ACS_ULCORNER & A_CHARTEXT) == static_cast<chtype>('l')).isTrue();
    qor_pp_assert_that((ACS_HLINE & A_CHARTEXT) == static_cast<chtype>('q')).isTrue();
    qor_pp_assert_that((ACS_VLINE & A_CHARTEXT) == static_cast<chtype>('x')).isTrue();
    qor_pp_assert_that((ACS_PLUS & A_CHARTEXT) == static_cast<chtype>('n')).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiAcsMapEquivalence)
{
    const auto& acs = Screen::Get().AcsMap();

    for (int n = 0; n <= 31; n++)
        qor_pp_assert_that(acs[n] == Acs(n)).isTrue();
    qor_pp_assert_that(acs[127] == Acs(127)).isTrue();

    struct { chtype code; chtype glyph; } expect[] = {
        { ACS_ULCORNER & A_CHARTEXT, 0x250c },
        { ACS_LLCORNER & A_CHARTEXT, 0x2514 },
        { ACS_URCORNER & A_CHARTEXT, 0x2510 },
        { ACS_LRCORNER & A_CHARTEXT, 0x2518 },
        { ACS_RTEE     & A_CHARTEXT, 0x2524 },
        { ACS_LTEE     & A_CHARTEXT, 0x251c },
        { ACS_BTEE     & A_CHARTEXT, 0x2534 },
        { ACS_TTEE     & A_CHARTEXT, 0x252c },
        { ACS_HLINE    & A_CHARTEXT, 0x2500 },
        { ACS_VLINE    & A_CHARTEXT, 0x2502 },
        { ACS_PLUS     & A_CHARTEXT, 0x253c },
        { ACS_S1       & A_CHARTEXT, 0x23ba },
        { ACS_S9       & A_CHARTEXT, 0x23bd },
        { ACS_DIAMOND  & A_CHARTEXT, 0x2666 },
        { ACS_CKBOARD  & A_CHARTEXT, 0x2592 },
        { ACS_DEGREE   & A_CHARTEXT, 0x00b0 },
        { ACS_PLMINUS  & A_CHARTEXT, 0x00b1 },
        { ACS_BULLET   & A_CHARTEXT, 0x00b7 },
        { ACS_LARROW   & A_CHARTEXT, 0x2190 },
        { ACS_RARROW   & A_CHARTEXT, 0x2192 },
        { ACS_UARROW   & A_CHARTEXT, 0x2191 },
        { ACS_DARROW   & A_CHARTEXT, 0x2193 },
        { ACS_BOARD    & A_CHARTEXT, 0x2591 },
        { ACS_LANTERN  & A_CHARTEXT, 0x00a4 },
        { ACS_BLOCK    & A_CHARTEXT, 0x2588 },
        { ACS_S3       & A_CHARTEXT, 0x23bb },
        { ACS_S7       & A_CHARTEXT, 0x23bc },
        { ACS_LEQUAL   & A_CHARTEXT, 0x2264 },
        { ACS_GEQUAL   & A_CHARTEXT, 0x2265 },
        { ACS_PI       & A_CHARTEXT, 0x03c0 },
        { ACS_NEQUAL   & A_CHARTEXT, 0x2260 },
        { ACS_STERLING & A_CHARTEXT, 0x00a3 },
    };

    for (const auto& e : expect)
        qor_pp_assert_that(acs[e.code] == e.glyph).isTrue();

    /* Plain (non-ACS) entries survive the move into the Screen member. */
    qor_pp_assert_that(acs[32]  == ' ').isTrue();
    qor_pp_assert_that(acs[47]  == '/').isTrue();
    qor_pp_assert_that(acs[48]  == 0x2588).isTrue();
    qor_pp_assert_that(acs[96]  == 0x2666).isTrue();
    qor_pp_assert_that(acs[126] == 0x00b7).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiMouseAndClipboardConstants)
{
    qor_pp_assert_that(BUTTON1_PRESSED == 0x00000002u).isTrue();
    qor_pp_assert_that(MOUSE_MOVED == 0x0008).isTrue();

    qor_pp_assert_that(CLIP_SUCCESS == 0).isTrue();
    qor_pp_assert_that(CLIP_ACCESS_ERROR == 1).isTrue();
    qor_pp_assert_that(CLIP_EMPTY == 2).isTrue();
    qor_pp_assert_that(CLIP_MEMORY_ERROR == 3).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiKeyConstantsAndHasKey)
{
    qor_pp_assert_that(KEY_MAX > KEY_MIN).isTrue();
    qor_pp_assert_that(HasKey(KEY_MIN) == true).isTrue();
    qor_pp_assert_that(HasKey(KEY_MAX) == true).isTrue();
    qor_pp_assert_that(HasKey(KEY_MIN - 1) == false).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiScreenLifecyclePreInitscr)
{
    Screen& s1 = Screen::Get();
    Screen& s2 = Screen::Get();
    qor_pp_assert_that(&s1 == &s2).isTrue();
    qor_pp_assert_that(!s1.alive()).isTrue();
    qor_pp_assert_that(!s1.IsEndWin()).isTrue();
    qor_pp_assert_that(s1.Lines() == 0).isTrue();
    qor_pp_assert_that(s1.Cols() == 0).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiWindowFactoriesAndTouchState)
{
    /* UntouchWin() first: makeNew leaves the initial touch state
     * indeterminate until it is normalized. */
    Window* par = Window::CreateDetached(6, 20);
    qor_pp_assert_that(par != nullptr).isTrue();
    qor_pp_assert_that(par->IsSubWin() == false).isTrue();

    int y, x;
    par->GetMaxY(y, x);
    qor_pp_assert_that(y == 6).isTrue();
    qor_pp_assert_that(x == 20).isTrue();
    par->GetBegYx(y, x);
    qor_pp_assert_that(y == 0).isTrue();
    qor_pp_assert_that(x == 0).isTrue();

    par->UntouchWin();
    qor_pp_assert_that(!par->IsWinTouched()).isTrue();
    qor_pp_assert_that(!par->IsLineTouched(0)).isTrue();

    qor_pp_assert_that(par->TouchLine(2, 2) == OK).isTrue();
    qor_pp_assert_that(par->IsLineTouched(2)).isTrue();
    qor_pp_assert_that(par->IsLineTouched(3)).isTrue();
    qor_pp_assert_that(!par->IsLineTouched(0)).isTrue();

    qor_pp_assert_that(par->TouchWin() == OK).isTrue();
    qor_pp_assert_that(par->IsWinTouched()).isTrue();
    qor_pp_assert_that(par->UntouchWin() == OK).isTrue();
    qor_pp_assert_that(!par->IsWinTouched()).isTrue();

    Window* sub = Window::CreateSub(par, 1, 2, 3, 10);
    qor_pp_assert_that(sub != nullptr).isTrue();
    qor_pp_assert_that(sub->IsSubWin()).isTrue();
    qor_pp_assert_that(sub->Parent() == par).isTrue();
    qor_pp_assert_that(sub->Line(0) == par->Line(3) + 10).isTrue();

    par->Line(3)[10] = 'X';
    qor_pp_assert_that((sub->Line(0)[0] & A_CHARTEXT) == static_cast<chtype>('X')).isTrue();

    qor_pp_assert_that(sub->DelWin() == OK).isTrue();
    qor_pp_assert_that(par->DelWin() == OK).isTrue();
}

qor_pp_test_suite_case(QursesApiSurfaceSuite, apiGetVersionStruct)
{
    Version v;
    Screen::Get().GetVersion(v);
    qor_pp_assert_that((v.flags & VersionFlag::WIDE) != 0).isTrue();
    qor_pp_assert_that((v.flags & VersionFlag::UTF8) != 0).isTrue();
    qor_pp_assert_that(v.major == PDC_VER_MAJOR).isTrue();
    qor_pp_assert_that(v.minor == PDC_VER_MINOR).isTrue();
    qor_pp_assert_that(v.build == PDC_BUILD).isTrue();
    qor_pp_assert_that(v.csize == sizeof(chtype)).isTrue();
    qor_pp_assert_that(v.bsize == sizeof(bool)).isTrue();
}