// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/addstr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/addstr.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * waddnstr/waddstr/mvwaddstr/mvwaddnstr/waddnwstr/waddwstr/mvwaddwstr/
 * mvwaddnwstr are Window methods; addstr/addnstr/mvaddstr/mvaddnstr/
 * addwstr/addnwstr/mvaddwstr/mvaddnwstr operate on stdscr and live on
 * Screen. The C API entry points are extern "C" trampolines (decisions 1/2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::AddNStr(const char *str, int n)
{
    int i = 0;


    if (!lines_ || !str)
        return ERR;

    while (str[i] && (i < n || n < 0))
    {
        wchar_t wch;
        int retval = PDC_mbtowc(&wch, str + i, n >= 0 ? n - i : 6);

        if (retval <= 0)
            return OK;

        i += retval;

        if (AddCh(wch) == ERR)
            return ERR;
    }

    return OK;
}

int Window::AddStr(const char *str)
{

    return AddNStr(str, -1);
}

int Window::MvAddStr(int y, int x, const char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddNStr(str, -1);
}

int Window::MvAddNStr(int y, int x, const char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddNStr(str, n);
}

int Window::AddNWStr(const wchar_t *wstr, int n)
{
    int i = 0;


    if (!lines_ || !wstr)
        return ERR;

    while (wstr[i] && (i < n || n < 0))
    {
        chtype wch = wstr[i++];

        if (AddCh(wch) == ERR)
            return ERR;
    }

    return OK;
}

int Window::AddWStr(const wchar_t *wstr)
{

    return AddNWStr(wstr, -1);
}

int Window::MvAddWStr(int y, int x, const wchar_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddNWStr(wstr, -1);
}

int Window::MvAddNWStr(int y, int x, const wchar_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddNWStr(wstr, n);
}

int Screen::AddStr(const char *str)
{

    return StdScr().AddNStr(str, -1);
}

int Screen::AddNStr(const char *str, int n)
{

    return StdScr().AddNStr(str, n);
}

int Screen::MvAddStr(int y, int x, const char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddNStr(str, -1);
}

int Screen::MvAddNStr(int y, int x, const char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddNStr(str, n);
}

int Screen::AddWStr(const wchar_t *wstr)
{

    return StdScr().AddNWStr(wstr, -1);
}

int Screen::AddNWStr(const wchar_t *wstr, int n)
{

    return StdScr().AddNWStr(wstr, n);
}

int Screen::MvAddWStr(int y, int x, const wchar_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddNWStr(wstr, -1);
}

int Screen::MvAddNWStr(int y, int x, const wchar_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddNWStr(wstr, n);
}

}}}//qor::ui::qurses
