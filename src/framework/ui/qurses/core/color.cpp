// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/color.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/color.c converted (§3.2).
 *
 * Screen owns the color-pair management; COLORS/COLOR_PAIRS were the public
 * globals (curses.h:399-400) defined here — Phase 6 step 5 moved them to the
 * private Screen members colors_/color_pairs_ (the backends write them via
 * the Screen friendship). The color.c statics (default_colors/first_col/
 * allocnum) are private Screen members; _normalize/_init_pair_core/
 * _find_oldest are private Screen methods.
 */

#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/chtype.h"

#include <stdlib.h>
#include <string.h>

namespace qor { namespace ui { namespace qurses {

/* COLORS / COLOR_PAIRS accessors (docs/CPP_PLAN6.md §6). */
int Screen::Colors() const
{
    return colors_;
}

int Screen::ColorPairs() const
{
    return color_pairs_;
}

void Screen::normalize(short* fg, short* bg)
{
    if (*fg == -1)
        *fg = static_cast<short>(orig_attr_ ? orig_fore_ : COLOR_WHITE);

    if (*bg == -1)
        *bg = static_cast<short>(orig_attr_ ? orig_back_ : COLOR_BLACK);
}

void Screen::init_pair_core(short pair, short fg, short bg)
{
    PDC_PAIR *p = pairs_.data() + pair;

    normalize(&fg, &bg);

    /* To allow the PDC_PRESERVE_SCREEN option to work, we only reset
       curscr if this call to init_pair() alters a color pair created by
       the user. */

    if (p->set)
    {
        if (p->f != fg || p->b != bg)
            curscr_->clear_ = true;
    }

    p->f = fg;
    p->b = bg;
    p->count = allocnum++;
    p->set = true;
}

int Screen::find_oldest()
{
    int i, lowind = 0, lowval = 0;
    PDC_PAIR *p = pairs_.data();

    for (i = 1; i < PDC_COLOR_PAIRS; i++)
    {
        if (!p[i].set)
            return i;

        if (!lowval || (p[i].count < lowval))
        {
            lowind = i;
            lowval = p[i].count;
        }
    }

    return lowind;
}

int Screen::StartColor()
{

    if (!started_ || mono_)
        return ERR;

    color_started_ = true;

    platform().set_blink(false);   /* Also sets COLORS */

    if (!default_colors && orig_attr_ && getenv("PDC_ORIGINAL_COLORS"))
        default_colors = true;

    init_atrtab();

    return OK;
}

int Screen::InitPair(short pair, short fg, short bg)
{

    if (!started_ || !color_started_ || pair < 1 || pair >= color_pairs_ ||
        fg < first_col || fg >= colors_ || bg < first_col || bg >= colors_)
        return ERR;

    init_pair_core(pair, fg, bg);

    return OK;
}

bool Screen::HasColors()
{

    return started_ ? !mono_ : false;
}

int Screen::InitColor(short color, short red, short green, short blue)
{

    if (!started_ || color < 0 || color >= colors_ || !platform().can_change_color() ||
        red < -1 || red > 1000 || green < -1 || green > 1000 ||
        blue < -1 || blue > 1000)
        return ERR;

    dirty_ = true;

    return platform().init_color(color, red, green, blue);
}

int Screen::ColorContent(short color, short *red, short *green, short *blue)
{

    if (color < 0 || color >= colors_ || !red || !green || !blue)
        return ERR;

    if (platform().can_change_color())
        return platform().color_content(color, red, green, blue);
    else
    {
        /* Simulated values for platforms that don't support palette
           changing */

        short maxval = (color & 8) ? 1000 : 680;

        *red = static_cast<short>((color & COLOR_RED) ? maxval : 0);
        *green = static_cast<short>((color & COLOR_GREEN) ? maxval : 0);
        *blue = static_cast<short>((color & COLOR_BLUE) ? maxval : 0);

        return OK;
    }
}

bool Screen::CanChangeColor()
{

    return platform().can_change_color();
}

int Screen::PairContent(short pair, short *fg, short *bg)
{

    if (pair < 0 || pair >= color_pairs_ || !fg || !bg)
        return ERR;

    *fg = pairs_[pair].f;
    *bg = pairs_[pair].b;

    return OK;
}

int Screen::AssumeDefaultColors(int f, int b)
{

    if (f < -1 || f >= colors_ || b < -1 || b >= colors_)
        return ERR;

    if (color_started_)
        init_pair_core(0, static_cast<short>(f), static_cast<short>(b));

    return OK;
}

int Screen::UseDefaultColors()
{

    default_colors = true;
    first_col = -1;

    return AssumeDefaultColors(-1, -1);
}

void Screen::init_atrtab()
{
    PDC_PAIR *p = pairs_.data();
    short i, fg, bg;

    if (color_started_ && !default_colors)
    {
        fg = COLOR_WHITE;
        bg = COLOR_BLACK;
    }
    else
        fg = bg = -1;

    normalize(&fg, &bg);

    for (i = 0; i < PDC_COLOR_PAIRS; i++)
    {
        p[i].f = fg;
        p[i].b = bg;
        p[i].set = false;
    }
}

int Screen::FreePair(int pair)
{
    if (pair < 1 || pair >= PDC_COLOR_PAIRS || !(pairs_[pair].set))
        return ERR;

    pairs_[pair].set = false;
    return OK;
}

int Screen::FindPair(int fg, int bg)
{
    int i;
    PDC_PAIR *p = pairs_.data();

    for (i = 0; i < PDC_COLOR_PAIRS; i++)
        if (p[i].set && p[i].f == fg && p[i].b == bg)
            return i;

    return -1;
}

int Screen::AllocPair(int fg, int bg)
{
    int i = FindPair(fg, bg);

    if (-1 == i)
    {
        i = find_oldest();

        if (ERR == InitPair(static_cast<short>(i),
                             static_cast<short>(fg),
                             static_cast<short>(bg)))
            return -1;
    }

    return i;
}

}}}//qor::ui::qurses


