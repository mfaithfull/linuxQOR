// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/pdcsetsc.md

#include "src/configuration/configuration.h"

#include "pdcwin.h"

#include "wincon_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::win::qurses;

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

int WinConPlatform::curs_set(int visibility)
{
    CONSOLE_CURSOR_INFO cci;
    int ret_vis;

    

    ret_vis = screen_.cursor_visibility();

    if (GetConsoleCursorInfo(pdc_con_out, &cci) == FALSE)
        return ERR;

    switch(visibility)
    {
    case 0:             /* invisible */
        cci.bVisible = FALSE;
        break;
    case 2:             /* highly visible */
        cci.bVisible = TRUE;
        cci.dwSize = 95;
        break;
    default:            /* normal visibility */
        cci.bVisible = TRUE;
        cci.dwSize = screen_.orig_cursor();
        break;
    }

    if (SetConsoleCursorInfo(pdc_con_out, &cci) == FALSE)
        return ERR;

    screen_.set_cursor_visibility(visibility);
    return ret_vis;
}

void WinConPlatform::set_title(const char *title)
{
    wchar_t wtitle[512];
    

    qor::ui::qurses::mbstowcs(wtitle, title, 511);
    SetConsoleTitleW(wtitle);
}

int WinConPlatform::set_blink(bool blinkon)
{
    if (!screen_.alive())
        return ERR;

    if (screen_.color_started())
    {
        screen_.set_colors(16);
        if (can_change_color()) /* is_nt */
        {
            if (pdc_conemu || SetConsoleMode(pdc_con_out, 0x0004)) /* VT */
                screen_.set_colors(PDC_MAXCOL);

            if (!pdc_conemu)
                SetConsoleMode(pdc_con_out, 0x0010); /* LVB */
        }
    }

    if (blinkon)
    {
        if (!(screen_.screen_attrs() & A_BLINK))
        {
            screen_.set_screen_attrs(screen_.screen_attrs() | A_BLINK);
            pdc_last_blink = GetTickCount();
        }
    }
    else
    {
        if (screen_.screen_attrs() & A_BLINK)
        {
            screen_.set_screen_attrs(screen_.screen_attrs() & ~A_BLINK);
            blink_text();
        }
    }

    return OK;
}

int WinConPlatform::set_bold(bool boldon)
{
    return boldon ? ERR : OK;
}
