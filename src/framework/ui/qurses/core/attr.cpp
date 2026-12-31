// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/attr.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 2c): pdcurses/attr.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wattroff/wattron/wattrset/wstandend/wstandout/getattrs/wcolor_set/
 * wattr_get/wattr_off/wattr_on/wattr_set/wchgat/mvwchgat/wunderend/
 * wunderscore are Window methods; attroff/attron/attrset/standend/standout/
 * color_set/attr_get/attr_off/attr_on/attr_set/chgat/mvchgat/underend/
 * underscore operate on stdscr and live on Screen. The C API entry points
 * are extern "C" trampolines (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"


namespace qor { namespace ui { namespace qurses {

int Window::AttrOff(chtype attrs)
{

    if (!lines_)
        return ERR;

    attrs_ &= (~attrs & A_ATTRIBUTES);

    return OK;
}

int Window::AttrOn(chtype attrs)
{
    chtype newcolr, oldcolr, newattr, oldattr;


    if (!lines_)
        return ERR;

    if ((attrs_ & A_COLOR) && (attrs & A_COLOR))
    {
        oldcolr = attrs_ & A_COLOR;
        oldattr = attrs_ ^ oldcolr;
        newcolr = attrs & A_COLOR;
        newattr = (attrs & A_ATTRIBUTES) ^ newcolr;
        newattr |= oldattr;
        attrs_ = newattr | newcolr;
    }
    else
        attrs_ |= (attrs & A_ATTRIBUTES);

    return OK;
}

int Window::AttrSet(chtype attrs)
{

    if (!lines_)
        return ERR;

    attrs_ = attrs & A_ATTRIBUTES;

    return OK;
}

int Window::StandEnd()
{

    return AttrSet(A_NORMAL);
}

int Window::StandOut()
{

    return AttrSet(A_STANDOUT);
}

chtype Window::GetAttrs()
{
    return static_cast<chtype>(attrs_);
}

int Window::ColorSet(short color_pair, void *opts)
{
    (void) opts;


    if (!lines_)
        return ERR;

    attrs_ = (attrs_ & ~A_COLOR) | COLOR_PAIR(color_pair);

    return OK;
}

int Window::AttrGet(attr_t *attrs, short *color_pair, void *opts)
{
    (void) opts;


    if (!lines_)
        return ERR;

    if (attrs)
        *attrs = attrs_ & (A_ATTRIBUTES & ~A_COLOR);

    if (color_pair)
        *color_pair = static_cast<short>(PAIR_NUMBER(attrs_));

    return OK;
}

int Window::AttrOff(attr_t attrs, void *opts)
{
    (void) opts;


    return AttrOff(attrs);
}

int Window::AttrOn(attr_t attrs, void *opts)
{
    (void) opts;


    return AttrOn(attrs);
}

int Window::AttrSet(attr_t attrs, short color_pair, void *opts)
{
    (void) opts;


    if (!lines_)
        return ERR;

    attrs_ = (attrs & (A_ATTRIBUTES & ~A_COLOR)) | COLOR_PAIR(color_pair);

    return OK;
}

int Window::Chgat(int n, attr_t attr, short color, const void *opts)
{
    (void) opts;

    chtype *dest, newattr;
    int startpos, endpos;


    if (!lines_)
        return ERR;

    newattr = (attr & (A_ATTRIBUTES & ~A_COLOR)) | COLOR_PAIR(color);

    startpos = cur_x_;
    endpos = ((n < 0) ? max_x_ : QMin(startpos + n, max_x_)) - 1;
    dest = lines_[cur_y_];

    for (n = startpos; n <= endpos; n++)
        dest[n] = (dest[n] & A_CHARTEXT) | newattr;

    n = cur_y_;

    if (startpos < first_ch_[n] || first_ch_[n] == _NO_CHANGE)
        first_ch_[n] = startpos;

    if (endpos > last_ch_[n])
        last_ch_[n] = endpos;

    sync(this);

    return OK;
}

int Window::MvChgat(int y, int x, int n, attr_t attr, short color,
                    const void *opts)
{

    if (Move(y, x) == ERR)
        return ERR;

    return Chgat(n, attr, color, opts);
}

int Window::UnderEnd()
{

    return AttrOff(A_UNDERLINE);
}

int Window::UnderScore()
{

    return AttrOn(A_UNDERLINE);
}

int Screen::AttrOff(chtype attrs)
{

    return StdScr().AttrOff(attrs);
}

int Screen::AttrOn(chtype attrs)
{

    return StdScr().AttrOn(attrs);
}

int Screen::AttrSet(chtype attrs)
{

    return StdScr().AttrSet(attrs);
}

int Screen::StandEnd()
{

    return StdScr().AttrSet(A_NORMAL);
}

int Screen::StandOut()
{

    return StdScr().AttrSet(A_STANDOUT);
}

int Screen::ColorSet(short color_pair, void *opts)
{

    return StdScr().ColorSet(color_pair, opts);
}

int Screen::AttrGet(attr_t *attrs, short *color_pair, void *opts)
{

    return StdScr().AttrGet(attrs, color_pair, opts);
}

int Screen::AttrOff(attr_t attrs, void *opts)
{
    (void) opts;


    return StdScr().AttrOff(attrs);
}

int Screen::AttrOn(attr_t attrs, void *opts)
{
    (void) opts;


    return StdScr().AttrOn(attrs);
}

int Screen::AttrSet(attr_t attrs, short color_pair, void *opts)
{

    return StdScr().AttrSet(attrs, color_pair, opts);
}

int Screen::Chgat(int n, attr_t attr, short color, const void *opts)
{

    return StdScr().Chgat(n, attr, color, opts);
}

int Screen::MvChgat(int y, int x, int n, attr_t attr, short color,
                    const void *opts)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().Chgat(n, attr, color, opts);
}

int Screen::UnderEnd()
{

    return StdScr().AttrOff(A_UNDERLINE);
}

int Screen::UnderScore()
{

    return StdScr().AttrOn(A_UNDERLINE);
}

}}}//qor::ui::qurses
