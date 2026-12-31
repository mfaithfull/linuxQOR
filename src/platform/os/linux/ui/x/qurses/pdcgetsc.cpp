// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/pdcgetsc.md

#include "src/configuration/configuration.h"

/* PDCurses */

#include "pdcx11.h"

#include "x11_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

/* return width of screen/viewport */

int X11Platform::get_columns(void)
{

    return pdc_wwidth / pdc_fwidth;
}

/* get the cursor size/shape */

int X11Platform::get_cursor_mode(void)
{
    return 0;
}

/* return number of screen rows */

int X11Platform::get_rows(void)
{

    return pdc_wheight / pdc_fheight;
}
