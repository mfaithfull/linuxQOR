// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/ui/qurses/smoke_console.md

#include "src/configuration/configuration.h"

/* windows.h would define min/max as macros, breaking std::max in the
 * harness headers. */
#define NOMINMAX
#include <windows.h>

/* windows.h (or SDK headers it pulls in) may define MOUSE_MOVED as a macro;
 * undefine it before qurses.h so mouse.h's constexpr declaration parses. */
#undef MOUSE_MOVED

#include "src/qor/tdd/tdd.h"
#include "src/framework/ui/qurses/qurses.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/ui/qurses/wincon_platform.h"

/* ERR/OK are still macros in core/internal.h; undefine them so the
 * qor::ui::qurses constexpr constants resolve. */
#undef ERR
#undef OK

using namespace qor;
using namespace qor::test;
using namespace qor::ui::qurses;

static_assert(sizeof(chtype) == 4);

struct QursesConsoleSmokeSuite {};

qor_pp_test_suite_case(QursesConsoleSmokeSuite, consoleSmoke)
{
    DWORD mode;
    if (!GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode))
        return;   /* stdin is not a console: skip, as the source did */

    /* The injection seam is the QOR equivalent of the source's platform
     * bootstrap: install the concrete backend before the core screen init
     * runs. The handle owns the object and Screen holds the raw pointer, so
     * it needs process lifetime (cf. qurseswin.cpp's m_platform member). */
    static ref_of<qor::ui::win::qurses::WinConPlatform>::type platform =
        new_ref<qor::ui::win::qurses::WinConPlatform>(&Screen::Get());
    Screen::Get().SetPlatform(*platform);

    Screen& s = Screen::InitScr();
    qor_pp_assert_that(s.alive()).isTrue();
    qor_pp_assert_that(s.Lines() > 0).isTrue();
    qor_pp_assert_that(s.Cols() > 0).isTrue();

    Window* w = Window::Create(5, 20, 1, 2);
    qor_pp_assert_that(w != nullptr).isTrue();

    int y, x;
    w->GetBegYx(y, x);
    qor_pp_assert_that(y == 1).isTrue();
    qor_pp_assert_that(x == 2).isTrue();

    w->GetMaxY(y, x);
    qor_pp_assert_that(y == 5).isTrue();
    qor_pp_assert_that(x == 20).isTrue();

    qor_pp_assert_that(w->AttrSet(A_BOLD) == OK).isTrue();
    qor_pp_assert_that((w->Attr() & A_BOLD) != 0).isTrue();

    qor_pp_assert_that(w->AddCh('x') == OK).isTrue();
    chtype ch = w->MvInch(0, 0);
    qor_pp_assert_that((ch & A_CHARTEXT) == 'x').isTrue();

    qor_pp_assert_that(w->refresh() == OK).isTrue();

    qor_pp_assert_that(w->Move(1, 0) == OK).isTrue();
    qor_pp_assert_that(w->AddWStr(L"caf\xe9") == OK).isTrue();
    chtype stored = w->MvInch(1, 3);
    qor_pp_assert_that((stored & A_CHARTEXT) == 0xe9).isTrue();

    qor_pp_assert_that(s.Refresh() == OK).isTrue();

    qor_pp_assert_that(s.MvAddCh(0, 0, 'S') == OK).isTrue();
    qor_pp_assert_that((s.MvInch(0, 0) & A_CHARTEXT) == 'S').isTrue();

    qor_pp_assert_that(w->Move(0, 0) == OK).isTrue();
    qor_pp_assert_that((w->Inch() & A_CHARTEXT) == 'x').isTrue();

    qor_pp_assert_that(w->DelWin() == OK).isTrue();
    s.EndWin();
}