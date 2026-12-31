// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/printw.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2d): pdcurses/printw.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * vwprintw/vw_printw are the real implementation (Window methods); wprintw/
 * mvwprintw are variadic member functions that route through vwprintw, and
 * printw/mvprintw operate on stdscr and live on Screen (variadic, routing
 * through the stdscr Window). The C API entry points are extern "C"
 * trampolines (decisions 1/2).
 *
 * §4.4: variadic member functions are kept, but all formatting goes through
 * the v* form. A variadic extern "C" trampoline cannot forward "..." to
 * another variadic function, so each variadic trampoline opens its own
 * va_list and dispatches to the v* form (Window::vwprintw), mirroring the
 * original C body so the PDCDEBUG trace ordering is preserved (§4.3).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


#include <stdarg.h>

namespace qor { namespace ui { namespace qurses {

int Window::PrintWV(const char *fmt, va_list varglist)
{
    char printbuf[513];
    int len;


#ifdef HAVE_VSNPRINTF
    len = vsnprintf(printbuf, 512, fmt, varglist);
#else
    len = vsprintf(printbuf, fmt, varglist);
#endif

    return (AddStr(printbuf) == ERR) ? ERR : len;
}

int Window::PrintW(const char *fmt, ...)
{
    va_list args;
    int retval;


    va_start(args, fmt);
    retval = PrintWV(fmt, args);
    va_end(args);

    return retval;
}

int Window::MvPrintW(int y, int x, const char *fmt, ...)
{
    va_list args;
    int retval;


    if (Move(y, x) == ERR)
        return ERR;

    va_start(args, fmt);
    retval = PrintWV(fmt, args);
    va_end(args);

    return retval;
}

int Screen::PrintW(const char *fmt, ...)
{
    va_list args;
    int retval;


    va_start(args, fmt);
    retval = StdScr().PrintWV(fmt, args);
    va_end(args);

    return retval;
}

int Screen::MvPrintW(int y, int x, const char *fmt, ...)
{
    va_list args;
    int retval;


    if (Move(y, x) == ERR)
        return ERR;

    va_start(args, fmt);
    retval = StdScr().PrintWV(fmt, args);
    va_end(args);

    return retval;
}

}}}//qor::ui::qurses
