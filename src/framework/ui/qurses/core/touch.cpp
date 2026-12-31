// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/touch.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2a): pdcurses/touch.c converted into the
 * C++ qor::ui::qurses::Window class.
 *
 * The C API entry points are extern "C" trampolines (decision 2). touchAll /
 * anyTouched are struct-level cores used by internal callers (makeNew, mvwin,
 * wsyncup, wsyncdown); they take Window* directly now that the _win handle is
 * dissolved into the Window members (step 7 field migration).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

void Window::touchAll(Window* win)
{
    int i;

    for (i = 0; i < win->max_y_; i++)
    {
        win->first_ch_[i] = 0;
        win->last_ch_[i] = win->max_x_ - 1;
    }
}

bool Window::anyTouched(const Window* win)
{
    int i;

    if (win)
        for (i = 0; i < win->max_y_; i++)
            if (win->first_ch_[i] != _NO_CHANGE)
                return true;

    return false;
}

int Window::TouchWin()
{

    if (!lines_)
        return ERR;

    touchAll(this);

    return OK;
}

int Window::TouchLine(int start, int count)
{
    int i;


    if (!lines_ || start > max_y_ || start + count > max_y_)
        return ERR;

    for (i = start; i < start + count; i++)
    {
        first_ch_[i] = 0;
        last_ch_[i] = max_x_ - 1;
    }

    return OK;
}

int Window::UntouchWin()
{
    int i;


    if (!lines_)
        return ERR;

    for (i = 0; i < max_y_; i++)
    {
        first_ch_[i] = _NO_CHANGE;
        last_ch_[i] = _NO_CHANGE;
    }

    return OK;
}

int Window::TouchLn(int y, int n, int changed)
{
    int i;


    if (!lines_ || y > max_y_ || y + n > max_y_)
        return ERR;

    for (i = y; i < y + n; i++)
    {
        if (changed)
        {
            first_ch_[i] = 0;
            last_ch_[i] = max_x_ - 1;
        }
        else
        {
            first_ch_[i] = _NO_CHANGE;
            last_ch_[i] = _NO_CHANGE;
        }
    }

    return OK;
}

bool Window::IsLineTouched(int line) const
{

    if (!lines_ || line > max_y_ || line < 0)
        return false;

    return (first_ch_[line] != _NO_CHANGE) ? true : false;
}

bool Window::IsWinTouched() const
{

    return anyTouched(this);
}

int Window::TouchOverlap(const Window* w1, const Window* w2)
{
    int y, endy, endx, starty, startx, begy1, begx1, begy2, begx2;


    if (!w1 || !w2)
        return ERR;

    begy1 = w1->beg_y_;
    begx1 = w1->beg_x_;
    begy2 = w2->beg_y_;
    begx2 = w2->beg_y_;

    starty = QMax(begy1, begy2);
    startx = QMax(begx1, begx2);
    endy = QMin(w1->max_y_ + begy1, w2->max_y_ + begy2);
    endx = QMin(w1->max_x_ + begx1, w2->max_x_ + begx2);

    if (starty >= endy || startx >= endx)
        return OK;

    starty -= begy2;
    startx -= begx2;
    endy -= begy2;
    endx -= begx2;
    endx -= 1;

    for (y = starty; y < endy; y++)
    {
        int first = w2->first_ch_[y];

        if (first == _NO_CHANGE || w2->last_ch_[y] < endx)
            w2->last_ch_[y] = endx;
        if (first == _NO_CHANGE || first > startx)
            w2->first_ch_[y] = startx;
    }

    return OK;
}

}}}//qor::ui::qurses
