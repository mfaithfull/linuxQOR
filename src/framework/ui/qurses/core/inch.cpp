// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/inch.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2b): pdcurses/inch.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * winch/mvwinch/win_wch/mvwin_wch are Window methods; inch/mvinch/in_wch/
 * mvin_wch operate on stdscr and live on Screen. The C API entry points are
 * extern "C" trampolines (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

chtype Window::Inch()
{

    if (!lines_)
        return static_cast<chtype>(ERR);

    return lines_[cur_y_][cur_x_];
}

chtype Window::MvInch(int y, int x)
{

    if (Move(y, x) == ERR)
        return static_cast<chtype>(ERR);

    return lines_[cur_y_][cur_x_];
}

int Window::InWCh(cchar_t *wcval)
{

    if (!lines_ || !wcval)
        return ERR;

    *wcval = lines_[cur_y_][cur_x_];

    return OK;
}

int Window::MvInWCh(int y, int x, cchar_t *wcval)
{

    if (!wcval || (Move(y, x) == ERR))
        return ERR;

    *wcval = lines_[cur_y_][cur_x_];

    return OK;
}

chtype Screen::Inch()
{

    return StdScr().Inch();
}

chtype Screen::MvInch(int y, int x)
{

    if (Move(y, x) == ERR)
        return static_cast<chtype>(ERR);

    return StdScr().Inch();
}

int Screen::InWCh(cchar_t *wcval)
{

    return StdScr().InWCh(wcval);
}

int Screen::MvInWCh(int y, int x, cchar_t *wcval)
{

    if (!wcval || (Move(y, x) == ERR))
        return ERR;

    return StdScr().InWCh(wcval);
}

}}}//qor::ui::qurses
