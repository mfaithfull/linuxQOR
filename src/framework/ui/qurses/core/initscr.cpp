// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/initscr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 6): pdcurses/initscr.c converted into
 * qor::ui::qurses::Screen lifecycle methods.
 *
 * SP cutover (§2.2/§3.2): the screen state lived in Screen's owned sp_
 * member; Phase 6 step 7c (§6) dissolved SCREEN sp_ into direct Screen
 * members. Phase 6 step 5 removed the C-linkage globals (SP/curscr/stdscr/
 * LINES/COLS/TABSIZE/Mouse_status/ttytype/_curses_notice); implementation code
 * reads them through the Screen members and the Screen/Window accessors.
 *
 * newterm/set_term/delscreen are dropped (one screen per process, §7
 * decision 2); their curses.h declarations remain but are unused. The C
 * initscr returned NULL on calloc/malloc failure after stdscr existed; the
 * trampoline returns the stdscr handle instead (Screen::InitScr returns
 * Screen& and cannot signal NULL) — accepted deviation, see
 * docs/CPP_PLAN4.md §4.2.
 */

#include "src/framework/ui/qurses/version.h"   /* before screen.h: curses.h (via screen.h)
                               * defines PDC_BUILD/PDC_VER_* macros that would
                               * mangle version.h's constexpr declarations. */
#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/core/window.h"
#include "src/qor/flyers/error/error.h"


#include <cstdio>
#include <cstdlib>

/*----------------------------------------------------------------------
 * Phase 6 step 5: the C-linkage globals (ttytype/_curses_notice/SP/curscr/
 * stdscr/LINES/COLS/TABSIZE/Mouse_status) are removed. Implementation code
 * reads them through the Screen members (stdscr_, curscr_, tabsize_,
 * ttytype_, colors_, color_pairs_) and the Screen/Window accessors. The
 * curses.h PDCEX extern declarations remain but are unreferenced (deleted
 * with curses.h in step 8). COLORS/COLOR_PAIRS live in qurses/core/color.cpp;
 * step 9 moved the acs_map table into Screen (acs_map_, initialized in-class
 * from the old common/acsuni.h values); backends read it via Screen::AcsMap().
 *----------------------------------------------------------------------*/

namespace qor { namespace ui { namespace qurses {

Screen& Screen::InitScr()
{
    Screen& s = Get();


    if (s.started_ && s.alive_)
        return s;

    /* started_ replaces the old "SP != NULL" test. Step 7c: the SCREEN sp_
     * struct is dissolved into direct Screen members (in-class defaults apply
     * on first construction); the fields below are set explicitly. */
    s.started_ = true;

    if (!s.platform_)
        throw qor::Serious("qurses: no platform injected before Screen::InitScr");

    if (s.platform().scr_open() == ERR)
    {
        throw qor::Serious("initscr(): Unable to create SP");
    }

    s.autocr_ = true;        /* cr -> lf by default */
    s.raw_out_ = false;      /* tty I/O modes */
    s.raw_inp_ = false;      /* tty I/O modes */
    s.cbreak_ = true;
    s.key_modifiers_ = 0L;
    s.return_key_modifiers_ = false;
    s.echo_ = true;
    s.visibility_ = 1;
    s.resized_ = false;
    s.trap_mbe_ = 0L;
    s.lines_ripped_off_ = 0;
    s.lines_ripped_off_on_top_ = 0;
    s.delay_tenths_ = 0;
    s.line_color_ = -1;
    s.last_scr_ = nullptr;
    s.db_fp_ = nullptr;
    s.color_started_ = false;
    s.dirty_ = false;
    s.sel_start_ = -1;
    s.sel_end_ = -1;

    s.orig_cursor_ = s.platform().get_cursor_mode();

    s.lines_ = s.platform().get_rows();
    s.cols_ = s.platform().get_columns();

    if (s.lines_ < 2 || s.cols_ < 2)
    {
        fprintf(stderr, "initscr(): LINES=%d COLS=%d: too small.\n",
                s.lines_, s.cols_);
        exit(4);
    }

    Window* curs = Window::Create(s.lines_, s.cols_, 0, 0);
    if (!curs)
    {
        fprintf(stderr, "initscr(): Unable to create curscr.\n");
        exit(2);
    }
    s.curscr_ = curs;

    Window* last = Window::Create(s.lines_, s.cols_, 0, 0);
    if (!last)
    {
        fprintf(stderr, "initscr(): Unable to create SP->lastscr.\n");
        exit(2);
    }
    s.last_scr_ = last;

    last->AttrSet(static_cast<::chtype>(-1));
    last->Erase();

    s.slk_initialize();
    s.lines_ -= s.slk_lines_;

    /* We have to sort out ripped off lines here, and reduce the height of
       stdscr by the number of lines ripped off. linesripped_reg_ is the
       registration count (kernel.cpp); lines_ripped_off_ is the consumed
       count this loop bumps. */

    for (int i = 0; i < s.linesripped_reg_; i++)
    {
        Window* rw;

        if (s.linesripped_[i].line < 0)
            rw = Window::Create(1, s.cols_, s.lines_ - 1, 0);
        else
            rw = Window::Create(1, s.cols_, s.lines_ripped_off_on_top_++, 0);

        (*s.linesripped_[i].init)(rw, s.cols_);

        s.lines_ripped_off_++;
        s.lines_--;
    }

    s.linesripped_reg_ = 0;

    Window* std = Window::Create(s.lines_, s.cols_, s.lines_ripped_off_on_top_, 0);
    if (!std)
    {
        fprintf(stderr, "initscr(): Unable to create stdscr.\n");
        exit(1);
    }
    s.stdscr_ = std;

    std->ClrToBot();

    /* If preserving the existing screen, don't allow a screen clear. */

    if (s.preserve_)
    {
        curs->UntouchWin();
        std->UntouchWin();
        std->clear_ = false;
        curs->clear_ = false;
    }
    else
        curs->clear_ = true;

    s.pairs_.resize(PDC_COLOR_PAIRS);
    s.init_atrtab();   /* set up default colors */

    s.mouse_status_.x = s.mouse_status_.y = -1;
    s.mouse_status_.button[0] = BUTTON_RELEASED;
    s.mouse_status_.button[1] = BUTTON_RELEASED;
    s.mouse_status_.button[2] = BUTTON_RELEASED;
    s.mouse_status_.changes = 0;

    s.alive_ = true;

    s.DefShellMode();

    s.ttytype_ = std::string("pdcurses|PDCurses for ") + s.platform().sysname();

    s.in_buffer_.assign(_INBUFSIZ, 0);
    s.in_put_index_ = 0;
    s.in_get_index_ = 1;

    s.ungot_buffer_.assign(NUNGETCH, 0);
    s.ungot_index_ = 0;
    s.ungot_max_ = NUNGETCH;

    return s;
}

int Screen::EndWin()
{

    /* Allow temporary exit from curses using endwin() */

    DefProgMode();
    platform().scr_close();

    alive_ = false;

    return OK;
}

bool Screen::IsEndWin()
{

    return started_ ? !alive_ : false;
}

int Screen::ResizeTerm(int nlines, int ncols)
{

    if (!stdscr_ || platform().resize_screen(nlines, ncols) == ERR)
        return ERR;

    resized_ = false;

    lines_ = platform().get_rows();
    lines_ -= lines_ripped_off_ + slk_lines_;
    cols_ = platform().get_columns();

    if (curs_row_ >= lines_)
        curs_row_ = lines_ - 1;
    if (curs_col_ >= cols_)
        curs_col_ = cols_ - 1;

    Window* curs = curscr_;
    Window* std = stdscr_;
    Window* last = last_scr_;

    if ((curs && curs->Resize(lines_, cols_) == ERR) ||
        (std && std->Resize(lines_, cols_) == ERR) ||
        (last && last->Resize(lines_, cols_) == ERR))
        return ERR;

    if (last)
        last->Erase();
    if (curs)
        curs->clear_ = true;

    if (slk_win_)
    {
        Window* slk = slk_win_;

        if (slk && slk->Resize(slk_lines_, cols_) == ERR)
            return ERR;

        if (slk)
        {
            slk->Move(0, 0);
            slk->ClrToBot();
        }

        slk_initialize();
        SlkNoutRefresh();
    }

    if (std)
    {
        std->TouchWin();
        std->wnoutrefresh();
    }

    return OK;
}

bool Screen::IsTermResized()
{

    return resized_;
}

int Screen::SetTabSize(int tabsize)
{

    if (tabsize < 1)
        return ERR;

    tabsize_ = tabsize;

    return OK;
}

void Screen::GetVersion(PDC_VERSION* ver)
{
    if (!ver)
        return;

    ver->flags = 0
#ifdef PDCDEBUG
        | VersionFlag::DEBUG
#endif
        | VersionFlag::WIDE
        | VersionFlag::UTF8
#ifdef PDC_DLL_BUILD
        | VersionFlag::DLL
#endif
#ifdef PDC_RGB
        | VersionFlag::RGB
#endif
        ;

    ver->build = PDC_BUILD;
    ver->major = PDC_VER_MAJOR;
    ver->minor = PDC_VER_MINOR;
    ver->csize = static_cast<unsigned char>(sizeof(::chtype));
    ver->bsize = static_cast<unsigned char>(sizeof(bool));
}

void Screen::GetVersion(qor::ui::qurses::Version& ver)
{
    /* Fill the C++-typed struct from the PDC_VERSION form; field-by-field
     * copy so the two layouts never have to agree. */
    PDC_VERSION pv{};
    GetVersion(&pv);

    ver.flags = pv.flags;
    ver.build = pv.build;
    ver.major = pv.major;
    ver.minor = pv.minor;
    ver.csize = pv.csize;
    ver.bsize = pv.bsize;
}

}}}//qor::ui::qurses



