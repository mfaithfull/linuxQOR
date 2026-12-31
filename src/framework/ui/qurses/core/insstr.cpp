// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/insstr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/insstr.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * winsnstr/winsstr/mvwinsstr/mvwinsnstr/wins_nwstr/wins_wstr/mvwins_wstr/
 * mvwins_nwstr are Window methods; insstr/insnstr/mvinsstr/mvinsnstr/
 * ins_wstr/ins_nwstr/mvins_wstr/mvins_nwstr operate on stdscr and live on
 * Screen. The C API entry points are extern "C" trampolines (decisions 1/2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <string.h>

namespace qor { namespace ui { namespace qurses {

int Window::InsNStr(const char *str, int n)
{
    wchar_t wstr[513], *p;
    int i;
    int len;


    if (!lines_ || !str)
        return ERR;

    len = static_cast<int>(strlen(str));

    if (n < 0 || n > len)
        n = len;

    if (n > 512)
        n = 512;

    p = wstr;
    i = 0;

    while (str[i] && i < n)
    {
        int retval = PDC_mbtowc(p, str + i, n - i);

        if (retval <= 0)
            break;
        p++;
        i += retval;
    }

    while (p > wstr)
        if (InsCh(*--p) == ERR)
            return ERR;

    return OK;
}

int Window::InsStr(const char *str)
{

    return InsNStr(str, -1);
}

int Window::MvInsStr(int y, int x, const char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsNStr(str, -1);
}

int Window::MvInsNStr(int y, int x, const char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsNStr(str, n);
}

int Window::InsNWStr(const wchar_t *wstr, int n)
{
    const wchar_t *p;
    int len;


    if (!lines_ || !wstr)
        return ERR;

    for (len = 0, p = wstr; *p; p++)
        len++;

    if (n < 0 || n > len)
        n = len;

    while (n)
        if (InsCh(wstr[--n]) == ERR)
            return ERR;

    return OK;
}

int Window::InsWStr(const wchar_t *wstr)
{

    return InsNWStr(wstr, -1);
}

int Window::MvInsWStr(int y, int x, const wchar_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsNWStr(wstr, -1);
}

int Window::MvInsNWStr(int y, int x, const wchar_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsNWStr(wstr, n);
}

int Screen::InsStr(const char *str)
{

    return StdScr().InsNStr(str, -1);
}

int Screen::MvInsStr(int y, int x, const char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsNStr(str, -1);
}

int Screen::InsNStr(const char *str, int n)
{

    return StdScr().InsNStr(str, n);
}

int Screen::MvInsNStr(int y, int x, const char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsNStr(str, n);
}

int Screen::InsWStr(const wchar_t *wstr)
{

    return StdScr().InsNWStr(wstr, -1);
}

int Screen::MvInsWStr(int y, int x, const wchar_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsNWStr(wstr, -1);
}

int Screen::InsNWStr(const wchar_t *wstr, int n)
{

    return StdScr().InsNWStr(wstr, n);
}

int Screen::MvInsNWStr(int y, int x, const wchar_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsNWStr(wstr, n);
}

}}}//qor::ui::qurses
