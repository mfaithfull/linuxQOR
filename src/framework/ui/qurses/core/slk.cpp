// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/slk.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/slk.c converted into the
 * C++ qor::ui::qurses::Screen class.
 *
 * The slk statics (label_length/labels/label_fmt/label_line/hidden and the
 * SLK table) stay file-local here — a documented deviation: they are only
 * reachable through the Screen methods below, and the SLK window itself is
 * created/destroyed here (Window::Create / delete in slk_free).
 * PDC_slk_initialize/PDC_slk_free/PDC_mouse_in_slk become
 * slk_initialize/slk_free/mouse_in_slk and keep extern "C" trampolines:
 * getch.cpp calls ::PDC_mouse_in_slk, initscr.cpp calls the Screen
 * methods directly.
 *
 * Deviation: draw_one/slk_free/mouse_in_slk guard against an uninitialized
 * screen. The C code dereferences SP unconditionally on those paths (a
 * slk_set before initscr would crash); the guard turns those into silent
 * no-ops instead.
 */

#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"

#include <stdlib.h>

namespace qor { namespace ui { namespace qurses {

enum { LABEL_NORMAL = 8, LABEL_EXTENDED = 10, LABEL_NCURSES_EXTENDED = 12 };

static int label_length = 0;
static int labels = 0;
static int label_fmt = 0;
static int label_line = 0;
static bool hidden = false;

struct SLK {
    chtype label[32];
    int len;
    int format;
    int start_col;
};

static SLK* slk = nullptr;

/* draw a single button */

void Screen::draw_one(int num)
{
    int i, col, slen;

    if (hidden || !started_ || !slk_win_)
        return;

    slen = slk[num].len;

    switch (slk[num].format)
    {
    case 0:  /* LEFT */
        col = 0;
        break;

    case 1:  /* CENTER */
        col = (label_length - slen) / 2;

        if (col + slen > label_length)
            --col;
        break;

    default:  /* RIGHT */
        col = label_length - slen;
    }

    Window* w = slk_win_;

    w->Move(label_line, slk[num].start_col);

    for (i = 0; i < label_length; ++i)
        w->AddCh((i >= col && i < (col + slen)) ?
                 slk[num].label[i - col] : ' ');
}

/* redraw each button */

void Screen::redraw()
{
    int i;

    for (i = 0; i < labels; ++i)
        draw_one(i);
}

/* compute the label layout from the current screen geometry */

void Screen::slk_calc()
{
    int i, center, col = 0;
    label_length = cols_ / labels;

    if (label_length > 31)
        label_length = 31;

    switch (label_fmt)
    {
    case 0:     /* 3 - 2 - 3 F-Key layout */

        --label_length;

        slk[0].start_col = col;
        slk[1].start_col = (col += label_length);
        slk[2].start_col = (col += label_length);

        center = cols_ / 2;

        slk[3].start_col = center - label_length + 1;
        slk[4].start_col = center + 1;

        col = cols_ - (label_length * 3) + 1;

        slk[5].start_col = col;
        slk[6].start_col = (col += label_length);
        slk[7].start_col = (col += label_length);
        break;

    case 1:     /* 4 - 4 F-Key layout */

        for (i = 0; i < 8; i++)
        {
            slk[i].start_col = col;
            col += label_length;

            if (i == 3)
                col = cols_ - (label_length * 4) + 1;
        }

        break;

    case 2:     /* 4 4 4 F-Key layout */
    case 3:     /* 4 4 4 F-Key layout with index */

        for (i = 0; i < 4; i++)
        {
            slk[i].start_col = col;
            col += label_length;
        }

        center = cols_ / 2;

        slk[4].start_col = center - (label_length * 2) + 1;
        slk[5].start_col = center - label_length + 1;
        slk[6].start_col = center + 1;
        slk[7].start_col = center + label_length + 1;

        col = cols_ - (label_length * 4) + 1;

        for (i = 8; i < 12; i++)
        {
            slk[i].start_col = col;
            col += label_length;
        }

        break;

    default:    /* 5 - 5 F-Key layout */

        for (i = 0; i < 10; i++)
        {
            slk[i].start_col = col;
            col += label_length;

            if (i == 4)
                col = cols_ - (label_length * 5) + 1;
        }
    }

    --label_length;

    /* make sure labels are all in window */

    redraw();
}

/*----------------------------------------------------------------------
 * Screen methods
 *----------------------------------------------------------------------*/

/* SlkInit() is the slk initialization routine. This must be called
 * before initscr(). label_fmt = 0, 1, 2, 3 or 55. */

int Screen::SlkInit(int fmt)
{

    if (started_)
        return ERR;

    switch (fmt)
    {
    case 0:  /* 3 - 2 - 3 */
        labels = LABEL_NORMAL;
        break;

    case 1:  /* 4 - 4 */
        labels = LABEL_NORMAL;
        break;

    case 2:  /* 4 4 4 */
        labels = LABEL_NCURSES_EXTENDED;
        break;

    case 3:  /* 4 4 4 with index */
        labels = LABEL_NCURSES_EXTENDED;
        break;

    case 55:  /* 5 - 5 */
        labels = LABEL_EXTENDED;
        break;

    default:
        return ERR;
    }

    label_fmt = fmt;

    slk = static_cast<SLK*>(calloc(labels, sizeof(struct SLK)));

    if (!slk)
        labels = 0;

    return slk ? OK : ERR;
}

/* SlkSet() sets a slk label to a string.
 *
 * labnum  = 1 - 8 (or 10) (number of the label)
 * label   = string (8 or 7 bytes total), or NULL
 * justify = 0 : left, 1 : center, 2 : right  */

int Screen::SlkSet(int labnum, const char* label, int justify)
{
    wchar_t wlabel[32];

    PDC_mbstowcs(wlabel, label, 31);
    return SlkWSet(labnum, wlabel, justify);
}

int Screen::SlkWSet(int labnum, const wchar_t* label, int justify)
{

    if (labnum < 1 || labnum > labels || justify < 0 || justify > 2)
        return ERR;

    labnum--;

    if (!label || !(*label))
    {
        /* Clear the label */

        *slk[labnum].label = 0;
        slk[labnum].format = 0;
        slk[labnum].len = 0;
    }
    else
    {
        int i, j = 0;

        /* Skip leading spaces */

        while (label[j] == L' ')
            j++;

        /* Copy it */

        for (i = 0; i < label_length; i++)
        {
            chtype ch = label[i + j];

            slk[labnum].label[i] = ch;

            if (!ch)
                break;
        }

        /* Drop trailing spaces */

        while ((i + j) && (label[i + j - 1] == L' '))
            i--;

        slk[labnum].label[i] = 0;
        slk[labnum].format = justify;
        slk[labnum].len = i;
    }

    draw_one(labnum);

    return OK;
}

int Screen::SlkRefresh()
{

    return (SlkNoutRefresh() == ERR) ? ERR : Doupdate();
}

int Screen::SlkNoutRefresh()
{

    if (!started_)
        return ERR;

    return slk_win_ ? slk_win_->wnoutrefresh() : ERR;
}

char* Screen::SlkLabel(int labnum)
{
    static char temp[33];
    wchar_t* wtemp = SlkWLabel(labnum);

    PDC_wcstombs(temp, wtemp, 32);
    return temp;
}

wchar_t* Screen::SlkWLabel(int labnum)
{
    static wchar_t temp[33];
    chtype* p;
    int i;


    if (labnum < 1 || labnum > labels)
        return nullptr;

    for (i = 0, p = slk[labnum - 1].label; *p; i++)
        temp[i] = static_cast<wchar_t>(*p++);

    temp[i] = L'\0';

    return temp;
}

int Screen::SlkClear()
{

    if (!started_)
        return ERR;

    hidden = true;

    if (!slk_win_)
        return ERR;

    slk_win_->Erase();
    return slk_win_->wrefresh();
}

int Screen::SlkRestore()
{

    if (!started_)
        return ERR;

    hidden = false;
    redraw();

    return slk_win_ ? slk_win_->wrefresh() : ERR;
}

int Screen::SlkTouch()
{

    if (!started_)
        return ERR;

    return slk_win_ ? slk_win_->TouchWin() : ERR;
}

int Screen::SlkAttrOn(chtype attrs)
{
    int rc;


    if (!started_)
        return ERR;

    if (!slk_win_)
        return ERR;

    rc = slk_win_->AttrOn(attrs);
    redraw();

    return rc;
}

int Screen::SlkAttrOn(attr_t attrs, void* opts)
{

    (void) opts;

    return SlkAttrOn(attrs);
}

int Screen::SlkAttrOff(chtype attrs)
{
    int rc;


    if (!started_)
        return ERR;

    if (!slk_win_)
        return ERR;

    rc = slk_win_->AttrOff(attrs);
    redraw();

    return rc;
}

int Screen::SlkAttrOff(attr_t attrs, void* opts)
{

    (void) opts;

    return SlkAttrOff(attrs);
}

int Screen::SlkAttrSet(chtype attrs)
{
    int rc;


    if (!started_)
        return ERR;

    if (!slk_win_)
        return ERR;

    rc = slk_win_->AttrSet(attrs);
    redraw();

    return rc;
}

int Screen::SlkColor(short color_pair)
{
    int rc;


    if (!started_)
        return ERR;

    if (!slk_win_)
        return ERR;

    rc = slk_win_->ColorSet(color_pair, nullptr);
    redraw();

    return rc;
}

int Screen::SlkAttrSet(attr_t attrs, short color_pair, void* opts)
{

    (void) opts;

    return SlkAttrSet(attrs | COLOR_PAIR(color_pair));
}

void Screen::slk_initialize()
{
    if (slk)
    {
        if (label_fmt == 3)
        {
            slk_lines_ = 2;
            label_line = 1;
        }
        else
            slk_lines_ = 1;

        if (!slk_win_)
        {
            Window* w = Window::Create(slk_lines_, cols_,
                                       lines_ - slk_lines_, 0);
            if (!w)
                return;

            slk_win_ = w;
            w->AttrSet(A_REVERSE);
        }

        slk_calc();

        /* if we have an index line, display it now */

        if (label_fmt == 3)
        {
            Window* w = slk_win_;
            chtype save_attr;
            int i;

            if (!w)
                return;

            save_attr = w->attrs_;
            w->AttrSet(A_NORMAL);
            w->Move(0, 0);
            w->HLine(0, cols_);

            for (i = 0; i < labels; i++)
                w->MvPrintW(0, slk[i].start_col, "F%d", i + 1);

            w->attrs_ = save_attr;
        }

        {
            Window* w = slk_win_;
            if (w)
                w->TouchWin();
        }
    }
}

void Screen::slk_free()
{
    if (slk)
    {
        if (started_ && slk_win_)
        {
            /* C delwin frees the WINDOW struct itself; the Window destructor
             * frees the line/metadata arrays, so delete is the equivalent. */
            delete slk_win_;
            slk_win_ = nullptr;
        }

        free(slk);
        slk = nullptr;

        label_length = 0;
        labels = 0;
        label_fmt = 0;
        label_line = 0;
        hidden = false;
    }
}

int Screen::MouseInSlk(int y, int x)
{
    int i;


    /* If the line on which the mouse was clicked is NOT the last line
       of the screen, we are not interested in it. */

    if (!slk || !started_ || !slk_win_ ||
        (y != slk_win_->beg_y_ + label_line))
        return 0;

    for (i = 0; i < labels; i++)
        if (x >= slk[i].start_col && x < (slk[i].start_col + label_length))
            return i + 1;

    return 0;
}

}}}//qor::ui::qurses


