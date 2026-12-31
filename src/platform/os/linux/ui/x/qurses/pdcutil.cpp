// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/pdcutil.md

#include "src/configuration/configuration.h"

/* PDCurses */

#include "pdcx11.h"

#include "x11_platform.h"

#if defined(HAVE_POLL) && !defined(HAVE_USLEEP)
# include <poll.h>
#endif

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

void X11Platform::beep(void)
{

    XBell(XtDisplay(pdc_toplevel), 50);
}

void X11Platform::napms(int ms)
{

    XSync(XtDisplay(pdc_toplevel), False);

#if defined(HAVE_USLEEP)

    usleep(1000 * ms);

#elif defined(HAVE_POLL)
    {
        struct pollfd fd;
        fd.fd = -1;
        fd.events = 0;
        poll(&fd, 1, ms);
    }
#endif
}

const char *X11Platform::sysname(void)
{
    return "X11";
}
