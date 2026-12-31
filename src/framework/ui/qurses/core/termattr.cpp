// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/termattr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/termattr.c converted into
 * qurses free functions (mostly stateless, §3.2/§3.5).
 *
 * termattrs()/term_attrs() read the Screen screen_attrs() accessor and
 * longname() reads the ttytype member; the screen state lives in Screen's
 * direct members (step 7c field migration). The C API entry points are
 * extern "C" trampolines.
 */

#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"

#include <limits.h>
#include <string.h>

namespace qor { namespace ui { namespace qurses {

int baudrate()
{

    return INT_MAX;
}

char erasechar()
{

    return _ECHAR;      /* character delete char (^H) */
}

bool has_ic()
{

    return true;
}

bool has_il()
{

    return true;
}

char killchar()
{

    return _DLCHAR;     /* line delete char (^U) */
}

char* longname()
{

    /* Skip "pdcurses|"; the ttytype_ string is set once at init and never
     * mutated, so the pointer stays valid (matches the old char ttytype[]). */
    return const_cast<char*>(Screen::Get().TtyType() + 9);
}

chtype termattrs()
{

    return static_cast<chtype>(Screen::Get().screen_attrs());
}

attr_t term_attrs()
{

    return Screen::Get().screen_attrs();
}

char* termname()
{
    static char _termname[14] = "pdcurses";


    return _termname;
}

char wordchar()
{

    return _DWCHAR;         /* word delete char */
}

int erasewchar(wchar_t *ch)
{

    if (!ch)
        return ERR;

    *ch = static_cast<wchar_t>(_ECHAR);

    return OK;
}

int killwchar(wchar_t *ch)
{

    if (!ch)
        return ERR;

    *ch = static_cast<wchar_t>(_DLCHAR);

    return OK;
}

}}}//qor::ui::qurses
