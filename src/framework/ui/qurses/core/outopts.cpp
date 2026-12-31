// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/outopts.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/outopts.c converted (§3.2).
 *
 * Window-level: clearok/idlok/idcok/immedok/leaveok/wsetscrreg/
 * wgetscrreg/scrollok and the is_* queries. Screen-level: raw_output
 * (sets raw_out_) and setscrreg (stdscr).
 * leaveok() cross-calls Screen::curs_set (kernel.c conversion).
 *
 * The C API entry points are extern "C" trampolines.
 *
 * Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win struct is dissolved into
 * direct Window members; the option fields are read/written directly.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"


namespace qor { namespace ui { namespace qurses {

/*----------------------------------------------------------------------
 * Window-level output options
 *----------------------------------------------------------------------*/

int Window::ClearOk(bool bf)
{

    if (!lines_)
        return ERR;

    clear_ = bf;

    return OK;
}

int Window::Idlok(bool bf)
{
    (void) bf;


    return OK;
}

void Window::Idcok(bool bf)
{
    (void) bf;

}

void Window::ImmedOk(bool bf)
{

    immed_ = bf;
}

int Window::LeaveOk(bool bf)
{

    if (!lines_)
        return ERR;

    leaveit_ = bf;

    Screen::Get().CursSet(!bf);

    return OK;
}

int Window::SetScrReg(int top, int bottom)
{

    if (lines_ && 0 <= top && top <= cur_y_ &&
        cur_y_ <= bottom && bottom < max_y_)
    {
        top_marg_ = top;
        bottom_marg_ = bottom;

        return OK;
    }
    else
        return ERR;
}

int Window::GetScrReg(int *top, int *bot)
{

    if (!lines_ || !top || !bot)
        return ERR;

    *top = top_marg_;
    *bot = bottom_marg_;

    return OK;
}

int Window::ScrollOk(bool bf)
{

    if (!lines_)
        return ERR;

    scroll_ = bf;

    return OK;
}

bool Window::IsCleared() const
{

    if (!lines_)
        return false;

    return clear_;
}

bool Window::IsIdlok() const
{

    return false;
}

bool Window::IsIdcok() const
{

    return false;
}

bool Window::IsImmedOk() const
{

    if (!lines_)
        return false;

    return immed_;
}

bool Window::IsLeaveOk() const
{

    if (!lines_)
        return false;

    return leaveit_;
}

bool Window::IsScrollOk() const
{

    if (!lines_)
        return false;

    return scroll_;
}

/*----------------------------------------------------------------------
 * Screen-level output options
 *----------------------------------------------------------------------*/

int Screen::RawOutput(bool bf)
{

    if (!started_)
        return ERR;

    raw_out_ = bf;

    return OK;
}

int Screen::SetScrReg(int top, int bottom)
{

    return StdScr().SetScrReg(top, bottom);
}

}}}//qor::ui::qurses
