// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/pad.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2c): pdcurses/pad.c converted into the
 * C++ qor::ui::qurses::Window class.
 *
 * newpad/subpad are static factories; prefresh/pnoutrefresh/pechochar/
 *echo_wchar/is_pad are Window methods. The C API entry points were removed
 * in step 5; callers use the qor::ui::qurses::Window methods directly.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <string.h>

namespace qor { namespace ui { namespace qurses {

Window* Window::createPad(int nlines, int ncols)
{

    Window* w = makeNew(nlines, ncols, 0, 0);
    if (!w)
        return nullptr;

    if (!makeLines(w))
    {
        delete w;
        return nullptr;
    }

    w->window_id_ = Screen::Get().next_window_id_++;
    w->Erase();

    w->flags_ = _PAD;
    w->pad_.pad_y_ = 0;
    w->pad_.pad_x_ = 0;
    w->pad_.pad_top_ = 0;
    w->pad_.pad_left_ = 0;
    w->pad_.pad_bottom_ = QMin(Screen::Get().Lines(), nlines) - 1;
    w->pad_.pad_right_ = QMin(Screen::Get().Cols(), ncols) - 1;

    return w;
}

Window* Window::createSubPad(Window* orig, int nlines, int ncols,
                             int begy, int begx)
{
    Window* w;
    int i;


    if (!orig || !(orig->flags_ & _PAD))
        return nullptr;

    if (begy < 0 || begx < 0 ||
        (begy + nlines) > orig->max_y_ ||
        (begx + ncols) > orig->max_x_)
        return nullptr;

    if (!nlines)
        nlines = orig->max_y_ - begy;

    if (!ncols)
        ncols = orig->max_x_ - begx;

    w = makeNew(nlines, ncols, begy, begx);
    if (!w)
        return nullptr;

    w->attrs_ = orig->attrs_;
    w->leaveit_ = orig->leaveit_;
    w->scroll_ = orig->scroll_;
    w->nodelay_ = orig->nodelay_;
    w->use_keypad_ = orig->use_keypad_;
    w->parent_ = orig;

    for (i = 0; i < nlines; i++)
        w->lines_[i] = orig->lines_[begy + i] + begx;

    w->flags_ = _SUBPAD;
    w->pad_.pad_y_ = 0;
    w->pad_.pad_x_ = 0;
    w->pad_.pad_top_ = 0;
    w->pad_.pad_left_ = 0;
    w->pad_.pad_bottom_ = QMin(Screen::Get().Lines(), nlines) - 1;
    w->pad_.pad_right_ = QMin(Screen::Get().Cols(), ncols) - 1;

    w->window_id_ = Screen::Get().next_window_id_++;

    return w;
}

int Window::Prefresh(int py, int px, int sy1, int sx1, int sy2, int sx2)
{

    if (PnoutRefresh(py, px, sy1, sx1, sy2, sx2) == ERR)
        return ERR;

    Screen::Get().Doupdate();
    return OK;
}

int Window::PnoutRefresh(int py, int px, int sy1, int sx1, int sy2, int sx2)
{
    Window* curscrWin = Screen::Get().curscr_;
    int num_cols;
    int sline;
    int pline;


    if (py < 0)
        py = 0;
    if (px < 0)
        px = 0;
    if (sy1 < 0)
        sy1 = 0;
    if (sx1 < 0)
        sx1 = 0;

    if ((!lines_ || !(flags_ & (_PAD | _SUBPAD)) ||
         (sy2 >= Screen::Get().Lines()) || (sx2 >= Screen::Get().Cols())) ||
        (sy2 < sy1) || (sx2 < sx1))
        return ERR;

    sline = sy1;
    pline = py;

    num_cols = QMin((sx2 - sx1 + 1), (max_x_ - px));

    while (sline <= sy2)
    {
        if (pline < max_y_)
        {
            memcpy(curscrWin->lines_[sline] + sx1, lines_[pline] + px,
                   num_cols * sizeof(chtype));

            if ((curscrWin->first_ch_[sline] == _NO_CHANGE)
                || (curscrWin->first_ch_[sline] > sx1))
                curscrWin->first_ch_[sline] = sx1;

            if (sx2 > curscrWin->last_ch_[sline])
                curscrWin->last_ch_[sline] = sx2;

            first_ch_[pline] = _NO_CHANGE;
            last_ch_[pline] = _NO_CHANGE;
        }

        sline++;
        pline++;
    }

    if (clear_)
    {
        clear_ = false;
        curscrWin->clear_ = true;
    }

    if (!leaveit_ && cur_y_ >= py && cur_x_ >= px &&
        cur_y_ <= py + (sy2 - sy1) && cur_x_ <= px + (sx2 - sx1))
    {
        curscrWin->cur_y_ = (cur_y_ - py) + sy1;
        curscrWin->cur_x_ = (cur_x_ - px) + sx1;
    }

    pad_.pad_y_ = py;
    pad_.pad_x_ = px;
    pad_.pad_top_ = sy1;
    pad_.pad_left_ = sx1;
    pad_.pad_bottom_ = sy2;
    pad_.pad_right_ = sx2;

    return OK;
}

int Window::PechoChar(chtype ch)
{

    if (AddCh(ch) == ERR)
        return ERR;

    return Prefresh(pad_.pad_y_, pad_.pad_x_,
                    pad_.pad_top_, pad_.pad_left_,
                    pad_.pad_bottom_, pad_.pad_right_);
}

int Window::PechoWChar(const cchar_t *wch)
{

    if (!wch || (AddCh(*wch) == ERR))
        return ERR;

    return Prefresh(pad_.pad_y_, pad_.pad_x_,
                    pad_.pad_top_, pad_.pad_left_,
                    pad_.pad_bottom_, pad_.pad_right_);
}

bool Window::IsPad()
{

    return (flags_ & _PAD) ? true : false;
}

}}}//qor::ui::qurses
