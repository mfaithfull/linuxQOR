// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/inopts.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/inopts.c converted (§3.2).
 *
 * Screen-level: cbreak/nocbreak/echo/noecho/halfdelay/meta/nl/nonl/
 * raw/noraw/noqiflush/qiflush/timeout/typeahead/crmode/nocrmode.
 * Window-level: keypad/nodelay/wtimeout/wgetdelay/is_keypad/is_nodelay/
 * intrflush/notimeout/is_notimeout (they set _use_keypad/_nodelay/
 * _delayms on the owned ::_win).
 *
 * The screen-level mode fields are direct Screen members (step 7c field
 * migration, docs/CPP_PLAN6.md §6). The C API entry points are extern "C"
 * trampolines.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"


namespace qor { namespace ui { namespace qurses {

/*----------------------------------------------------------------------
 * Screen-level input/output modes
 *----------------------------------------------------------------------*/

int Screen::CBreak()
{

    if (!started_)
        return ERR;

    cbreak_ = true;

    return OK;
}

int Screen::NoCBreak()
{

    if (!started_)
        return ERR;

    cbreak_ = false;
    delay_tenths_ = 0;

    return OK;
}

int Screen::Echo()
{

    if (!started_)
        return ERR;

    echo_ = true;

    return OK;
}

int Screen::NoEcho()
{

    if (!started_)
        return ERR;

    echo_ = false;

    return OK;
}

int Screen::HalfDelay(int tenths)
{

    if (!started_ || tenths < 1 || tenths > 255)
        return ERR;

    delay_tenths_ = tenths;

    return OK;
}

int Screen::Meta(WINDOW* win, bool bf)
{
    (void) win;


    if (!started_)
        return ERR;

    raw_inp_ = bf;

    return OK;
}

int Screen::NL()
{

    if (!started_)
        return ERR;

    autocr_ = true;

    return OK;
}

int Screen::NonL()
{

    if (!started_)
        return ERR;

    autocr_ = false;

    return OK;
}

int Screen::Raw()
{

    if (!started_)
        return ERR;

    platform().set_keyboard_binary(true);
    raw_inp_ = true;

    return OK;
}

int Screen::NoRaw()
{

    if (!started_)
        return ERR;

    platform().set_keyboard_binary(false);
    raw_inp_ = false;

    return OK;
}

void Screen::NoQIFlush()
{
}

void Screen::QIFlush()
{
}

void Screen::Timeout(int delay)
{

    StdScr().Timeout(delay);
}

int Screen::Typeahead(int fildes)
{
    (void) fildes;


    return OK;
}

int Screen::CrMode()
{

    return CBreak();
}

int Screen::NoCrMode()
{

    return NoCBreak();
}

/*----------------------------------------------------------------------
 * Window-level input options
 *----------------------------------------------------------------------*/

int Window::Keypad(bool bf)
{

    if (!lines_)
        return ERR;

    use_keypad_ = bf;

    return OK;
}

int Window::NoDelay(bool flag)
{

    if (!lines_)
        return ERR;

    nodelay_ = flag;

    return OK;
}

void Window::Timeout(int delay)
{

    if (!lines_)
        return;

    if (delay < 0)
    {
        /* This causes a blocking read on the window, so turn on delay
           mode */

        nodelay_ = false;
        delay_ms_ = 0;
    }
    else if (!delay)
    {
        /* This causes a non-blocking read on the window, so turn off
           delay mode */

        nodelay_ = true;
        delay_ms_ = 0;
    }
    else
    {
        /* This causes the read on the window to delay for the number of
           milliseconds. Also forces the window into non-blocking read
           mode */

        delay_ms_ = delay;
    }
}

int Window::GetDelay()
{

    if (!lines_)
        return 0;

    return delay_ms_;
}

bool Window::IsKeypad() const
{

    if (!lines_)
        return false;

    return use_keypad_;
}

bool Window::IsNoDelay() const
{

    if (!lines_)
        return false;

    return nodelay_;
}

int Window::IntrFlush(bool bf)
{
    (void) bf;


    return OK;
}

int Window::NoTimeout(bool flag)
{
    (void) flag;


    return OK;
}

bool Window::IsNoTimeout() const
{

    return false;
}

}}}//qor::ui::qurses
