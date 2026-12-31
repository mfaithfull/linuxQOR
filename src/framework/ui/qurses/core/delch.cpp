// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/delch.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2a): pdcurses/delch.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wdelch/mvwdelch are Window methods; delch/mvdelch operate on stdscr and
 * live on Screen. The C API entry points are extern "C" trampolines.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <string.h>

namespace qor { namespace ui { namespace qurses {

int Window::DelCh()
{
    int y, x, maxx;
    chtype *temp1;


    if (!lines_)
        return ERR;

    y = cur_y_;
    x = cur_x_;
    maxx = max_x_ - 1;
    temp1 = &lines_[y][x];

    memmove(temp1, temp1 + 1, (maxx - x) * sizeof(chtype));

    /* account for window background */

    lines_[y][maxx] = bkgd_;

    last_ch_[y] = maxx;

    if ((first_ch_[y] == _NO_CHANGE) || (first_ch_[y] > x))
        first_ch_[y] = x;

    sync(this);

    return OK;
}

int Window::MvDelCh(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return DelCh();
}

int Screen::DelCh()
{

    return StdScr().DelCh();
}

int Screen::MvDelCh(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().DelCh();
}

}}}//qor::ui::qurses
