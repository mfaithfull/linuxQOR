// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/mouse.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/mouse.c converted (§3.2).
 *
 * Mouse API consolidated to the classic form only (§5.14 / §3.4): the
 * NCURSES_MOUSE_VERSION/PDC_NCMOUSE/nc_getmouse path is dropped — its
 * declaration and the getmouse macro switch were removed from curses.h,
 * and no trampoline for nc_getmouse is provided here. Mouse_status,
 * trap_mbe_ and mouse_wait_ are direct Screen members (step 7c field
 * migration); the static ungot (mouse.c:145) is a private Screen member.
 *
 * wmouse_position/wenclose/wmouse_trafo are Window methods; the rest are
 * Screen methods. The C API entry points are extern "C" trampolines.
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"

#include <string.h>

namespace qor { namespace ui { namespace qurses {

/*----------------------------------------------------------------------
 * Screen-level mouse interface (classic form)
 *----------------------------------------------------------------------*/

int Screen::MouseSet(mmask_t mbe)
{

    if (!started_)
        return ERR;

    trap_mbe_ = mbe;
    platform().mouse_set();
    return OK;
}

int Screen::MouseOn(mmask_t mbe)
{

    if (!started_)
        return ERR;

    trap_mbe_ |= mbe;
    platform().mouse_set();
    return OK;
}

int Screen::MouseOff(mmask_t mbe)
{

    if (!started_)
        return ERR;

    trap_mbe_ &= ~mbe;
    platform().mouse_set();
    return OK;
}

int Screen::RequestMousePos()
{

    return OK;
}

mmask_t Screen::GetMouse()
{

    return started_ ? trap_mbe_ : static_cast<mmask_t>(0);
}

int Screen::MouseInterval(int wait)
{
    int old_wait;


    if (!started_)
        return ERR;

    old_wait = mouse_wait_;

    if (wait >= 0 && wait <= 1000)
        mouse_wait_ = wait;

    return old_wait;
}

mmask_t Screen::MouseMask(mmask_t mask, mmask_t *oldmask)
{

    if (!started_)
        return static_cast<mmask_t>(0);

    if (oldmask)
        *oldmask = trap_mbe_;

    /* The ncurses interface doesn't work with our move events, so
       filter them here */

    mask &= ~(BUTTON1_MOVED | BUTTON2_MOVED | BUTTON3_MOVED);

    MouseSet(mask);

    return trap_mbe_;
}

bool Screen::MouseTrafo(int *y, int *x, bool to_screen)
{

    return StdScr().MouseTrafo(y, x, to_screen);
}

int Screen::UngetMouse(MEVENT *event)
{
    int i;
    mmask_t bstate;


    if (!event || ungot)
        return ERR;

    ungot = true;

    mouse_status_.x = event->x;
    mouse_status_.y = event->y;

    mouse_status_.changes = 0;
    bstate = event->bstate;

    for (i = 0; i < 3; i++)
    {
        int shf = i * 5;
        short button = 0;

        if (bstate & static_cast<mmask_t>((BUTTON1_RELEASED | BUTTON1_PRESSED |
            BUTTON1_CLICKED | BUTTON1_DOUBLE_CLICKED) << shf))
        {
            mouse_status_.changes |= 1 << i;

            if (bstate & static_cast<mmask_t>(BUTTON1_PRESSED << shf))
                button = BUTTON_PRESSED;
            if (bstate & static_cast<mmask_t>(BUTTON1_CLICKED << shf))
                button = BUTTON_CLICKED;
            if (bstate & static_cast<mmask_t>(BUTTON1_DOUBLE_CLICKED << shf))
                button = BUTTON_DOUBLE_CLICKED;

            if (bstate & BUTTON_MODIFIER_SHIFT)
                button |= PDC_BUTTON_SHIFT;
            if (bstate & BUTTON_MODIFIER_CONTROL)
                button |= PDC_BUTTON_CONTROL;
            if (bstate & BUTTON_MODIFIER_ALT)
                button |= PDC_BUTTON_ALT;
        }

        mouse_status_.button[i] = button;
    }

    if (bstate & BUTTON4_PRESSED)
        mouse_status_.changes |= PDC_MOUSE_WHEEL_UP;
    else if (bstate & BUTTON5_PRESSED)
        mouse_status_.changes |= PDC_MOUSE_WHEEL_DOWN;

    return UngetCh(KEY_MOUSE);
}

bool Screen::HasMouse()
{
    return platform().has_mouse();
}

/*----------------------------------------------------------------------
 * Window-level mouse queries
 *----------------------------------------------------------------------*/

bool Window::Encloses(int y, int x) const
{

    return (y >= beg_y_ && y < beg_y_ + max_y_
                && x >= beg_x_ && x < beg_x_ + max_x_);
}

void Window::MousePosition(int *y, int *x)
{

    const ::MOUSE_STATUS& ms = Screen::Get().mouse_status();

    if (Encloses(ms.y, ms.x))
    {
        if (y)
            *y = ms.y - beg_y_;
        if (x)
            *x = ms.x - beg_x_;
    }
    else
    {
        if (y)
            *y = -1;
        if (x)
            *x = -1;
    }
}

bool Window::MouseTrafo(int *y, int *x, bool to_screen)
{
    int newy, newx;


    if (!y || !x)
        return false;

    newy = *y;
    newx = *x;

    if (to_screen)
    {
        newy += beg_y_;
        newx += beg_x_;

        if (!Encloses(newy, newx))
            return false;
    }
    else
    {
        if (Encloses(newy, newx))
        {
            newy -= beg_y_;
            newx -= beg_x_;
        }
        else
            return false;
    }

    *y = newy;
    *x = newx;

    return true;
}

}}}//qor::ui::qurses
