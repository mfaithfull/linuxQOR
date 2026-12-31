// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/ui/qurses/core_conversion_console.md

#include "src/configuration/configuration.h"

/* windows.h would define min/max as macros, breaking std::max in the
 * harness headers. */
#define NOMINMAX
#include <windows.h>

/* windows.h (or SDK headers it pulls in) may define MOUSE_MOVED as a macro;
 * undefine it before qurses.h so mouse.h's constexpr declaration parses. */
#undef MOUSE_MOVED

#include <cstdio>
#include <cstring>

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

struct QursesConsoleCoreConversionSuite {};

qor_pp_test_suite_case(QursesConsoleCoreConversionSuite, consoleConversionLifecycle)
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

    /* Record the mode state we will save and later verify. */
    const int saved_lines   = s.screen_lines();
    const int saved_cols    = s.screen_cols();
    const int saved_vis     = s.cursor_visibility();
    const int saved_cursrow = s.cursor_row();
    const int saved_curscol = s.cursor_col();

    qor_pp_assert_that(s.DefProgMode() == OK).isTrue();
    qor_pp_assert_that(s.Savetty() == OK).isTrue();

    /* Mutate the mode state; mvcur moves the hardware cursor and the cursor
     * position, which restoreMode must put back. */
    s.set_cursor_visibility(0);
    qor_pp_assert_that(s.MvCur(0, 0, 5, 7) == OK).isTrue();

    qor_pp_assert_that(s.Resetty() == OK).isTrue();
    qor_pp_assert_that(s.ResetProgMode() == OK).isTrue();

    qor_pp_assert_that(s.screen_lines() == saved_lines).isTrue();
    qor_pp_assert_that(s.screen_cols() == saved_cols).isTrue();
    qor_pp_assert_that(s.cursor_visibility() == saved_vis).isTrue();
    qor_pp_assert_that(s.cursor_row() == saved_cursrow).isTrue();
    qor_pp_assert_that(s.cursor_col() == saved_curscol).isTrue();

    /* The ungot round-trip returns from the pushback stack before the
     * platform read; the timeout/nodelay check returns ERR before reading. */
    qor_pp_assert_that(s.FlushInp() == OK).isTrue();
    qor_pp_assert_that(s.UngetCh('x') == OK).isTrue();
    qor_pp_assert_that(s.GetCh() == 'x').isTrue();

    qor_pp_assert_that(s.FlushInp() == OK).isTrue();
    s.Timeout(0);                 /* nodelay: do not wait for input */
    qor_pp_assert_that(s.GetCh() == ERR).isTrue();

    /* Rendering smoke: wnoutrefresh copies touched lines into curscr and
     * clears the window's touch flags; doupdate runs the curscr-vs-lastscr
     * comparison and clears curscr's touch flags. */
    Window* rw = Window::Create(3, 10, 0, 0);
    qor_pp_assert_that(rw != nullptr).isTrue();

    qor_pp_assert_that(rw->MvAddCh(0, 0, 'Z') == OK).isTrue();
    qor_pp_assert_that(rw->IsWinTouched()).isTrue();

    qor_pp_assert_that(rw->wnoutrefresh() == OK).isTrue();
    qor_pp_assert_that(!rw->IsWinTouched()).isTrue();
    qor_pp_assert_that((s.CursCr().Line(0)[0] & A_CHARTEXT) == 'Z').isTrue();

    qor_pp_assert_that(s.Doupdate() == OK).isTrue();
    for (int y = 0; y < s.screen_lines(); y++)
        qor_pp_assert_that(!s.CursCr().IsLineTouched(y)).isTrue();
    Window* ls = s.lastscr();
    qor_pp_assert_that(ls != nullptr).isTrue();
    qor_pp_assert_that((ls->Line(0)[0] & A_CHARTEXT) == 'Z').isTrue();

    qor_pp_assert_that(rw->wrefresh() == OK).isTrue();
    qor_pp_assert_that(s.Refresh() == OK).isTrue();

    qor_pp_assert_that(rw->UntouchWin() == OK).isTrue();
    qor_pp_assert_that(!rw->IsWinTouched()).isTrue();
    qor_pp_assert_that(rw->wredrawln(1, 2) == OK).isTrue();
    qor_pp_assert_that(rw->IsLineTouched(1)).isTrue();
    qor_pp_assert_that(rw->IsLineTouched(2)).isTrue();
    qor_pp_assert_that(!rw->IsLineTouched(0)).isTrue();
    qor_pp_assert_that(rw->redrawwin() == OK).isTrue();
    qor_pp_assert_that(rw->IsWinTouched()).isTrue();

    qor_pp_assert_that(rw->DelWin() == OK).isTrue();

    /* Serialization round-trip against the QPD v1 format; the scr_*
     * functions operate on curscr, so they need the live screen. */
    qor_pp_assert_that(s.MvAddCh(0, 0, 'S') == OK).isTrue();
    qor_pp_assert_that(s.Refresh() == OK).isTrue();
    qor_pp_assert_that((s.CursCr().Line(0)[0] & A_CHARTEXT) == 'S').isTrue();

    const char* dumpfile = "qurses_scr_test.dat";
    qor_pp_assert_that(s.ScrInit(dumpfile) == OK).isTrue();
    qor_pp_assert_that(s.ScrDump(dumpfile) == OK).isTrue();

    {
        FILE* hf = std::fopen(dumpfile, "rb");
        qor_pp_assert_that(hf != nullptr).isTrue();
        char hdr[4];
        qor_pp_assert_that(std::fread(hdr, 4, 1, hf) == 1).isTrue();
        qor_pp_assert_that(std::memcmp(hdr, "QPD", 3) == 0).isTrue();
        qor_pp_assert_that(static_cast<unsigned char>(hdr[3]) == 1).isTrue();
        std::fclose(hf);
    }

    qor_pp_assert_that(s.ScrRestore(dumpfile) == OK).isTrue();
    qor_pp_assert_that(s.ScrSet(dumpfile) == OK).isTrue();
    qor_pp_assert_that((s.CursCr().Line(0)[0] & A_CHARTEXT) == 'S').isTrue();
    std::remove(dumpfile);

    /* endwin lifecycle: endwin keeps SP and the console handle valid (only
     * scr_free closes the handle), so reset_prog_mode's restore is safe. */
    qor_pp_assert_that(!s.IsEndWin()).isTrue();
    qor_pp_assert_that(s.DefProgMode() == OK).isTrue();
    s.EndWin();
    qor_pp_assert_that(s.IsEndWin()).isTrue();
    qor_pp_assert_that(s.ResetProgMode() == OK).isTrue();
}