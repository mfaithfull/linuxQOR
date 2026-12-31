// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/pdcdisp.md

#include "src/configuration/configuration.h"

/* PDCurses */

#include "pdcx11.h"

/* Step 9 (docs/CPP_PLAN6.md §9): the acs_map global is gone; common/acsuni.h
   is deleted. Alt-charset translation reads Screen::AcsMap() instead. */

#include "x11_platform.h"

#include <string.h>

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

bool pdc_blinked_off;
bool pdc_visible_cursor = FALSE;
bool pdc_vertical_cursor = FALSE;

/* Convert character positions x and y to pixel positions, stored in
   xpos and ypos */

static void _make_xy(int x, int y, int *xpos, int *ypos)
{
    *xpos = x * pdc_fwidth;
    *ypos = pdc_app_data.normalFont->ascent + (y * pdc_fheight);
}

static void _set_cursor_color(::chtype *ch, short *fore, short *back)
{
    int attr;
    short f, b;

    attr = PAIR_NUMBER(*ch);

    if (attr)
    {
        qor::ui::qurses::Screen::Get().PairContent(attr, &f, &b);
        *fore = 7 - (f % 8);
        *back = 7 - (b % 8);
    }
    else
    {
        if (*ch & A_REVERSE)
        {
            *back = COLOR_BLACK;
            *fore = COLOR_WHITE;
        }
        else
        {
            *back = COLOR_WHITE;
            *fore = COLOR_BLACK;
        }
    }
}

static void _display_cursor(qor::ui::qurses::Screen& screen, int old_row, int old_x,
                            int new_row, int new_x)
{
    int xpos, ypos, i;
    ::chtype *ch;
    short fore = 0, back = 0;


    /* if the cursor position is outside the boundary of the screen,
       ignore the request */

    if (old_row >= screen.screen_lines() || old_x >= screen.screen_cols() ||
        new_row >= screen.screen_lines() || new_x >= screen.screen_cols())
        return;

    /* display the character at the current cursor position */


    screen.platform().transform_line(old_row, old_x, 1,
                                     screen.CursCr().Line(old_row) + old_x);

    /* display the cursor at the new cursor position */

    if (!screen.cursor_visibility())
        return;     /* cursor not displayed, no more to do */

    _make_xy(new_x, new_row, &xpos, &ypos);

    ch = screen.CursCr().Line(new_row) + new_x;
    _set_cursor_color(ch, &fore, &back);

    if (pdc_vertical_cursor)
    {
        XSetForeground(XCURSESDISPLAY, pdc_cursor_gc, pdc_color[back]);

        for (i = 1; i <= screen.cursor_visibility(); i++)
            XDrawLine(XCURSESDISPLAY, XCURSESWIN, pdc_cursor_gc,
                      xpos + i, ypos - pdc_app_data.normalFont->ascent,
                      xpos + i, ypos - pdc_app_data.normalFont->ascent +
                      pdc_fheight - 1);
    }
    else
    {
        /* For block cursors, paint the block with invert. */

        int yp, yh;

        if (screen.cursor_visibility() == 2)
        {
            yp = ypos - pdc_fheight + pdc_fdescent;
            yh = pdc_fheight;
        }
        else
        {
            yp = ypos - pdc_fheight / 4 + pdc_fdescent;
            yh = pdc_fheight / 4;
        }

        XSetFunction(XCURSESDISPLAY, pdc_cursor_gc, GXinvert);
        XFillRectangle(XCURSESDISPLAY, XCURSESWIN, pdc_cursor_gc,
            xpos, yp, pdc_fwidth, yh);
    }

}

void PDC_redraw_cursor(void)
{
    qor::ui::qurses::Screen& screen = qor::ui::qurses::Screen::Get();

    _display_cursor(screen, screen.cursor_row(), screen.cursor_col(),
                    screen.cursor_row(), screen.cursor_col());
}

void PDC_blink_text(XtPointer, XtIntervalId *)
{
    qor::ui::qurses::Screen& screen = qor::ui::qurses::Screen::Get();
    int row;
    int j, k;
    ::chtype *ch;


    pdc_blinked_off = !pdc_blinked_off;

    /* Redraw changed lines on the screen to match the blink state */

    for (row = 0; row < screen.screen_lines(); row++)
    {
        ch = screen.CursCr().Line(row);

        for (j = 0; j < screen.screen_cols(); j++)
            if (ch[j] & A_BLINK)
            {
                k = j;
                while (ch[k] & A_BLINK && k < screen.screen_cols())
                    k++;

                screen.platform().transform_line(row, j, k - j, ch + j);

                j = k;
            }
    }

    PDC_redraw_cursor();

    if ((screen.screen_attrs() & A_BLINK) || !pdc_blinked_off)
        XtAppAddTimeOut(pdc_app_context, pdc_app_data.textBlinkRate,
                        PDC_blink_text, NULL);
}

static void _toggle_cursor(qor::ui::qurses::Screen& screen)
{

    /* If the window is not active, ignore this command. The
       cursor will stay solid. */

    if (pdc_window_entered)
    {
        if (pdc_visible_cursor)
        {
            /* Cursor currently ON, turn it off */

            int save_visibility = screen.cursor_visibility();
            screen.set_cursor_visibility(0);
            PDC_redraw_cursor();
            screen.set_cursor_visibility(save_visibility);
            pdc_visible_cursor = FALSE;
        }
        else
        {
            /* Cursor currently OFF, turn it on */

            PDC_redraw_cursor();
            pdc_visible_cursor = TRUE;
        }
    }
}

int PDC_display_cursor(int oldrow, int oldcol, int newrow, int newcol,
                       int visibility)
{
    qor::ui::qurses::Screen& screen = qor::ui::qurses::Screen::Get();


    if (visibility == -1)
        _toggle_cursor(screen);
    else
    {
        pdc_visible_cursor = TRUE;
        _display_cursor(screen, oldrow, oldcol, newrow, newcol);
    }

    return OK;
}

void PDC_blink_cursor(XtPointer, XtIntervalId *)
{

    _toggle_cursor(qor::ui::qurses::Screen::Get());
    XtAppAddTimeOut(pdc_app_context, pdc_app_data.cursorBlinkRate,
                    PDC_blink_cursor, NULL);
}

/* position hardware cursor at (y, x) */

void X11Platform::gotoyx(int row, int col)
{

    PDC_display_cursor(screen_.cursor_row(), screen_.cursor_col(), row, col,
                       screen_.cursor_visibility());
}

/* update the given physical line to look like the corresponding line in
   curscr */

/* Output a block of characters with common attributes */

static int _new_packet(::chtype attr, int len, int col, int row,
                       XChar2b *text, qor::ui::qurses::Screen& screen)
{
    XRectangle bounds;
    GC gc;
    int xpos, ypos;
    short fore, back;
    ::attr_t sysattrs;
    bool rev;

    screen.PairContent(PAIR_NUMBER(attr), &fore, &back);

    /* Specify the color table offsets */

    sysattrs = screen.screen_attrs();

    if ((attr & A_BOLD) && !(sysattrs & A_BOLD))
        fore |= 8;
    if ((attr & A_BLINK) && !(sysattrs & A_BLINK))
        back |= 8;

    rev = !!(attr & A_REVERSE);

    /* Determine which GC to use - normal, italic or bold */

    if ((attr & A_ITALIC) && (sysattrs & A_ITALIC))
        gc = pdc_italic_gc;
    else if ((attr & A_BOLD) && (sysattrs & A_BOLD))
        gc = pdc_bold_gc;
    else
        gc = pdc_normal_gc;

    _make_xy(col, row, &xpos, &ypos);

    bounds.x = xpos;
    bounds.y = ypos - pdc_fascent;
    bounds.width = pdc_fwidth * len;
    bounds.height = pdc_fheight;

    XSetClipRectangles(XCURSESDISPLAY, gc, 0, 0, &bounds, 1, Unsorted);

    if (pdc_blinked_off && (sysattrs & A_BLINK) && (attr & A_BLINK))
    {
        XSetForeground(XCURSESDISPLAY, gc, pdc_color[rev ? fore : back]);
        XFillRectangle(XCURSESDISPLAY, XCURSESWIN, gc, xpos, bounds.y,
                       bounds.width, pdc_fheight);
    }
    else
    {
        /* Draw it */

        XSetForeground(XCURSESDISPLAY, gc, pdc_color[rev ? back : fore]);
        XSetBackground(XCURSESDISPLAY, gc, pdc_color[rev ? fore : back]);

        XDrawImageString16(
            XCURSESDISPLAY, XCURSESWIN, gc, xpos, ypos, text, len);

        /* Underline, etc. */

        if (attr & (A_LEFT | A_RIGHT | A_UNDERLINE))
        {
            int k;

            if (screen.line_color() != -1)
                XSetForeground(XCURSESDISPLAY, gc, pdc_color[screen.line_color()]);

            if (attr & A_UNDERLINE)
                XDrawLine(XCURSESDISPLAY, XCURSESWIN, gc,
                          xpos, ypos + 1, xpos + pdc_fwidth * len, ypos + 1);

            if (attr & A_LEFT)
                for (k = 0; k < len; k++)
                {
                    int x = xpos + pdc_fwidth * k;
                    XDrawLine(XCURSESDISPLAY, XCURSESWIN, gc,
                              x, ypos - pdc_fascent, x, ypos + pdc_fdescent);
                }

            if (attr & A_RIGHT)
                for (k = 0; k < len; k++)
                {
                    int x = xpos + pdc_fwidth * (k + 1) - 1;
                    XDrawLine(XCURSESDISPLAY, XCURSESWIN, gc,
                              x, ypos - pdc_fascent, x, ypos + pdc_fdescent);
                }
        }
    }


    return OK;
}

/* The core display routine -- update one line of text */

void X11Platform::transform_line(int lineno, int x, int len,
                                 const ::chtype *srcp)
{
    XChar2b text[513];
    ::chtype old_attr, attr;
    int i, j;


    if (!len)
        return;

    old_attr = *srcp & A_ATTRIBUTES;

    for (i = 0, j = 0; j < len; j++)
    {
        ::chtype curr = srcp[j];

        attr = curr & A_ATTRIBUTES;

        if (attr & A_ALTCHARSET && !(curr & 0xff80))
        {
            attr ^= A_ALTCHARSET;
            curr = screen_.AcsMap()[curr & 0x7f];
        }

        if (attr != old_attr)
        {
            if (_new_packet(old_attr, i, x, lineno, text, screen_) == ERR)
                return;

            old_attr = attr;
            x += i;
            i = 0;
        }

        text[i].byte1 = (curr & 0xff00) >> 8;
        text[i++].byte2 = curr & 0x00ff;
    }

    _new_packet(old_attr, i, x, lineno, text, screen_);
}

void X11Platform::doupdate(void)
{
    XSync(XtDisplay(pdc_toplevel), False);
}
