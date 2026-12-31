// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/inchstr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/inchstr.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * winchnstr/winchstr/mvwinchstr/mvwinchnstr and the wide variants are Window
 * methods; inchstr/inchnstr/mvinchstr/mvinchnstr and the wide variants operate
 * on stdscr and live on Screen. The C API entry points are extern "C"
 * trampolines (decisions 1 and 2).
 *
 * Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win struct is dissolved into
 * direct Window members; the stdscr-level wrappers read stdscr's members
 * through the Screen friendship.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::InChNStr(chtype *ch, int n)
{
    chtype *src;
    int i;


    if (!lines_ || !ch || n < 0)
        return ERR;

    if ((cur_x_ + n) > max_x_)
        n = max_x_ - cur_x_;

    src = lines_[cur_y_] + cur_x_;

    for (i = 0; i < n; i++)
        *ch++ = *src++;

    *ch = static_cast<chtype>(0);

    return OK;
}

int Window::InChStr(chtype *ch)
{

    return InChNStr(ch, max_x_ - cur_x_);
}

int Window::MvInChStr(int y, int x, chtype *ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InChStr(ch);
}

int Window::MvInChNStr(int y, int x, chtype *ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InChNStr(ch, n);
}

int Window::InWChNStr(cchar_t *wch, int n)
{
    return InChNStr(wch, n);
}

int Window::InWChStr(cchar_t *wch)
{
    return InWChNStr(wch, max_x_ - cur_x_);
}

int Window::MvInWChStr(int y, int x, cchar_t *wch)
{
    if (Move(y, x) == ERR)
        return ERR;

    return InWChStr(wch);
}

int Window::MvInWChNStr(int y, int x, cchar_t *wch, int n)
{
    if (Move(y, x) == ERR)
        return ERR;

    return InWChNStr(wch, n);
}

int Screen::InChStr(chtype *ch)
{

    return StdScr().InChNStr(ch, StdScr().max_x_ - StdScr().cur_x_);
}

int Screen::MvInChStr(int y, int x, chtype *ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InChNStr(ch, StdScr().max_x_ - StdScr().cur_x_);
}

int Screen::InChNStr(chtype *ch, int n)
{

    return StdScr().InChNStr(ch, n);
}

int Screen::MvInChNStr(int y, int x, chtype *ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InChNStr(ch, n);
}

int Screen::InWChStr(cchar_t *wch)
{

    return StdScr().InWChNStr(wch, StdScr().max_x_ - StdScr().cur_x_);
}

int Screen::MvInWChStr(int y, int x, cchar_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InWChNStr(wch, StdScr().max_x_ - StdScr().cur_x_);
}

int Screen::InWChNStr(cchar_t *wch, int n)
{

    return StdScr().InWChNStr(wch, n);
}

int Screen::MvInWChNStr(int y, int x, cchar_t *wch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InWChNStr(wch, n);
}

}}}//qor::ui::qurses
