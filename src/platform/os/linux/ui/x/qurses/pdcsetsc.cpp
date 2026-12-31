// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/pdcsetsc.md

#include "src/configuration/configuration.h"

/* PDCurses */

#include "pdcx11.h"

#include "x11_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

/*man-start**************************************************************

pdcsetsc
--------

### Synopsis

    int PDC_set_blink(bool blinkon);
    int PDC_set_bold(bool boldon);
    void PDC_set_title(const char *title);

### Description

   PDC_set_blink() toggles whether the A_BLINK attribute sets an actual
   blink mode (TRUE), or sets the background color to high intensity
   (FALSE). The default is platform-dependent (FALSE in most cases). It
   returns OK if it could set the state to match the given parameter,
   ERR otherwise.

   PDC_set_bold() toggles whether the A_BOLD attribute selects an actual
   bold font (TRUE), or sets the foreground color to high intensity
   (FALSE). It returns OK if it could set the state to match the given
   parameter, ERR otherwise.

   PDC_set_title() sets the title of the window in which the curses
   program is running. This function may not do anything on some
   platforms.

### Portability

    Function              | X/Open | ncurses | NetBSD
    :---------------------|:------:|:-------:|:------:
    PDC_set_blink         |    -   |    -    |   -
    PDC_set_bold          |    -   |    -    |   -
    PDC_set_title         |    -   |    -    |   -

**man-end****************************************************************/

int X11Platform::curs_set(int visibility)
{
    int ret_vis = screen_.cursor_visibility();


    if (visibility != -1)
        screen_.set_cursor_visibility(visibility);

    PDC_display_cursor(screen_.cursor_row(), screen_.cursor_col(),
                       screen_.cursor_row(), screen_.cursor_col(),
                       visibility);

    return ret_vis;
}

void X11Platform::set_title(const char *title)
{

    if (!screen_.alive())
        return;

    XtVaSetValues(pdc_toplevel, XtNtitle, title, NULL);
}

int X11Platform::set_blink(bool blinkon)
{
    if (!screen_.alive())
        return ERR;

    if (screen_.color_started())
        screen_.set_colors(PDC_MAXCOL);

    if (blinkon)
    {
        if (!(screen_.screen_attrs() & A_BLINK))
        {
            screen_.set_screen_attrs(screen_.screen_attrs() | A_BLINK);
            pdc_blinked_off = FALSE;
            XtAppAddTimeOut(pdc_app_context, pdc_app_data.textBlinkRate,
                            PDC_blink_text, NULL);
        }
    }
    else
        screen_.set_screen_attrs(screen_.screen_attrs() & ~A_BLINK);

    return OK;
}

int X11Platform::set_bold(bool boldon)
{
    if (!screen_.alive())
        return ERR;

    if (boldon)
        screen_.set_screen_attrs(screen_.screen_attrs() | A_BOLD);
    else
        screen_.set_screen_attrs(screen_.screen_attrs() & ~A_BOLD);

    return OK;
}
