// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/pdcgetsc.md

#include "src/configuration/configuration.h"

#include "pdcwin.h"

#include "wincon_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::win::qurses;

/* get the cursor size/shape */

int WinConPlatform::get_cursor_mode(void)
{
    CONSOLE_CURSOR_INFO ci;

    

    GetConsoleCursorInfo(pdc_con_out, &ci);

    return ci.dwSize;
}

/* return number of screen rows */

int WinConPlatform::get_rows(void)
{
    CONSOLE_SCREEN_BUFFER_INFO scr;

    

    GetConsoleScreenBufferInfo(pdc_con_out, &scr);

    return scr.srWindow.Bottom - scr.srWindow.Top + 1;
}

/* return width of screen/viewport */

int WinConPlatform::get_columns(void)
{
    CONSOLE_SCREEN_BUFFER_INFO scr;

    

    GetConsoleScreenBufferInfo(pdc_con_out, &scr);

    return scr.srWindow.Right - scr.srWindow.Left + 1;
}
