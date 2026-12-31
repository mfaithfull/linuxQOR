// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/getstr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 4): pdcurses/getstr.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wgetnstr/wgetstr/mwgetstr/mwgetnstr and the wide wgetn_wstr/wget_wstr/
 * mvwget_wstr/mvwgetn_wstr are Window methods; the stdscr wrappers
 * (getstr/mvgetstr/getnstr/mvgetnstr/get_wstr/mvget_wstr/getn_wstr/
 * mvgetn_wstr) are Screen methods. wgetn_wstr saves/restores
 * cbreak_/echo_ and win->_nodelay and cross-calls Screen::cbreak
 * (§3.2). The input-mode state is Screen-owned (step 7c field migration,
 * §2.2). The C API entry points are extern "C" trampolines.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"


#define MAXLINE 255

namespace qor { namespace ui { namespace qurses {

/*----------------------------------------------------------------------
 * Window-level string input
 *----------------------------------------------------------------------*/

int Window::GetNWStr(wint_t *wstr, int n)
{
    int ch, i, num, x, chars;
    wint_t *p;
    bool stop, oldecho, oldcbreak, oldnodelay;


    if (!lines_ || !wstr)
        return ERR;

    chars = 0;
    p = wstr;
    stop = false;

    x = cur_x_;

    oldcbreak = Screen::Get().cbreak_; /* remember states */
    oldecho = Screen::Get().echo_;
    oldnodelay = nodelay_;

    Screen::Get().echo_ = false;       /* we do echo ourselves */
    Screen::Get().CBreak();               /* ensure each key is returned immediately */
    nodelay_ = false;  /* don't return -1 */

    refresh();

    while (!stop)
    {
        ch = GetCh();

        switch (ch)
        {

        case '\t':
            ch = ' ';
            num = Screen::Get().TabSize() - (cur_x_ - x) % Screen::Get().TabSize();
            for (i = 0; i < num; i++)
            {
                if (chars < n)
                {
                    if (oldecho)
                        AddCh(static_cast<chtype>(ch));
                    *p++ = static_cast<wint_t>(ch);
                    ++chars;
                }
                else
                    Screen::Get().Beep();
            }
            break;

        case _ECHAR:        /* CTRL-H -- Delete character */
            if (p > wstr)
            {
                if (oldecho)
                    AddStr("\b \b");
                ch = *--p;
                if ((ch < ' ') && oldecho)
                    AddStr("\b \b");
                chars--;
            }
            break;

        case _DLCHAR:       /* CTRL-U -- Delete line */
            while (p > wstr)
            {
                if (oldecho)
                    AddStr("\b \b");
                ch = *--p;
                if ((ch < ' ') && oldecho)
                    AddStr("\b \b");
            }
            chars = 0;
            break;

        case _DWCHAR:       /* CTRL-W -- Delete word */

            while ((p > wstr) && (*(p - 1) == ' '))
            {
                if (oldecho)
                    AddStr("\b \b");

                --p;        /* remove space */
                chars--;
            }
            while ((p > wstr) && (*(p - 1) != ' '))
            {
                if (oldecho)
                    AddStr("\b \b");

                ch = *--p;
                if ((ch < ' ') && oldecho)
                    AddStr("\b \b");
                chars--;
            }
            break;

        case '\n':
        case '\r':
            stop = true;
            if (oldecho)
                AddCh(static_cast<chtype>('\n'));
            break;

        default:
            if (chars < n)
            {
                if (!Screen::Get().key_code_)
                {
                    *p++ = static_cast<wint_t>(ch);
                    if (oldecho)
                        AddCh(static_cast<chtype>(ch));
                    chars++;
                }
            }
            else
                Screen::Get().Beep();

            break;

        }

        refresh();
    }

    *p = '\0';

    Screen::Get().echo_ = oldecho;     /* restore old settings */
    Screen::Get().cbreak_ = oldcbreak;
    nodelay_ = oldnodelay;

    return OK;
}

int Window::GetNStr(char *str, int n)
{
    wchar_t wstr[MAXLINE + 1];
    wint_t wintstr[MAXLINE + 1];
    int i;

    if (n < 0 || n > MAXLINE)
        n = MAXLINE;

    if (GetNWStr(wintstr, n) == ERR)
        return ERR;
    for (i = 0; i < n; ++i) {
        wstr[i] = static_cast<wchar_t>(wintstr[i]);
    }

    return static_cast<int>(::PDC_wcstombs(str, wstr, static_cast<size_t>(n)));
}

int Window::GetStr(char *str)
{

    return GetNStr(str, MAXLINE);
}

int Window::MvGetStr(int y, int x, char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return GetNStr(str, MAXLINE);
}

int Window::MvGetNStr(int y, int x, char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return GetNStr(str, n);
}

int Window::GetWStr(wint_t *wstr)
{

    return GetNWStr(wstr, MAXLINE);
}

int Window::MvGetWStr(int y, int x, wint_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return GetNWStr(wstr, MAXLINE);
}

int Window::MvGetNWStr(int y, int x, wint_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return GetNWStr(wstr, n);
}

/*----------------------------------------------------------------------
 * Screen-level string input (stdscr wrappers)
 *----------------------------------------------------------------------*/

int Screen::GetStr(char *str)
{

    return StdScr().GetNStr(str, MAXLINE);
}

int Screen::MvGetStr(int y, int x, char *str)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().GetNStr(str, MAXLINE);
}

int Screen::GetNStr(char *str, int n)
{

    return StdScr().GetNStr(str, n);
}

int Screen::MvGetNStr(int y, int x, char *str, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().GetNStr(str, n);
}

int Screen::GetWStr(wint_t *wstr)
{

    return StdScr().GetNWStr(wstr, MAXLINE);
}

int Screen::MvGetWStr(int y, int x, wint_t *wstr)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().GetNWStr(wstr, MAXLINE);
}

int Screen::GetNWStr(wint_t *wstr, int n)
{

    return StdScr().GetNWStr(wstr, n);
}

int Screen::MvGetNWStr(int y, int x, wint_t *wstr, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().GetNWStr(wstr, n);
}

}}}//qor::ui::qurses
