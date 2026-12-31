// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/debug.md

#include "src/configuration/configuration.h"


#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

static bool want_fflush = false;

namespace qor { namespace ui { namespace qurses {

void Screen::TraceOn()
{
    if (!started_)
        return;

    if (db_fp_)
        fclose(db_fp_);

    /* open debug log file append */
    db_fp_ = fopen("trace", "a");
    if (!db_fp_)
    {
        fprintf(stderr, "PDC_debug(): Unable to open debug log file\n");
        return;
    }

    if (getenv("PDC_TRACE_FLUSH"))
        want_fflush = true;

}

void Screen::TraceOff()
{
    if (!started_ || !db_fp_)
        return;


    fclose(db_fp_);
    db_fp_ = nullptr;
    want_fflush = false;
}

}}}//qor::ui::qurses


extern "C" {

void PDC_debug(const char *fmt, ...)
{
    va_list args;
    char hms[9];
    time_t now;

    if (!qor::ui::qurses::Screen::Get().alive())
        return;

    FILE *fp = qor::ui::qurses::Screen::Get().dbfp();

    if (!fp)
        return;

    time(&now);
    strftime(hms, 9, "%H:%M:%S", localtime(&now));
    fprintf(fp, "At: %8.8ld - %s ", static_cast<long>(clock()), hms);

    va_start(args, fmt);
    vfprintf(fp, fmt, args);
    va_end(args);

    /* If you are crashing and losing debugging information, enable this
       by setting the environment variable PDC_TRACE_FLUSH. This may
       impact performance. */

    if (want_fflush)
        fflush(fp);

    /* If with PDC_TRACE_FLUSH enabled you are still losing logging in
       crashes, you may need to add a platform-dependent mechanism to
       flush the OS buffers as well (such as fsync() on POSIX) -- but
       expect terrible performance. */
}

}
