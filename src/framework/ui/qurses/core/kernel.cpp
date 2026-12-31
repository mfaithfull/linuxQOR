// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/kernel.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/kernel.c converted.
 *
 * §5.1 rework (decision 5): save/restore uses the Screen::ModeState struct
 * (screen.h) instead of kernel.c's ctty[3] SCREEN-by-value memcpy. Only the
 * small mode fields _restore_mode actually reads (raw_out, lines, cols,
 * visibility, cursrow, curscol) plus the been_set flag are saved and
 * re-applied; no heap pointers (c_buffer/c_ungch/atrtab/lastscr/dbfp/
 * slk_winptr) are duplicated. The C memcpy also restored every other SP
 * field; the small struct intentionally does not (approved §4.2/§5.1 diff).
 *
 * Step 6 SP cutover (§4.2): linesripped[5]/linesrippedoff were non-static
 * C-linkage globals (kernel.c:95-96, extern-declared by the old initscr.c);
 * they are now private Screen members (linesripped_/linesripped_reg_). The
 * C-linkage definitions are gone.
 */

#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"


namespace qor { namespace ui { namespace qurses {

enum { PDC_SH_TTY, PDC_PR_TTY, PDC_SAVE_TTY };

void Screen::saveMode(int i)
{
    ctty_[i].been_set = true;
    ctty_[i].raw_out = raw_out_;
    ctty_[i].lines = lines_;
    ctty_[i].cols = cols_;
    ctty_[i].visibility = visibility_;
    ctty_[i].cursrow = curs_row_;
    ctty_[i].curscol = curs_col_;

    platform().save_screen_mode(i);
}

int Screen::restoreMode(int i)
{
    if (ctty_[i].been_set)
    {
        /* The C code compared the LINES/COLS globals (the current logical
         * screen size) against the saved values; lines_/cols_ are the
         * same quantity, so capture them before overwriting. */
        const int cur_lines = lines_;
        const int cur_cols = cols_;

        raw_out_ = ctty_[i].raw_out;
        lines_ = ctty_[i].lines;
        cols_ = ctty_[i].cols;
        visibility_ = ctty_[i].visibility;
        curs_row_ = ctty_[i].cursrow;
        curs_col_ = ctty_[i].curscol;

        if (ctty_[i].raw_out)
            Raw();

        platform().restore_screen_mode(i);

        if ((cur_lines != ctty_[i].lines) ||
            (cur_cols != ctty_[i].cols))
            ResizeTerm(ctty_[i].lines, ctty_[i].cols);

        platform().curs_set(ctty_[i].visibility);

        platform().gotoyx(ctty_[i].cursrow, ctty_[i].curscol);
    }

    return ctty_[i].been_set ? OK : ERR;
}

int Screen::DefProgMode()
{

    if (!started_)
        return ERR;

    saveMode(PDC_PR_TTY);

    return OK;
}

int Screen::DefShellMode()
{

    if (!started_)
        return ERR;

    saveMode(PDC_SH_TTY);

    return OK;
}

int Screen::ResetProgMode()
{

    if (!started_)
        return ERR;

    restoreMode(PDC_PR_TTY);
    platform().reset_prog_mode();

    return OK;
}

int Screen::ResetShellMode()
{

    if (!started_)
        return ERR;

    restoreMode(PDC_SH_TTY);
    platform().reset_shell_mode();

    return OK;
}

int Screen::Resetty()
{

    if (!started_)
        return ERR;

    return restoreMode(PDC_SAVE_TTY);
}

int Screen::Savetty()
{

    if (!started_)
        return ERR;

    saveMode(PDC_SAVE_TTY);

    return OK;
}

int Screen::CursSet(int visibility)
{
    int ret_vis;


    if (!started_ || visibility < 0 || visibility > 2)
        return ERR;

    ret_vis = platform().curs_set(visibility);

    /* If the cursor is changing from invisible to visible, update
       its position */

    if (visibility && !ret_vis)
        platform().gotoyx(curs_row_, curs_col_);

    return ret_vis;
}

int Screen::Napms(int ms)
{

    if (!started_)
        return ERR;

    if (dirty_)
    {
        int curs_state = visibility_;
        Window& curs = CursCr();
        bool leave_state = curs.IsLeaveOk();

        dirty_ = false;

        curs.LeaveOk(true);

        curs.wrefresh();

        curs.LeaveOk(leave_state);
        CursSet(curs_state);
    }

    if (ms)
        platform().napms(ms);

    return OK;
}

int Screen::RipOffline(int line, int (*init)(Window*, int))
{

    if (linesripped_reg_ < 5 && line && init)
    {
        linesripped_[linesripped_reg_].line = line;
        linesripped_[linesripped_reg_++].init = init;

        return OK;
    }

    return ERR;
}

int Screen::DrainNo(int ms)
{

    return Napms(ms);
}

int Screen::Resetterm()
{

    return ResetShellMode();
}

int Screen::Fixterm()
{

    return ResetProgMode();
}

int Screen::Saveterm()
{

    return DefProgMode();
}

}}}//qor::ui::qurses
