// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/window.md

#include "src/configuration/configuration.h"

/* Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win C struct is dissolved into
 * direct members of qor::ui::qurses::Window. There is no handle() bridge and no
 * WINDOW* -> Window* registry; the factories return Window* directly and the
 * method bodies read/write the members instead of win_->field.
 *
 * Line storage stays raw chtype** (docs/CPP_PLAN6.md §5.1 / §18.2): subwindows
 * alias the parent's row buffers, which std::vector cannot express.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <stdlib.h>

#undef getbegyx
#undef getmaxyx
#undef getparyx

static_assert(sizeof(qor::ui::qurses::chtype) == sizeof(::chtype),
    "chtype size mismatch: C and C++ layouts disagree");

namespace qor { namespace ui { namespace qurses {

Window::~Window()
{
    /* Free the heap line/firstch/lastch arrays. Subwindows alias the parent's
     * rows, so their row pointers are not freed (only the pointer array). */
    if (lines_ && !(flags_ & (_SUBWIN | _SUBPAD)))
        for (int i = 0; i < max_y_ && lines_[i]; i++)
            if (lines_[i])
                free(lines_[i]);

    free(first_ch_);
    free(last_ch_);
    free(lines_);
    lines_ = nullptr;
    first_ch_ = nullptr;
    last_ch_ = nullptr;
}

/* formerly PDC_makenew: allocate the window structure and metadata */

Window* Window::makeNew(int nlines, int ncols, int begy, int begx)
{

    Window* w = new Window();
    if (!w)
        return nullptr;

    w->lines_ = static_cast<chtype**>(calloc(nlines, sizeof(chtype*)));
    if (!w->lines_)
    {
        delete w;
        return nullptr;
    }

    w->first_ch_ = static_cast<int*>(calloc(nlines, sizeof(int)));
    if (!w->first_ch_)
    {
        free(w->lines_);
        w->lines_ = nullptr;
        delete w;
        return nullptr;
    }

    w->last_ch_ = static_cast<int*>(calloc(nlines, sizeof(int)));
    if (!w->last_ch_)
    {
        free(w->first_ch_);
        w->first_ch_ = nullptr;
        free(w->lines_);
        w->lines_ = nullptr;
        delete w;
        return nullptr;
    }

    w->max_y_ = nlines;
    w->max_x_ = ncols;
    w->beg_y_ = begy;
    w->beg_x_ = begx;
    w->bkgd_ = ' ';
    w->clear_ = static_cast<bool>((nlines == Screen::Get().Lines()) &&
                                  (ncols == Screen::Get().Cols()));
    w->bottom_marg_ = nlines - 1;
    w->par_x_ = w->par_y_ = -1;

    touchAll(w);

    return w;
}

/* formerly PDC_makelines: allocate the line pointer array contents */

Window* Window::makeLines(Window* w)
{

    if (!w)
        return nullptr;

    int nlines = w->max_y_;
    int ncols = w->max_x_;

    for (int i = 0; i < nlines; i++)
    {
        w->lines_[i] = static_cast<chtype*>(malloc(ncols * sizeof(chtype)));
        if (!w->lines_[i])
        {
            /* Undo the rows allocated so far; the caller deletes w (whose
             * destructor frees the remainder). lines_ was calloc'd, so the
             * untouched entries are already null. */
            for (int j = 0; j < i; j++)
            {
                free(w->lines_[j]);
                w->lines_[j] = nullptr;
            }
            return nullptr;
        }
    }

    return w;
}

/* formerly PDC_sync */

void Window::sync(Window* w)
{

    if (!w)
        return;

    if (w->immed_)
        w->wrefresh();
    if (w->sync_)
        w->SyncUp();
}

Window* Window::Create(int nlines, int ncols, int begy, int begx)
{

    if (!nlines)
        nlines = Screen::Get().Lines() - begy;
    if (!ncols)
        ncols = Screen::Get().Cols() - begx;

    if (!Screen::Get().started_ ||
        begy + nlines > Screen::Get().Lines() ||
        begx + ncols > Screen::Get().Cols())
        return nullptr;

    Window* w = makeNew(nlines, ncols, begy, begx);
    if (!w)
        return nullptr;

    if (!makeLines(w))
    {
        delete w;
        return nullptr;
    }

    w->window_id_ = Screen::Get().next_window_id_++;
    w->Erase();
    return w;
}

Window* Window::CreateSub(Window* parent, int nlines, int ncols,
                          int begy, int begx)
{

    if (!parent || (begy < parent->beg_y_) || (begx < parent->beg_x_) ||
        (begy + nlines) > (parent->beg_y_ + parent->max_y_) ||
        (begx + ncols) > (parent->beg_x_ + parent->max_x_))
        return nullptr;

    int j = begy - parent->beg_y_;
    int k = begx - parent->beg_x_;

    if (!nlines)
        nlines = parent->max_y_ - j;
    if (!ncols)
        ncols = parent->max_x_ - k;

    Window* w = makeNew(nlines, ncols, begy, begx);
    if (!w)
        return nullptr;

    w->attrs_ = parent->attrs_;
    w->bkgd_ = parent->bkgd_;
    w->leaveit_ = parent->leaveit_;
    w->scroll_ = parent->scroll_;
    w->nodelay_ = parent->nodelay_;
    w->delay_ms_ = parent->delay_ms_;
    w->use_keypad_ = parent->use_keypad_;
    w->immed_ = parent->immed_;
    w->sync_ = parent->sync_;
    w->par_y_ = j;
    w->par_x_ = k;
    w->parent_ = parent;

    for (int i = 0; i < nlines; i++, j++)
        w->lines_[i] = parent->lines_[j] + k;

    w->flags_ |= _SUBWIN;
    w->window_id_ = Screen::Get().next_window_id_++;
    return w;
}

Window* Window::CreateDer(Window* parent, int nlines, int ncols,
                          int begy, int begx)
{
    if (!parent)
        return nullptr;

    return CreateSub(parent, nlines, ncols,
                     begy + parent->beg_y_, begx + parent->beg_x_);
}

Window* Window::CreateDup(Window* other)
{

    if (!other)
        return nullptr;

    int nlines = other->max_y_;
    int ncols = other->max_x_;
    int begy = other->beg_y_;
    int begx = other->beg_x_;

    Window* nw = makeNew(nlines, ncols, begy, begx);
    if (!nw)
        return nullptr;

    if (!makeLines(nw))
    {
        delete nw;
        return nullptr;
    }

    for (int i = 0; i < nlines; i++)
    {
        for (chtype *ptr = nw->lines_[i], *ptr1 = other->lines_[i];
             ptr < nw->lines_[i] + ncols; ptr++, ptr1++)
            *ptr = *ptr1;

        nw->first_ch_[i] = 0;
        nw->last_ch_[i] = ncols - 1;
    }

    nw->cur_x_ = other->cur_x_;
    nw->cur_y_ = other->cur_y_;
    nw->max_y_ = other->max_y_;
    nw->max_x_ = other->max_x_;
    nw->beg_y_ = other->beg_y_;
    nw->beg_x_ = other->beg_x_;
    nw->flags_ = other->flags_;
    nw->attrs_ = other->attrs_;
    nw->clear_ = other->clear_;
    nw->leaveit_ = other->leaveit_;
    nw->scroll_ = other->scroll_;
    nw->nodelay_ = other->nodelay_;
    nw->delay_ms_ = other->delay_ms_;
    nw->use_keypad_ = other->use_keypad_;
    nw->top_marg_ = other->top_marg_;
    nw->bottom_marg_ = other->bottom_marg_;
    nw->par_x_ = other->par_x_;
    nw->par_y_ = other->par_y_;
    nw->parent_ = other->parent_;
    nw->bkgd_ = other->bkgd_;

    nw->window_id_ = Screen::Get().next_window_id_++;
    return nw;
}

Window* Window::CreateDetached(int rows, int cols)
{
    Window* w = makeNew(rows, cols, 0, 0);
    if (!w)
        return nullptr;

    if (!makeLines(w))
    {
        delete w;
        return nullptr;
    }

    w->window_id_ = Screen::Get().next_window_id_++;
    return w;
}

int Window::DelWin()
{

    if (!lines_)
        return ERR;

    /* Free the heap arrays but keep the Window object; callers null their
     * pointers afterwards (matches the C delwin semantics). */
    if (!(flags_ & (_SUBWIN | _SUBPAD)))
        for (int i = 0; i < max_y_ && lines_[i]; i++)
            if (lines_[i])
                free(lines_[i]);

    free(first_ch_);
    free(last_ch_);
    free(lines_);
    lines_ = nullptr;
    first_ch_ = nullptr;
    last_ch_ = nullptr;

    return OK;
}

int Window::MvWin(int y, int x)
{

    if (!lines_ || (y + max_y_ > Screen::Get().Lines() || y < 0)
             || (x + max_x_ > Screen::Get().Cols() || x < 0))
        return ERR;

    beg_y_ = y;
    beg_x_ = x;
    touchAll(this);

    return OK;
}

int Window::MvDerWin(int pary, int parx)
{

    if (!lines_ || !parent_)
        return ERR;

    Window* mypar = parent_;

    if (pary < 0 || parx < 0 || (pary + max_y_) > mypar->max_y_ ||
                                (parx + max_x_) > mypar->max_x_)
        return ERR;

    int j = pary;

    for (int i = 0; i < max_y_; i++)
        lines_[i] = (mypar->lines_[j++]) + parx;

    par_y_ = pary;
    par_x_ = parx;

    return OK;
}

Window* Window::resize(int nlines, int ncols)
{

    if (!lines_ || !Screen::Get().alive())
        return nullptr;

    Window* nw = nullptr;

    if (flags_ & _SUBPAD)
    {
        nw = parent_
            ? parent_->createSubPad(parent_, nlines, ncols, beg_y_, beg_x_)
            : nullptr;
        if (!nw)
            return nullptr;
    }
    else if (flags_ & _SUBWIN)
    {
        nw = parent_
            ? parent_->CreateSub(parent_, nlines, ncols, beg_y_, beg_x_)
            : nullptr;
        if (!nw)
            return nullptr;
    }
    else
    {
        int new_begy = beg_y_;
        int new_begx = beg_x_;

        if (this == Screen::Get().slk_win_)
        {
            new_begy = Screen::Get().lines_ - Screen::Get().slk_lines_;
            new_begx = 0;
        }

        nw = makeNew(nlines, ncols, new_begy, new_begx);
        if (!nw)
            return nullptr;
    }

    int save_curx = QMin(cur_x_, (nw->max_x_ - 1));
    int save_cury = QMin(cur_y_, (nw->max_y_ - 1));

    if (!(flags_ & (_SUBPAD | _SUBWIN)))
    {
        if (!makeLines(nw))
        {
            delete nw;
            return nullptr;
        }

        nw->bkgd_ = bkgd_;
        nw->Erase();

        Window::CopyWin(this, nw, 0, 0, 0, 0,
                        QMin(max_y_, nw->max_y_) - 1,
                        QMin(max_x_, nw->max_x_) - 1, FALSE);

        /* Free the old rows (non-subwindow only; subwindows alias the parent). */
        for (int i = 0; i < max_y_ && lines_[i]; i++)
            if (lines_[i])
                free(lines_[i]);
    }

    int new_tmarg = (top_marg_ > nw->max_y_ - 1) ? 0 : top_marg_;
    int new_bmarg = (bottom_marg_ == max_y_ - 1)
                    ? nw->max_y_ - 1 : QMin(bottom_marg_, (nw->max_y_ - 1));

    /* Release this window's old touch/line arrays before adopting nw's. */
    free(first_ch_);
    free(last_ch_);
    free(lines_);
    first_ch_ = nullptr;
    last_ch_ = nullptr;
    lines_ = nullptr;

    /* Adopt the temporary window's geometry and row arrays. The state fields
     * (flags/attrs/clear/...) stay this window's; only geometry, rows, and the
     * scrolling margins come from nw. */
    max_y_ = nw->max_y_;
    max_x_ = nw->max_x_;
    beg_y_ = nw->beg_y_;
    beg_x_ = nw->beg_x_;
    lines_ = nw->lines_;
    first_ch_ = nw->first_ch_;
    last_ch_ = nw->last_ch_;
    top_marg_ = new_tmarg;
    bottom_marg_ = new_bmarg;
    cur_x_ = save_curx;
    cur_y_ = save_cury;

    /* Detach the temporary's heap arrays so its destructor does not free them. */
    nw->lines_ = nullptr;
    nw->first_ch_ = nullptr;
    nw->last_ch_ = nullptr;
    delete nw;

    return this;
}

int Window::Resize(int nlines, int ncols)
{
    return (resize(nlines, ncols) ? OK : ERR);
}

void Window::SyncUp()
{

    if (!lines_)
        return;

    for (Window* tmp = this; tmp; tmp = tmp->parent_)
        touchAll(tmp);
}

int Window::SyncOk(bool bf)
{

    if (!lines_)
        return ERR;

    sync_ = bf;

    return OK;
}

bool Window::IsSubWin() const
{

    if (!lines_)
        return false;

    return ((flags_ & _SUBWIN) ? true : false);
}

bool Window::IsSyncOk() const
{

    if (!lines_)
        return false;

    return sync_;
}

void Window::CursSyncUp()
{

    if (!lines_)
        return;

    for (Window* tmp = this; tmp && tmp->parent_; tmp = tmp->parent_)
        tmp->parent_->Move(tmp->par_y_ + tmp->cur_y_,
                           tmp->par_x_ + tmp->cur_x_);
}

void Window::SyncDown()
{

    if (!lines_)
        return;

    for (Window* tmp = this; tmp; tmp = tmp->parent_)
    {
        if (anyTouched(tmp))
        {
            touchAll(this);
            break;
        }
    }
}

Window* Window::Parent()
{

    if (!lines_)
        return nullptr;

    return parent_;
}

chtype* Window::Line(int i) const
{
    if (!lines_ || i < 0 || i >= max_y_)
        return nullptr;

    return lines_[i];
}

void Window::GetBegYx(int& y, int& x) const
{
    y = beg_y_;
    x = beg_x_;
}

void Window::GetMaxY(int& y, int& x) const
{
    y = max_y_;
    x = max_x_;
}

void Window::GetParYx(int& y, int& x) const
{
    y = par_y_;
    x = par_x_;
}

void Window::GetYx(int& y, int& x) const
{
    y = cur_y_;
    x = cur_x_;
}

chtype Window::Attr() const
{
    return static_cast<chtype>(attrs_);
}

int Window::refresh()
{
    /* Convenience wrapper; the real implementation is Window::wrefresh
     * (docs/CPP_PLAN4.md step 5, qurses/core/refresh.cpp). */
    return wrefresh();
}

}}}//qor::ui::qurses

/* Phase 6 step 7: Window::handle()/release()/owns() and the ::_win*-typed
 * constructor are removed; the _win struct is dissolved into direct members
 * (docs/CPP_PLAN6.md §5). */
