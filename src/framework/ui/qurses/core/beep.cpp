// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/beep.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/beep.c converted (§3.2).
 *
 * beep()/flash() are Screen methods. flash() walks curscr cell-by-cell —
 * a smoke test for the Window/SCREEN struct access (§5.12); it calls
 * wrefresh (still C, refresh.c — Step 5) and napms (kernel.cpp).
 */

#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"


namespace qor { namespace ui { namespace qurses {

int Screen::Beep()
{

    if (!started_)
        return ERR;

    if (audible_)
        platform().beep();
    else
        Flash();

    return OK;
}

int Screen::Flash()
{
    int z, y, x;


    if (!curscr_)
        return ERR;

    /* Reverse each cell; wait; restore the screen */

    chtype** rows = curscr_->Lines();

    for (z = 0; z < 2; z++)
    {
        for (y = 0; y < lines_; y++)
            for (x = 0; x < cols_; x++)
                rows[y][x] ^= A_REVERSE;

        CursCr().wrefresh();

        if (!z)
            Napms(50);
    }

    return OK;
}

}}}//qor::ui::qurses

/* Phase 6 step 5: the extern "C" trampolines (beep/flash) are removed;
 * callers use qor::ui::qurses::Screen::Beep()/Flash(). */
