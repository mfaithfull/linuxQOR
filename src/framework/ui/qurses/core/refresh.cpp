// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/refresh.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 5): pdcurses/refresh.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wrefresh/wnoutrefresh/wredrawln/redrawwin are Window methods; refresh and
 * doupdate operate at the screen level (stdscr / the virtual-vs-physical
 * comparison) and live on Screen. The C API entry points were removed in
 * step 5; callers use the qurses methods directly.
 *
 * The rendering heart (§4.5/§5.6): wnoutrefresh copies a window's touched
 * lines into curscr; doupdate compares curscr against lastscr cell by cell
 * and emits only the changed runs via PDC_transform_line. The comparison
 * path is translated faithfully so the output stays byte-identical to the
 * pre-conversion build. The screen state is direct Screen members (step 7c
 * field migration); curscr/lastscr are Window* members of Screen.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <string.h>

namespace qor { namespace ui { namespace qurses {

int Window::wnoutrefresh()
{
    int begy, begx;     /* window's place on screen   */
    int i, j;


    if (!lines_)
        return ERR;
    if (IsPad())
        return PnoutRefresh(pad_.pad_y_,
                            pad_.pad_x_,
                            pad_.pad_top_,
                            pad_.pad_left_,
                            pad_.pad_bottom_,
                            pad_.pad_right_);

    begy = beg_y_;
    begx = beg_x_;

    Window* screen = Screen::Get().curscr_;

    for (i = 0, j = begy; i < max_y_; i++, j++)
    {
        if (first_ch_[i] != _NO_CHANGE)
        {
            chtype *src = lines_[i];
            chtype *dest = screen->lines_[j] + begx;

            int first = first_ch_[i]; /* first changed */
            int last = last_ch_[i];   /* last changed */

            /* ignore areas on the outside that are marked as changed,
               but really aren't */

            while (first <= last && src[first] == dest[first])
                first++;

            while (last >= first && src[last] == dest[last])
                last--;

            /* if any have really changed... */

            if (first <= last)
            {
                memcpy(dest + first, src + first,
                       (last - first + 1) * sizeof(chtype));

                first += begx;
                last += begx;

                if (first < screen->first_ch_[j] ||
                    screen->first_ch_[j] == _NO_CHANGE)
                    screen->first_ch_[j] = first;

                if (last > screen->last_ch_[j])
                    screen->last_ch_[j] = last;
            }

            first_ch_[i] = _NO_CHANGE;  /* updated now */
        }

        last_ch_[i] = _NO_CHANGE;       /* updated now */
    }

    if (clear_)
        clear_ = false;

    if (!leaveit_)
    {
        screen->cur_y_ = cur_y_ + begy;
        screen->cur_x_ = cur_x_ + begx;
    }

    return OK;
}

int Screen::Doupdate()
{
    int y;
    bool clearall;


    if (!started_ || !curscr_)
        return ERR;

    if (IsEndWin())           /* coming back after endwin() called */
    {
        ResetProgMode();
        clearall = true;
        alive_ = true;   /* so IsEndWin() result is correct */
    }
    else
        clearall = curscr_->clear_;

    for (y = 0; y < lines_; y++)
    {

        if (clearall || curscr_->first_ch_[y] != _NO_CHANGE)
        {
            int first, last;

            chtype *src = curscr_->lines_[y];
            chtype *dest = last_scr_->lines_[y];

            if (clearall)
            {
                first = 0;
                last = cols_ - 1;
            }
            else
            {
                first = curscr_->first_ch_[y];
                last = curscr_->last_ch_[y];
            }

            while (first <= last)
            {
                int len = 0;

                /* build up a run of changed cells; if two runs are
                   separated by a single unchanged cell, ignore the
                   break */

                if (clearall)
                    len = last - first + 1;
                else
                    while (first + len <= last &&
                           (src[first + len] != dest[first + len] ||
                            (len && first + len < last &&
                             src[first + len + 1] != dest[first + len + 1])
                            )
                          )
                        len++;

                /* update the screen, and SP->lastscr */

                if (len)
                {
                    platform().transform_line(y, first, len, src + first);
                    memcpy(dest + first, src + first, len * sizeof(chtype));
                    first += len;
                }

                /* skip over runs of unchanged cells */

                while (first <= last && src[first] == dest[first])
                    first++;
            }

            curscr_->first_ch_[y] = _NO_CHANGE;
            curscr_->last_ch_[y] = _NO_CHANGE;
        }
    }

    curscr_->clear_ = false;

    if (visibility_)
        platform().gotoyx(curscr_->cur_y_, curscr_->cur_x_);

    curs_row_ = curscr_->cur_y_;
    curs_col_ = curscr_->cur_x_;

    platform().doupdate();

    return OK;
}

int Window::wrefresh()
{
    bool save_clear;


    if (!lines_ || (flags_ & (_PAD | _SUBPAD)))
        return ERR;

    save_clear = clear_;

    if (this == Screen::Get().curscr_)
        Screen::Get().curscr_->clear_ = true;
    else
        wnoutrefresh();

    if (save_clear && max_y_ == Screen::Get().Lines() &&
        max_x_ == Screen::Get().Cols())
        Screen::Get().curscr_->clear_ = true;

    return Screen::Get().Doupdate();
}

int Screen::Refresh()
{

    return StdScr().wrefresh();
}

int Window::wredrawln(int start, int num)
{
    int i;


    if (!lines_ || start > max_y_ || start + num > max_y_)
        return ERR;

    for (i = start; i < start + num; i++)
    {
        first_ch_[i] = 0;
        last_ch_[i] = max_x_ - 1;
    }

    return OK;
}

int Window::redrawwin()
{

    if (!lines_)
        return ERR;

    return wredrawln(0, max_y_);
}

}}}//qor::ui::qurses
