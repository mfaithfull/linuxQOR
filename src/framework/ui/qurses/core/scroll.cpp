// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/scroll.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2a): pdcurses/scroll.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wscrl/scroll are Window methods; scrl operates on stdscr and lives on
 * Screen. The C API entry points are extern "C" trampolines (decisions 1/2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::Scroll(int n)
{
    int i, l, dir, start, end;
    chtype blank, *temp;

    /* Check if window scrolls. Valid for window AND pad */

    if (!lines_ || !scroll_ || !n)
        return ERR;

    blank = bkgd_;

    if (n > 0)
    {
        start = top_marg_;
        end = bottom_marg_;
        dir = 1;
    }
    else
    {
        start = bottom_marg_;
        end = top_marg_;
        dir = -1;
    }

    for (l = 0; l < (n * dir); l++)
    {
        temp = lines_[start];

        /* re-arrange line pointers */

        for (i = start; i != end; i += dir)
            lines_[i] = lines_[i + dir];

        lines_[end] = temp;

        /* make a blank line */

        for (i = 0; i < max_x_; i++)
            *temp++ = blank;
    }

    TouchLine(top_marg_, bottom_marg_ - top_marg_ + 1);

    sync(this);
    return OK;
}

int Window::Scroll()
{

    return Scroll(1);
}

int Screen::Scrl(int n)
{

    return StdScr().Scroll(n);
}

}}}//qor::ui::qurses
