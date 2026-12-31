// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/addch.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/addch.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * waddch/mvwaddch/wechochar/waddrawch/mvwaddrawch/wadd_wch/mvwadd_wch/
 * wecho_wchar are Window methods; addch/mvaddch/echochar/addrawch/
 * mvaddrawch/add_wch/mvadd_wch/echo_wchar operate on stdscr and live on
 * Screen. The C API entry points are extern "C" trampolines (decisions 1/2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::AddCh(chtype ch)
{
    int x, y;
    chtype text, attr;
    bool xlat;


    if (!lines_ || !Screen::Get().alive())
        return ERR;

    x = cur_x_;
    y = cur_y_;

    if (y > max_y_ || x > max_x_ || y < 0 || x < 0)
        return ERR;

    xlat = !Screen::Get().raw_out_ && !(ch & A_ALTCHARSET);
    text = ch & A_CHARTEXT;
    attr = ch & A_ATTRIBUTES;

    if (xlat && (text < ' ' || text == 0x7f))
    {
        int x2;

        switch (text)
        {
        case '\t':
            for (x2 = ((x / Screen::Get().TabSize()) + 1) * Screen::Get().TabSize(); x < x2; x++)
            {
                if (AddCh(attr | ' ') == ERR)
                    return ERR;

                if (!cur_x_)
                    break;
            }
            return OK;

        case '\n':
            if (!Screen::Get().raw_out_)
                x = 0;

            ClrToEol();

            if (++y > bottom_marg_)
            {
                y--;

                if (Scroll(1) == ERR)
                    return ERR;
            }

            break;

        case '\b':
            if (--x < 0)
        case '\r':
                x = 0;

            break;

        case 0x7f:
            if (AddCh(attr | '^') == ERR)
                return ERR;

            return AddCh(attr | '?');

        default:
            if (AddCh(attr | '^') == ERR)
                return ERR;

            return AddCh(ch + '@');
        }
    }
    else
    {
        if (!(attr & A_COLOR))
            attr |= attrs_;

        if (!(attr & A_COLOR))
            attr |= bkgd_ & A_ATTRIBUTES;
        else
            attr |= bkgd_ & (A_ATTRIBUTES ^ A_COLOR);

        if (text == ' ')
            text = bkgd_ & A_CHARTEXT;

        text |= attr;

        if (lines_[y][x] != text)
        {
            if (first_ch_[y] == _NO_CHANGE)
                first_ch_[y] = last_ch_[y] = x;
            else
                if (x < first_ch_[y])
                    first_ch_[y] = x;
                else
                    if (x > last_ch_[y])
                        last_ch_[y] = x;

            lines_[y][x] = text;
        }

        if (++x >= max_x_)
        {
            x = 0;

            if (++y > bottom_marg_)
            {
                y--;

                if (Scroll(1) == ERR)
                {
                    sync(this);
                    return ERR;
                }
            }
        }
    }

    cur_x_ = x;
    cur_y_ = y;

    if (immed_)
        wrefresh();
    if (sync_)
        SyncUp();

    return OK;
}

int Window::MvAddCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddCh(ch);
}

int Window::EchoChar(chtype ch)
{

    if (AddCh(ch) == ERR)
        return ERR;

    return refresh();
}

int Window::AddRawCh(chtype ch)
{

    if ((ch & A_CHARTEXT) < ' ' || (ch & A_CHARTEXT) == 0x7f)
        ch |= A_ALTCHARSET;

    return AddCh(ch);
}

int Window::MvAddRawCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddRawCh(ch);
}

int Window::AddWCh(const cchar_t *wch)
{

    return wch ? AddCh(*wch) : ERR;
}

int Window::MvAddWCh(int y, int x, const cchar_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return AddWCh(wch);
}

int Window::EchoWChar(const cchar_t *wch)
{

    if (!wch || (AddWCh(wch) == ERR))
        return ERR;

    return refresh();
}

int Screen::AddCh(chtype ch)
{

    return StdScr().AddCh(ch);
}

int Screen::MvAddCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddCh(ch);
}

int Screen::EchoChar(chtype ch)
{

    return StdScr().EchoChar(ch);
}

int Screen::AddRawCh(chtype ch)
{

    return StdScr().AddRawCh(ch);
}

int Screen::MvAddRawCh(int y, int x, chtype ch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddRawCh(ch);
}

int Screen::AddWCh(const cchar_t *wch)
{

    return StdScr().AddWCh(wch);
}

int Screen::MvAddWCh(int y, int x, const cchar_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().AddWCh(wch);
}

int Screen::EchoWChar(const cchar_t *wch)
{

    return StdScr().EchoWChar(wch);
}

}}}//qor::ui::qurses
