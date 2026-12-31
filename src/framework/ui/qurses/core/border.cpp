// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/border.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2c): pdcurses/border.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wborder/box/whline/wvline/mvwhline/mvwvline and the *_set variants are
 * Window methods; border/hline/vline/mvhline/mvvline and the *_set variants
 * operate on stdscr and live on Screen. The C API entry points are extern "C"
 * trampolines (decisions 1 and 2).
 *
 * Phase 6 step 7 (docs/CPP_PLAN6.md §5): the _win struct is dissolved into
 * direct Window members; attrPassthru now takes the window's attrs/bkgd
 * values instead of a ::_win* handle.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

static chtype attrPassthru(chtype ch, chtype win_attrs, chtype win_bkgd)
{
    chtype attr;

    attr = ch & A_ATTRIBUTES;
    if (!(attr & A_COLOR))
        attr |= win_attrs;

    if (!(attr & A_COLOR))
        attr |= win_bkgd & A_ATTRIBUTES;
    else
        attr |= win_bkgd & (A_ATTRIBUTES ^ A_COLOR);

    ch = (ch & A_CHARTEXT) | attr;

    return ch;
}

int Window::Border(chtype ls, chtype rs, chtype ts, chtype bs,
                   chtype tl, chtype tr, chtype bl, chtype br)
{
    int i, ymax, xmax;


    if (!lines_)
        return ERR;

    ymax = max_y_ - 1;
    xmax = max_x_ - 1;

    ls = attrPassthru(ls ? ls : ACS_VLINE, attrs_, bkgd_);
    rs = attrPassthru(rs ? rs : ACS_VLINE, attrs_, bkgd_);
    ts = attrPassthru(ts ? ts : ACS_HLINE, attrs_, bkgd_);
    bs = attrPassthru(bs ? bs : ACS_HLINE, attrs_, bkgd_);
    tl = attrPassthru(tl ? tl : ACS_ULCORNER, attrs_, bkgd_);
    tr = attrPassthru(tr ? tr : ACS_URCORNER, attrs_, bkgd_);
    bl = attrPassthru(bl ? bl : ACS_LLCORNER, attrs_, bkgd_);
    br = attrPassthru(br ? br : ACS_LRCORNER, attrs_, bkgd_);

    for (i = 1; i < xmax; i++)
    {
        lines_[0][i] = ts;
        lines_[ymax][i] = bs;
    }

    for (i = 1; i < ymax; i++)
    {
        lines_[i][0] = ls;
        lines_[i][xmax] = rs;
    }

    lines_[0][0] = tl;
    lines_[0][xmax] = tr;
    lines_[ymax][0] = bl;
    lines_[ymax][xmax] = br;

    for (i = 0; i <= ymax; i++)
    {
        first_ch_[i] = 0;
        last_ch_[i] = xmax;
    }

    sync(this);

    return OK;
}

int Window::Box(chtype verch, chtype horch)
{

    return Border(verch, verch, horch, horch, 0, 0, 0, 0);
}

int Window::HLine(chtype ch, int n)
{
    chtype *dest;
    int startpos, endpos;


    if (!lines_ || n < 1)
        return ERR;

    startpos = cur_x_;
    endpos = QMin(startpos + n, max_x_) - 1;
    dest = lines_[cur_y_];
    ch = attrPassthru(ch ? ch : ACS_HLINE, attrs_, bkgd_);

    for (n = startpos; n <= endpos; n++)
        dest[n] = ch;

    n = cur_y_;

    if (startpos < first_ch_[n] || first_ch_[n] == _NO_CHANGE)
        first_ch_[n] = startpos;

    if (endpos > last_ch_[n])
        last_ch_[n] = endpos;

    sync(this);

    return OK;
}

int Window::VLine(chtype ch, int n)
{
    int endpos, x;


    if (!lines_ || n < 1)
        return ERR;

    endpos = QMin(cur_y_ + n, max_y_);
    x = cur_x_;

    ch = attrPassthru(ch ? ch : ACS_VLINE, attrs_, bkgd_);

    for (n = cur_y_; n < endpos; n++)
    {
        lines_[n][x] = ch;

        if (x < first_ch_[n] || first_ch_[n] == _NO_CHANGE)
            first_ch_[n] = x;

        if (x > last_ch_[n])
            last_ch_[n] = x;
    }

    sync(this);

    return OK;
}
int Window::MvHLine(int y, int x, chtype ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return HLine(ch, n);
}

int Window::MvVLine(int y, int x, chtype ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return VLine(ch, n);
}

int Window::BorderSet(const cchar_t *ls, const cchar_t *rs,
                      const cchar_t *ts,
                      const cchar_t *bs,
                      const cchar_t *tl, const cchar_t *tr,
                      const cchar_t *bl, const cchar_t *br)
{

    return Border(ls ? *ls : 0, rs ? *rs : 0, ts ? *ts : 0,
                  bs ? *bs : 0, tl ? *tl : 0, tr ? *tr : 0,
                  bl ? *bl : 0, br ? *br : 0);
}

int Window::BoxSet(const cchar_t *verch, const cchar_t *horch)
{

    return BorderSet(verch, verch, horch, horch,
                     static_cast<const cchar_t*>(nullptr),
                     static_cast<const cchar_t*>(nullptr),
                     static_cast<const cchar_t*>(nullptr),
                     static_cast<const cchar_t*>(nullptr));
}

int Window::HLineSet(const cchar_t *wch, int n)
{

    return wch ? HLine(*wch, n) : ERR;
}

int Window::VLineSet(const cchar_t *wch, int n)
{

    return wch ? VLine(*wch, n) : ERR;
}

int Window::MvHLineSet(int y, int x, const cchar_t *wch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return HLineSet(wch, n);
}

int Window::MvVLineSet(int y, int x, const cchar_t *wch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return VLineSet(wch, n);
}
int Screen::Border(chtype ls, chtype rs, chtype ts, chtype bs,
                   chtype tl, chtype tr, chtype bl, chtype br)
{

    return StdScr().Border(ls, rs, ts, bs, tl, tr, bl, br);
}

int Screen::HLine(chtype ch, int n)
{

    return StdScr().HLine(ch, n);
}

int Screen::VLine(chtype ch, int n)
{

    return StdScr().VLine(ch, n);
}

int Screen::MvHLine(int y, int x, chtype ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().HLine(ch, n);
}

int Screen::MvVLine(int y, int x, chtype ch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().VLine(ch, n);
}

int Screen::BorderSet(const cchar_t *ls, const cchar_t *rs,
                       const cchar_t *ts,
                       const cchar_t *bs,
                       const cchar_t *tl, const cchar_t *tr,
                       const cchar_t *bl, const cchar_t *br)
{

    return StdScr().BorderSet(ls, rs, ts, bs, tl, tr, bl, br);
}

int Screen::HLineSet(const cchar_t *wch, int n)
{

    return StdScr().HLineSet(wch, n);
}

int Screen::VLineSet(const cchar_t *wch, int n)
{

    return StdScr().VLineSet(wch, n);
}

int Screen::MvHLineSet(int y, int x, const cchar_t *wch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().HLineSet(wch, n);
}

int Screen::MvVLineSet(int y, int x, const cchar_t *wch, int n)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().VLineSet(wch, n);
}

}}}//qor::ui::qurses
