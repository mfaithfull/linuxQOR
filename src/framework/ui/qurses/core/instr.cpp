// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/instr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/instr.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * winnstr/winstr/mvwinstr/mvwinnstr/winnwstr/winwstr/mvwinwstr/mvwinnwstr
 * are Window methods; instr/innstr/mvinstr/mvinnstr/inwstr/innwstr/
 * mvinwstr/mvinnwstr operate on stdscr and live on Screen. The C API entry
 * points are extern "C" trampolines (decisions 1 and 2).
 *
 * Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win struct is dissolved into
 * direct Window members; the stdscr-level wrappers read stdscr's members
 * through the Screen friendship.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::InNStr(char *str, int n)
{
    wchar_t wstr[513];

    if (n < 0 || n > 512)
        n = 512;

    if (InNWStr(wstr, n) == ERR)
        return ERR;

    return static_cast<int>(PDC_wcstombs(str, wstr, n));
}

int Window::InStr(char *str)
{

    return (ERR == InNStr(str, max_x_)) ? ERR : OK;
}

int Window::MvInStr(int y, int x, char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return (ERR == InNStr(str, max_x_)) ? ERR : OK;
}

int Window::MvInNStr(int y, int x, char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InNStr(str, n);
}

int Window::InNWStr(wchar_t *wstr, int n)
{
    chtype *src;
    int i;


    if (!lines_ || !wstr)
        return ERR;

    if (n < 0 || (cur_x_ + n) > max_x_)
        n = max_x_ - cur_x_;

    src = lines_[cur_y_] + cur_x_;

    for (i = 0; i < n; i++)
        wstr[i] = src[i] & A_CHARTEXT;

    wstr[i] = L'\0';

    return i;
}

int Window::InWStr(wchar_t *wstr)
{

    return (ERR == InNWStr(wstr, max_x_)) ? ERR : OK;
}

int Window::MvInWStr(int y, int x, wchar_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return (ERR == InNWStr(wstr, max_x_)) ? ERR : OK;
}

int Window::MvInNWStr(int y, int x, wchar_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InNWStr(wstr, n);
}

int Screen::InStr(char *str)
{

    return (ERR == StdScr().InNStr(str, StdScr().max_x_)) ? ERR : OK;
}

int Screen::MvInStr(int y, int x, char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return (ERR == StdScr().InNStr(str, StdScr().max_x_)) ? ERR : OK;
}

int Screen::MvInNStr(int y, int x, char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InNStr(str, n);
}

int Screen::InWStr(wchar_t *wstr)
{

    return (ERR == StdScr().InNWStr(wstr, StdScr().max_x_)) ? ERR : OK;
}

int Screen::MvInWStr(int y, int x, wchar_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return (ERR == StdScr().InNWStr(wstr, StdScr().max_x_)) ? ERR : OK;
}

int Screen::InNWStr(wchar_t *wstr, int n)
{

    return StdScr().InNWStr(wstr, n);
}

int Screen::MvInNWStr(int y, int x, wchar_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InNWStr(wstr, n);
}

}}}//qor::ui::qurses
