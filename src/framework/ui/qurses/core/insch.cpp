// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/insch.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/insch.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * winsch/mvwinsch/winsrawch/mvwinsrawch/wins_wch/mvwins_wch are Window
 * methods; insch/mvinsch/insrawch/mvinsrawch/ins_wch/mvins_wch operate on
 * stdscr and live on Screen. The C API entry points are extern "C"
 * trampolines (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <string.h>

namespace qor { namespace ui { namespace qurses {

int Window::InsCh(chtype ch)
{
    int x, y;
    chtype attr;
    bool xlat;


    if (!lines_)
        return ERR;

    x = cur_x_;
    y = cur_y_;

    if (y > max_y_ || x > max_x_ || y < 0 || x < 0)
        return ERR;

    xlat = !Screen::Get().raw_out_ && !(ch & A_ALTCHARSET);
    attr = ch & A_ATTRIBUTES;
    ch &= A_CHARTEXT;

    if (xlat && (ch < ' ' || ch == 0x7f))
    {
        int x2;

        switch (ch)
        {
        case '\t':
            for (x2 = ((x / Screen::Get().TabSize()) + 1) * Screen::Get().TabSize(); x < x2; x++)
            {
                if (InsCh(attr | ' ') == ERR)
                    return ERR;
            }
            return OK;

        case '\n':
            ClrToEol();
            break;

        case 0x7f:
            if (InsCh(attr | '?') == ERR)
                return ERR;

            return InsCh(attr | '^');

        default:
            if (InsCh(attr | (ch + '@')) == ERR)
                return ERR;

            return InsCh(attr | '^');
        }
    }
    else
    {
        int maxx;
        chtype *temp;

        if (!(attr & A_COLOR))
            attr |= attrs_;

        if (!(attr & A_COLOR))
            attr |= bkgd_ & A_ATTRIBUTES;
        else
            attr |= bkgd_ & (A_ATTRIBUTES ^ A_COLOR);

        if (ch == ' ')
            ch = bkgd_ & A_CHARTEXT;

        ch |= attr;

        maxx = max_x_;
        temp = &lines_[y][x];

        memmove(temp + 1, temp, (maxx - x - 1) * sizeof(chtype));

        last_ch_[y] = maxx - 1;

        if ((first_ch_[y] == _NO_CHANGE) || (first_ch_[y] > x))
            first_ch_[y] = x;

        *temp = ch;
    }

    sync(this);

    return OK;
}

int Window::MvInsCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsCh(ch);
}

int Window::InsRawCh(chtype ch)
{

    if ((ch & A_CHARTEXT) < ' ' || (ch & A_CHARTEXT) == 0x7f)
        ch |= A_ALTCHARSET;

    return InsCh(ch);
}

int Window::MvInsRawCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsRawCh(ch);
}

int Window::InsWCh(const cchar_t *wch)
{

    return wch ? InsCh(*wch) : ERR;
}

int Window::MvInsWCh(int y, int x, const cchar_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return InsWCh(wch);
}

int Screen::InsCh(chtype ch)
{

    return StdScr().InsCh(ch);
}

int Screen::MvInsCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsCh(ch);
}

int Screen::InsRawCh(chtype ch)
{

    return StdScr().InsRawCh(ch);
}

int Screen::MvInsRawCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsRawCh(ch);
}

int Screen::InsWCh(const cchar_t *wch)
{

    return StdScr().InsWCh(wch);
}

int Screen::MvInsWCh(int y, int x, const cchar_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().InsWCh(wch);
}

}}}//qor::ui::qurses
