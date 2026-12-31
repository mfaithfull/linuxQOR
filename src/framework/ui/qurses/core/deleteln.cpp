// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/deleteln.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2a): pdcurses/deleteln.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wdeleteln/mvwdeleteln/winsdelln/winsertln/mvwinsertln are Window methods;
 * deleteln/mvdeleteln/insdelln/insertln/mvinsertln operate on stdscr and live
 * on Screen. The C API entry points are extern "C" trampolines.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::DelLine()
{
    chtype blank, *temp, *ptr;
    int y;


    if (!lines_)
        return ERR;

    /* account for window background */

    blank = bkgd_;

    temp = lines_[cur_y_];

    for (y = cur_y_; y < bottom_marg_; y++)
    {
        lines_[y] = lines_[y + 1];
        first_ch_[y] = 0;
        last_ch_[y] = max_x_ - 1;
    }

    for (ptr = temp; (ptr - temp < max_x_); ptr++)
        *ptr = blank;           /* make a blank line */

    if (cur_y_ <= bottom_marg_)
    {
        first_ch_[bottom_marg_] = 0;
        last_ch_[bottom_marg_] = max_x_ - 1;
        lines_[bottom_marg_] = temp;
    }

    return OK;
}

int Window::MvDelLine(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return DelLine();
}

int Window::InsDelLn(int n)
{
    int i;


    if (!lines_)
        return ERR;

    if (n > 0)
    {
        for (i = 0; i < n; i++)
            if (InsLine() == ERR)
                return ERR;
    }
    else if (n < 0)
    {
        n = -n;
        for (i = 0; i < n; i++)
            if (DelLine() == ERR)
                return ERR;
    }

    return OK;
}

int Window::InsLine()
{
    chtype blank, *temp, *end;
    int y;


    if (!lines_)
        return ERR;

    /* account for window background */

    blank = bkgd_;

    temp = lines_[max_y_ - 1];

    for (y = max_y_ - 1; y > cur_y_; y--)
    {
        lines_[y] = lines_[y - 1];
        first_ch_[y] = 0;
        last_ch_[y] = max_x_ - 1;
    }

    lines_[cur_y_] = temp;

    for (end = &temp[max_x_ - 1]; temp <= end; temp++)
        *temp = blank;

    first_ch_[cur_y_] = 0;
    last_ch_[cur_y_] = max_x_ - 1;

    return OK;
}

int Window::MvInsLine(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsLine();
}

int Screen::DelLine()
{

    return StdScr().DelLine();
}

int Screen::MvDelLine(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().DelLine();
}

int Screen::Insdelln(int n)
{

    return StdScr().InsDelLn(n);
}

int Screen::InsertLine()
{

    return StdScr().InsLine();
}

int Screen::MvInsertLine(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsLine();
}

}}}//qor::ui::qurses
