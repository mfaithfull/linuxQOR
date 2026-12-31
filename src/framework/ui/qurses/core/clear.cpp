// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/clear.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2a): pdcurses/clear.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * werase/wclear/wclrtobot/wclrtoeol are Window methods; erase/clear/clrtobot/
 * clrtoeol operate on stdscr and live on Screen. The C API entry points are
 * extern "C" trampolines (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::ClrToEol()
{
    int x, y, minx;
    chtype blank, *ptr;


    if (!lines_)
        return ERR;

    y = cur_y_;
    x = cur_x_;

    /* account for window background */

    blank = bkgd_;

    for (minx = x, ptr = &lines_[y][x]; minx < max_x_; minx++, ptr++)
        *ptr = blank;

    if (x < first_ch_[y] || first_ch_[y] == _NO_CHANGE)
        first_ch_[y] = x;

    last_ch_[y] = max_x_ - 1;

    sync(this);
    return OK;
}

int Window::ClrToBot()
{
    int savey, savex;


    if (!lines_)
        return ERR;

    savey = cur_y_;
    savex = cur_x_;

    if (cur_y_ + 1 < max_y_)
    {
        cur_x_ = 0;
        cur_y_++;
        for (; max_y_ > cur_y_; cur_y_++)
            ClrToEol();
        cur_y_ = savey;
        cur_x_ = savex;
    }
    ClrToEol();

    sync(this);
    return OK;
}

int Window::Erase()
{

    if (Move(0, 0) == ERR)
        return ERR;

    return ClrToBot();
}

int Window::Clear()
{

    if (!lines_)
        return ERR;

    clear_ = true;
    return Erase();
}

int Screen::ClrToEol()
{

    return StdScr().ClrToEol();
}

int Screen::ClrToBot()
{

    return StdScr().ClrToBot();
}

int Screen::Erase()
{

    return StdScr().Erase();
}

int Screen::Clear()
{

    return StdScr().Clear();
}

}}}//qor::ui::qurses
