// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/bkgd.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2c): pdcurses/bkgd.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wbkgd/wbkgdset/getbkgd/wbkgrnd/wbkgrndset/wgetbkgrnd are Window methods;
 * bkgd/bkgdset/bkgrnd/bkgrndset/getbkgrnd operate on stdscr and live on
 * Screen. The C API entry points are extern "C" trampolines (decisions 1/2).
 *
 * Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win struct is dissolved into
 * direct Window members; bkgd_ is read/written directly.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::Bkgd(chtype ch)
{
    int x, y;
    chtype oldcolr, oldch, newcolr, newch, colr, attr;
    chtype oldattr = 0, newattr = 0;
    chtype *winptr;


    if (!lines_)
        return ERR;

    if (bkgd_ == ch)
        return OK;

    oldcolr = bkgd_ & A_COLOR;
    if (oldcolr)
        oldattr = (bkgd_ & A_ATTRIBUTES) ^ oldcolr;

    oldch = bkgd_ & A_CHARTEXT;

    BkgdSet(ch);

    newcolr = bkgd_ & A_COLOR;
    if (newcolr)
        newattr = (bkgd_ & A_ATTRIBUTES) ^ newcolr;

    newch = bkgd_ & A_CHARTEXT;

    for (y = 0; y < max_y_; y++)
    {
        for (x = 0; x < max_x_; x++)
        {
            winptr = lines_[y] + x;

            ch = *winptr;

            colr = ch & A_COLOR;
            attr = ch & (A_ATTRIBUTES ^ A_COLOR);

            if (colr == oldcolr)
                colr = newcolr;

            attr ^= oldattr;
            attr |= newattr;

            ch &= A_CHARTEXT;
            if (ch == oldch)
                ch = newch;

            ch |= (attr | colr);

            *winptr = ch;
        }
    }

    TouchWin();
    sync(this);
    return OK;
}

void Window::BkgdSet(chtype ch)
{

    if (!(ch & A_CHARTEXT))
        ch |= ' ';

    bkgd_ = ch;
}

chtype Window::GetBkgd()
{

    return bkgd_;
}

int Window::Bkgrnd(const cchar_t *wch)
{

    return wch ? Bkgd(*wch) : ERR;
}

void Window::BkgrndSet(const cchar_t *wch)
{

    if (wch)
        BkgdSet(*wch);
}

int Window::GetBkgrnd(cchar_t *wch)
{

    if (!lines_ || !wch)
        return ERR;

    *wch = bkgd_;

    return OK;
}

int Screen::Bkgd(chtype ch)
{

    return StdScr().Bkgd(ch);
}

void Screen::BkgdSet(chtype ch)
{

    StdScr().BkgdSet(ch);
}

int Screen::Bkgrnd(const cchar_t *wch)
{

    return StdScr().Bkgrnd(wch);
}

void Screen::BkgrndSet(const cchar_t *wch)
{

    StdScr().BkgrndSet(wch);
}

int Screen::GetBkgrnd(cchar_t *wch)
{

    return StdScr().GetBkgrnd(wch);
}

}}}//qor::ui::qurses
