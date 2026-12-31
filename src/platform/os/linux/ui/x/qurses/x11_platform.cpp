// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/x11_platform.md

#include "src/configuration/configuration.h"

#include "pdcx11.h"

#include "x11_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

/* Saved-args hook storage: keeps its defaults; X11Platform::scr_open() reads
 * it through pdc_saved_argc() / pdc_saved_argv(). */
static char *default_prog_name[] = {(char *)"PDCurses", nullptr};
static int saved_argc = 1;
static char **saved_argv = default_prog_name;

/* Saved-args accessors, declared in x11_platform.h. */
namespace qor { namespace ui { namespace lin { namespace x { namespace qurses {

X11Platform::X11Platform(::qor::ui::qurses::Screen* screen)
    : screen_(*screen)
{
}

int pdc_saved_argc()
{
    return saved_argc;
}

char **pdc_saved_argv()
{
    return saved_argv;
}

void pdc_set_args(int c, char **v)
{
    saved_argc = c;
    saved_argv = v;
}

}}}}}//qor::ui::lin::x::qurses
