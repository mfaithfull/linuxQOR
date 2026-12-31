// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/ui/qurses/smoke_headless.md

#include "src/configuration/configuration.h"

#include "src/qor/tdd/tdd.h"
#include "src/framework/ui/qurses/qurses.h"

/* ERR/OK are still macros in core/internal.h; undefine them so the
 * qor::ui::qurses constexpr constants resolve. */
#undef ERR
#undef OK

using namespace qor;
using namespace qor::test;
using namespace qor::ui::qurses;

static_assert(sizeof(chtype) == 4);
static_assert(A_CHARTEXT == 0x0000ffffu);
static_assert(A_COLOR == 0xff000000u);
static_assert(A_BOLD == 0x00800000u);
static_assert(A_ATTRIBUTES == 0xffff0000u);
static_assert(COLOR_PAIR(3) == (3u << 24));

class NullPlatform : public Platform {
public:
    int scr_open() override { return OK; }
    void scr_close() override {}
    void scr_free() override {}
    void gotoyx(int, int) override {}
    void transform_line(int, int, int, const chtype*) override {}
    void doupdate() override {}
    int resize_screen(int, int) override { return OK; }
    void save_screen_mode(int) override {}
    void restore_screen_mode(int) override {}
    void reset_prog_mode() override {}
    void reset_shell_mode() override {}
    int get_key() override { return ERR; }
    void flushinp() override {}
    void napms(int) override {}
    bool check_key() override { return false; }
    void set_keyboard_binary(bool) override {}
    bool has_mouse() override { return false; }
    void mouse_set() override {}
    int modifiers_set() override { return ERR; }
    bool can_change_color() override { return false; }
    int init_color(short, short, short, short) override { return ERR; }
    int color_content(short, short*, short*, short*) override { return ERR; }
    void beep() override {}
    int curs_set(int) override { return ERR; }
    int get_cursor_mode() override { return 0; }
    int get_rows() override { return 24; }
    int get_columns() override { return 80; }
    const char* sysname() override { return "null"; }
};

struct QursesHeadlessSmokeSuite {};

qor_pp_test_suite_case(QursesHeadlessSmokeSuite, headlessPlatformInterface)
{
    /* Process-lifetime instance: the Screen singleton holds the injected
     * pointer, so it must outlive the case. */
    static NullPlatform np;
    Screen::Get().SetPlatform(np);

    Platform& p = Screen::Get().platform();
    qor_pp_assert_that(&p == &np).isTrue();
    qor_pp_assert_that(p.get_rows() == 24).isTrue();
    qor_pp_assert_that(p.get_columns() == 80).isTrue();
    qor_pp_assert_that(p.sysname() != nullptr).isTrue();
    qor_pp_assert_that(!p.has_mouse()).isTrue();
    p.beep();
    p.napms(1);
}

qor_pp_test_suite_case(QursesHeadlessSmokeSuite, headlessScreenPreInitscr)
{
    Screen& s1 = Screen::Get();
    Screen& s2 = Screen::Get();
    qor_pp_assert_that(&s1 == &s2).isTrue();
    qor_pp_assert_that(!s1.alive()).isTrue();
    qor_pp_assert_that(s1.Lines() == 0).isTrue();
    qor_pp_assert_that(s1.Cols() == 0).isTrue();
}

qor_pp_test_suite_case(QursesHeadlessSmokeSuite, headlessWindowLifecycleDetached)
{
    Window* w = Window::CreateDetached(5, 20);
    qor_pp_assert_that(w != nullptr).isTrue();

    int y, x;
    w->GetMaxY(y, x);
    qor_pp_assert_that(y == 5).isTrue();
    qor_pp_assert_that(x == 20).isTrue();

    w->GetBegYx(y, x);
    qor_pp_assert_that(y == 0).isTrue();
    qor_pp_assert_that(x == 0).isTrue();

    qor_pp_assert_that(w->AttrSet(A_BOLD) == OK).isTrue();
    qor_pp_assert_that((w->Attr() & A_BOLD) != 0).isTrue();

    qor_pp_assert_that(w->AttrOn(A_REVERSE) == OK).isTrue();
    qor_pp_assert_that((w->Attr() & A_REVERSE) != 0).isTrue();
    qor_pp_assert_that(w->AttrOff(A_REVERSE) == OK).isTrue();
    qor_pp_assert_that((w->Attr() & A_REVERSE) == 0).isTrue();

    qor_pp_assert_that(w->DelWin() == OK).isTrue();
}