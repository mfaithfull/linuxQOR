// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/getyx.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2a): pdcurses/getyx.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * The scalar coordinate accessors are Window methods; setsyx reaches into
 * curscr and lives on Screen. The getyx/getbegyx/getmaxyx/getparyx/getsyx
 * macros in curses.h stay macros (they expand to these accessors); the C API
 * entry points are extern "C" trampolines (decisions 1/2).
 *
 * Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win struct is dissolved into
 * direct Window members, so the scalar accessors read the members directly
 * (there is no win_ handle).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::GetBegY() const
{

    return beg_y_;
}

int Window::GetBegX() const
{

    return beg_x_;
}

int Window::GetCurY() const
{

    return cur_y_;
}

int Window::GetCurX() const
{

    return cur_x_;
}

int Window::GetParY() const
{

    return par_y_;
}

int Window::GetParX() const
{

    return par_x_;
}

int Window::GetMaxY() const
{

    return max_y_;
}

int Window::GetMaxX() const
{

    return max_x_;
}

void Screen::SetSyx(int y, int x)
{

    Window& c = CursCr();

    if (!c.Lines())
        return;

    c.leaveit_ = (y == -1 || x == -1);

    if (!c.leaveit_)
        c.Move(y, x);
}

}}}//qor::ui::qurses
