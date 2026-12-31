// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/pdcutil.md

#include "src/configuration/configuration.h"

#include "pdcwin.h"

#include "wincon_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::win::qurses;

void WinConPlatform::beep(void)
{
    

/*  MessageBeep(MB_OK); */
    MessageBeep(0XFFFFFFFF);
}

void WinConPlatform::napms(int ms)
{
    

    if ((screen_.screen_attrs() & A_BLINK) &&
        (GetTickCount() >= pdc_last_blink + 500))
        blink_text();

    Sleep(ms);
}

const char *WinConPlatform::sysname(void)
{
    return "Windows";
}
