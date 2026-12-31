// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/addchstr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/addchstr.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * waddchnstr/waddchstr/mvwaddchstr/mvwaddchnstr and the wide variants are
 * Window methods; addchstr/addchnstr/mvaddchstr/mvaddchnstr and the wide
 * variants operate on stdscr and live on Screen. The C API entry points are
 * extern "C" trampolines (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::AddChNStr(const chtype *ch, int n)
{
    int y, x, minx, maxx;
    chtype *ptr;


    if (!lines_ || !ch || !n || n < -1)
        return ERR;

    x = cur_x_;
    y = cur_y_;
    ptr = &(lines_[y][x]);

    if (n == -1 || n > max_x_ - x)
        n = max_x_ - x;

    minx = first_ch_[y];
    maxx = last_ch_[y];

    for (; n && *ch; n--, x++, ptr++, ch++)
    {
        if (*ptr != *ch)
        {
            if (x < minx || minx == _NO_CHANGE)
                minx = x;

            if (x > maxx)
                maxx = x;

            *ptr = *ch;
        }
    }

    first_ch_[y] = minx;
    last_ch_[y] = maxx;

    return OK;
}

int Window::AddChStr(const chtype *ch)
{

    return AddChNStr(ch, -1);
}

int Window::MvAddChStr(int y, int x, const chtype *ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddChStr(ch);
}

int Window::MvAddChNStr(int y, int x, const chtype *ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddChNStr(ch, n);
}

int Window::AddWChNStr(const cchar_t *wch, int n)
{

    return AddChNStr(wch, n);
}

int Window::AddWChStr(const cchar_t *wch)
{

    return AddWChNStr(wch, -1);
}

int Window::MvAddWChStr(int y, int x, const cchar_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddWChStr(wch);
}

int Window::MvAddWChNStr(int y, int x, const cchar_t *wch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddWChNStr(wch, n);
}

int Screen::AddChStr(const chtype *ch)
{

    return StdScr().AddChNStr(ch, -1);
}

int Screen::AddChNStr(const chtype *ch, int n)
{

    return StdScr().AddChNStr(ch, n);
}

int Screen::MvAddChStr(int y, int x, const chtype *ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddChNStr(ch, -1);
}

int Screen::MvAddChNStr(int y, int x, const chtype *ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddChNStr(ch, n);
}

int Screen::AddWChStr(const cchar_t *wch)
{

    return StdScr().AddWChNStr(wch, -1);
}

int Screen::AddWChNStr(const cchar_t *wch, int n)
{

    return StdScr().AddWChNStr(wch, n);
}

int Screen::MvAddWChStr(int y, int x, const cchar_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddWChNStr(wch, -1);
}

int Screen::MvAddWChNStr(int y, int x, const cchar_t *wch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddWChNStr(wch, n);
}

}}}//qor::ui::qurses
