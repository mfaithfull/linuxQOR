// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/overlay.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2c): pdcurses/overlay.c converted into the
 * C++ qor::ui::qurses::Window class.
 *
 * overlay/overwrite/copywin are static methods (they operate between two
 * windows); _copy_overlap becomes a private method (leaky-global fix, §4.2).
 * The C API entry points are extern "C" trampolines (decisions 1 and 2).
 *
 * Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win handle is dissolved into the
 * Window members; copyWin is a private static member (not a file-static) so it
 * can reach the line/firstch/lastch arrays directly.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::copyWin(const Window* src_w, Window* dst_w, int src_tr,
                    int src_tc, int src_br, int src_bc, int dst_tr,
                    int dst_tc, bool overlay)
{
    int col, line, y1, fc, *minchng, *maxchng;
    chtype *w1ptr, *w2ptr;

    int lc = 0;
    int xdiff = src_bc - src_tc;
    int ydiff = src_br - src_tr;

    if (!src_w || !dst_w)
        return ERR;

    minchng = dst_w->first_ch_;
    maxchng = dst_w->last_ch_;

    for (y1 = 0; y1 < dst_tr; y1++)
    {
        minchng++;
        maxchng++;
    }

    for (line = 0; line < ydiff; line++)
    {
        w1ptr = src_w->lines_[line + src_tr] + src_tc;
        w2ptr = dst_w->lines_[line + dst_tr] + dst_tc;

        fc = _NO_CHANGE;

        for (col = 0; col < xdiff; col++)
        {
            if ((*w1ptr) != (*w2ptr) &&
                !((*w1ptr & A_CHARTEXT) == ' ' && overlay))
            {
                *w2ptr = *w1ptr;

                if (fc == _NO_CHANGE)
                    fc = col + dst_tc;

                lc = col + dst_tc;
            }

            w1ptr++;
            w2ptr++;
        }

        if (*minchng == _NO_CHANGE)
        {
            *minchng = fc;
            *maxchng = lc;
        }
        else if (fc != _NO_CHANGE)
        {
            if (fc < *minchng)
                *minchng = fc;
            if (lc > *maxchng)
                *maxchng = lc;
        }

        minchng++;
        maxchng++;
    }

    return OK;
}

int Window::copyOverlap(const Window* src_w, Window* dst_w, bool overlay)
{
    int first_line, first_col, last_line, last_col;
    int src_start_x, src_start_y, dst_start_x, dst_start_y;
    int xdiff, ydiff;

    if (!src_w || !dst_w)
        return ERR;

    first_col = QMax(dst_w->beg_x_, src_w->beg_x_);
    first_line = QMax(dst_w->beg_y_, src_w->beg_y_);

    last_col = QMin(src_w->beg_x_ + src_w->max_x_, dst_w->beg_x_ + dst_w->max_x_);
    last_line = QMin(src_w->beg_y_ + src_w->max_y_, dst_w->beg_y_ + dst_w->max_y_);

    if ((last_col < first_col) || (last_line < first_line))
        return OK;

    xdiff = last_col - first_col;
    ydiff = last_line - first_line;

    if (src_w->beg_x_ <= dst_w->beg_x_)
    {
        src_start_x = dst_w->beg_x_ - src_w->beg_x_;
        dst_start_x = 0;
    }
    else
    {
        dst_start_x = src_w->beg_x_ - dst_w->beg_x_;
        src_start_x = 0;
    }

    if (src_w->beg_y_ <= dst_w->beg_y_)
    {
        src_start_y = dst_w->beg_y_ - src_w->beg_y_;
        dst_start_y = 0;
    }
    else
    {
        dst_start_y = src_w->beg_y_ - dst_w->beg_y_;
        src_start_y = 0;
    }

    return copyWin(src_w, dst_w, src_start_y, src_start_x,
                   src_start_y + ydiff, src_start_x + xdiff,
                   dst_start_y, dst_start_x, overlay);
}

int Window::Overlay(const Window* src, Window* dst)
{

    return copyOverlap(src, dst, true);
}

int Window::Overwrite(const Window* src, Window* dst)
{

    return copyOverlap(src, dst, false);
}

int Window::CopyWin(const Window* src, Window* dst, int src_tr, int src_tc,
                    int dst_tr, int dst_tc, int dst_br, int dst_bc,
                    int overlay)
{
    int src_end_x, src_end_y;
    int src_rows, src_cols, dst_rows, dst_cols;
    int min_rows, min_cols;


    if (!src || !dst || dst == Screen::Get().curscr_ || dst_br >= dst->max_y_
        || dst_bc >= dst->max_x_ || dst_tr < 0 || dst_tc < 0)
        return ERR;

    src_rows = src->max_y_ - src_tr;
    src_cols = src->max_x_ - src_tc;
    dst_rows = dst_br - dst_tr + 1;
    dst_cols = dst_bc - dst_tc + 1;

    min_rows = QMin(src_rows, dst_rows);
    min_cols = QMin(src_cols, dst_cols);

    src_end_y = src_tr + min_rows;
    src_end_x = src_tc + min_cols;

    return copyWin(src, dst, src_tr, src_tc, src_end_y, src_end_x,
                   dst_tr, dst_tc, overlay);
}

}}}//qor::ui::qurses
