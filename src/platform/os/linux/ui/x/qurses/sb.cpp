// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/sb.md

#include "src/configuration/configuration.h"

/* PDCurses */

#include "pdcx11.h"

/*man-start**************************************************************

sb
--

### Synopsis

    int sb_init(void)
    int sb_set_horz(int total, int viewport, int cur)
    int sb_set_vert(int total, int viewport, int cur)
    int sb_get_horz(int *total, int *viewport, int *cur)
    int sb_get_vert(int *total, int *viewport, int *cur)
    int sb_refresh(void);

### Description

   These functions manipulate the scrollbar (X11 only).

### Return Value

   All functions return OK on success and ERR on error.

### Portability

    Function              | X/Open | ncurses | NetBSD
    :---------------------|:------:|:-------:|:------:
    sb_init               |    -   |    -    |   -
    sb_set_horz           |    -   |    -    |   -
    sb_set_vert           |    -   |    -    |   -
    sb_get_horz           |    -   |    -    |   -
    sb_get_vert           |    -   |    -    |   -
    sb_refresh            |    -   |    -    |   -

**man-end****************************************************************/

#ifdef USE_XAW3D
# include <Xaw3d/Box.h>
# include <Xaw3d/Scrollbar.h>
#elif defined(USE_NEXTAW)
# include <neXtaw/Box.h>
# include <neXtaw/Scrollbar.h>
#else
# include <Xaw/Box.h>
# include <Xaw/Scrollbar.h>
#endif

#include "scrlbox.h"

#include "x11_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

#if NeedWidePrototypes
# define PDC_SCROLLBAR_TYPE double
#else
# define PDC_SCROLLBAR_TYPE float
#endif

void X11Platform::scroll_up_down(Widget w, XtPointer client_data,
                                 XtPointer call_data)
{
    X11Platform* self = static_cast<X11Platform*>(client_data);
    int pixels = (long) call_data;
    int total_y = self->sb_total_y_ * pdc_fheight;
    int viewport_y = self->sb_viewport_y_ * pdc_fheight;
    int cur_y = self->sb_cur_y_ * pdc_fheight;

    /* When pixels is negative, right button pressed, move data down,
       thumb moves up.  Otherwise, left button pressed, pixels positive,
       move data up, thumb down. */

    cur_y += pixels;

    /* limit panning to size of overall */

    if (cur_y < 0)
        cur_y = 0;
    else
        if (cur_y > (total_y - viewport_y))
            cur_y = total_y - viewport_y;

    self->sb_cur_y_ = cur_y / pdc_fheight;

    XawScrollbarSetThumb(w, (double)((double)cur_y / (double)total_y),
                         (double)((double)viewport_y / (double)total_y));
}

void X11Platform::scroll_left_right(Widget w, XtPointer client_data,
                                    XtPointer call_data)
{
    X11Platform* self = static_cast<X11Platform*>(client_data);
    int pixels = (long) call_data;
    int total_x = self->sb_total_x_ * pdc_fwidth;
    int viewport_x = self->sb_viewport_x_ * pdc_fwidth;
    int cur_x = self->sb_cur_x_ * pdc_fwidth;

    cur_x += pixels;

    /* limit panning to size of overall */

    if (cur_x < 0)
        cur_x = 0;
    else
        if (cur_x > (total_x - viewport_x))
            cur_x = total_x - viewport_x;

    self->sb_cur_x_ = cur_x / pdc_fwidth;

    XawScrollbarSetThumb(w, (double)((double)cur_x / (double)total_x),
                         (double)((double)viewport_x / (double)total_x));
}

void X11Platform::thumb_up_down(Widget w, XtPointer client_data,
                                XtPointer call_data)
{
    X11Platform* self = static_cast<X11Platform*>(client_data);
    double percent = *(double *) call_data;
    double total_y = (double) self->sb_total_y_;
    double viewport_y = (double) self->sb_viewport_y_;
    int cur_y = self->sb_cur_y_;

    /* If the size of the viewport is > overall area simply return,
       as no scrolling is permitted. */

    if (self->sb_viewport_y_ >= self->sb_total_y_)
        return;

    if ((self->sb_cur_y_ = (int)((double)total_y * percent)) >=
        (total_y - viewport_y))
        self->sb_cur_y_ = total_y - viewport_y;

    XawScrollbarSetThumb(w, (double)(cur_y / total_y),
                         (double)(viewport_y / total_y));
}

void X11Platform::thumb_left_right(Widget w, XtPointer client_data,
                                   XtPointer call_data)
{
    X11Platform* self = static_cast<X11Platform*>(client_data);
    double percent = *(double *) call_data;
    double total_x = (double) self->sb_total_x_;
    double viewport_x = (double) self->sb_viewport_x_;
    int cur_x = self->sb_cur_x_;

    if (self->sb_viewport_x_ >= self->sb_total_x_)
        return;

    if ((self->sb_cur_x_ = (int)((float)total_x * percent)) >=
        (total_x - viewport_x))
        self->sb_cur_x_ = total_x - viewport_x;

    XawScrollbarSetThumb(w, (double)(cur_x / total_x),
                         (double)(viewport_x / total_x));
}

bool X11Platform::scrollbar_init(const char *program_name)
{
    if (pdc_app_data.scrollbarWidth && sb_started_)
    {
        scroll_box_ = XtVaCreateManagedWidget(program_name,
            scrollBoxWidgetClass, pdc_toplevel, XtNwidth,
            pdc_wwidth + pdc_app_data.scrollbarWidth,
            XtNheight, pdc_wheight + pdc_app_data.scrollbarWidth,
            XtNwidthInc, pdc_fwidth, XtNheightInc, pdc_fheight, NULL);

        pdc_drawing = XtVaCreateManagedWidget(program_name,
            boxWidgetClass, scroll_box_, XtNwidth,
            pdc_wwidth, XtNheight, pdc_wheight, XtNwidthInc,
            pdc_fwidth, XtNheightInc, pdc_fheight, NULL);

        scroll_vert_ = XtVaCreateManagedWidget("scrollVert",
            scrollbarWidgetClass, scroll_box_, XtNorientation,
            XtorientVertical, XtNheight, pdc_wheight, XtNwidth,
            pdc_app_data.scrollbarWidth, NULL);

        XtAddCallback(scroll_vert_, XtNscrollProc,
                       &X11Platform::scroll_up_down, this);
        XtAddCallback(scroll_vert_, XtNjumpProc,
                       &X11Platform::thumb_up_down, this);

        scroll_horiz_ = XtVaCreateManagedWidget("scrollHoriz",
            scrollbarWidgetClass, scroll_box_, XtNorientation,
            XtorientHorizontal, XtNwidth, pdc_wwidth, XtNheight,
            pdc_app_data.scrollbarWidth, NULL);

        XtAddCallback(scroll_horiz_, XtNscrollProc,
                       &X11Platform::scroll_left_right, this);
        XtAddCallback(scroll_horiz_, XtNjumpProc,
                       &X11Platform::thumb_left_right, this);

        return TRUE;
    }

    return FALSE;
}

/* sb_init() is the sb initialization routine.
   This must be called before initscr(). */

int X11Platform::sb_init(void)
{

    if (screen_.alive())
        return ERR;

    sb_started_ = TRUE;
    sb_viewport_y_ = sb_viewport_x_ = 0;
    sb_total_y_ = sb_total_x_ = sb_cur_y_ = sb_cur_x_ = 0;

    return OK;
}

/* sb_set_horz() - Used to set horizontal scrollbar.

   total = total number of columns
   viewport = size of viewport in columns
   cur = current column in total */

int X11Platform::sb_set_horz(int total, int viewport, int cur)
{

    if (!screen_.alive())
        return ERR;

    sb_total_x_ = total;
    sb_viewport_x_ = viewport;
    sb_cur_x_ = cur;

    return OK;
}

/* sb_set_vert() - Used to set vertical scrollbar.

   total = total number of columns on line
   viewport = size of viewport in columns
   cur = current column in total */

int X11Platform::sb_set_vert(int total, int viewport, int cur)
{

    if (!screen_.alive())
        return ERR;

    sb_total_y_ = total;
    sb_viewport_y_ = viewport;
    sb_cur_y_ = cur;

    return OK;
}

/* sb_get_horz() - Used to get horizontal scrollbar.

   total = total number of lines
   viewport = size of viewport in lines
   cur = current line in total */

int X11Platform::sb_get_horz(int *total, int *viewport, int *cur)
{

    if (!screen_.alive())
        return ERR;

    if (total)
        *total = sb_total_x_;
    if (viewport)
        *viewport = sb_viewport_x_;
    if (cur)
        *cur = sb_cur_x_;

    return OK;
}

/* sb_get_vert() - Used to get vertical scrollbar.

   total = total number of lines
   viewport = size of viewport in lines
   cur = current line in total */

int X11Platform::sb_get_vert(int *total, int *viewport, int *cur)
{

    if (!screen_.alive())
        return ERR;

    if (total)
        *total = sb_total_y_;
    if (viewport)
        *viewport = sb_viewport_y_;
    if (cur)
        *cur = sb_cur_y_;

    return OK;
}

/* sb_refresh() - Used to draw the scrollbars. */

int X11Platform::sb_refresh(void)
{

    if (!screen_.alive())
        return ERR;

    if (sb_started_)
    {
        PDC_SCROLLBAR_TYPE total_y = sb_total_y_;
        PDC_SCROLLBAR_TYPE total_x = sb_total_x_;

        if (total_y)
            XawScrollbarSetThumb(scroll_vert_,
                (PDC_SCROLLBAR_TYPE)(sb_cur_y_) / total_y,
                (PDC_SCROLLBAR_TYPE)(sb_viewport_y_) / total_y);

        if (total_x)
            XawScrollbarSetThumb(scroll_horiz_,
                (PDC_SCROLLBAR_TYPE)(sb_cur_x_) / total_x,
                (PDC_SCROLLBAR_TYPE)(sb_viewport_x_) / total_x);
    }

    return OK;
}
