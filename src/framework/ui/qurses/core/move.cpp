// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/move.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2a): pdcurses/move.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wmove() is a Window method; wmove() and mvcur() operate at the screen level
 * (stdscr / the physical cursor) and live on Screen. The C API entry points
 * are extern "C" trampolines (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::Move(int y, int x)
{

    if (x < 0 || y < 0 || x >= max_x_ || y >= max_y_)
        return ERR;

    cur_x_ = x;
    cur_y_ = y;

    return OK;
}

int Screen::Move(int y, int x)
{
    return StdScr().Move(y, x);
}

int Screen::MvCur(int oldrow, int oldcol, int newrow, int newcol)
{
    (void) oldrow;
    (void) oldcol;


    if (!started_ || newrow < 0 || newrow >= lines_ ||
        newcol < 0 || newcol >= cols_)
        return ERR;

    platform().gotoyx(newrow, newcol);
    set_cursor_row(newrow);
    set_cursor_col(newcol);

    return OK;
}

}}}//qor::ui::qurses
