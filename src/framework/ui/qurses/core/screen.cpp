// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/screen.md

#include "src/configuration/configuration.h"

#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/chtype.h"
#include "src/qor/flyers/error/error.h"


static_assert(sizeof(qor::ui::qurses::chtype) == sizeof(::chtype),
    "chtype size mismatch: C and C++ layouts disagree");

namespace qor { namespace ui { namespace qurses {

/* Screen::InitScr()/EndWin() live in qurses/core/initscr.cpp (step 6:
 * initscr.c converted — the lifecycle methods and the C-linkage globals
 * they maintain share one TU). */

Screen& Screen::Get()
{
    static Screen instance;
    return instance;
}

int Screen::Lines() const
{
    return lines_;
}

int Screen::Cols() const
{
    return cols_;
}

bool Screen::alive() const
{
    return alive_;
}

Window& Screen::StdScr()
{
    return stdscr_ ? *stdscr_ : stdscr_win_;
}

Window& Screen::CursCr()
{
    return curscr_ ? *curscr_ : curscr_win_;
}

void Screen::SetPlatform(Platform& platform)
{
    platform_ = &platform;
}

Platform& Screen::platform()
{
    return *platform_;
}

Platform& Screen::ensure_platform()
{
    if (platform_ == nullptr)
        throw qor::Serious("qurses: platform not injected before use");
    return *platform_;
}

/* Step 7c (§6): the SCREEN sp_ struct is dissolved into direct Screen
 * members; every accessor below reads the member (or started_), never sp_.
 * screen_started() is folded into alive(). */

attr_t Screen::screen_attrs() const
{
    return term_attrs_;
}

void Screen::set_screen_attrs(attr_t attrs)
{
    term_attrs_ = attrs;
}

int Screen::screen_lines() const
{
    return lines_;
}

int Screen::screen_cols() const
{
    return cols_;
}

int Screen::cursor_row() const
{
    return curs_row_;
}

int Screen::cursor_col() const
{
    return curs_col_;
}

void Screen::set_cursor_row(int row)
{
    curs_row_ = row;
}

void Screen::set_cursor_col(int col)
{
    curs_col_ = col;
}

int Screen::cursor_visibility() const
{
    return visibility_;
}

int Screen::CursorVisibility() const
{
    return cursor_visibility();
}

void Screen::set_cursor_visibility(int vis)
{
    visibility_ = vis;
}

int Screen::orig_cursor() const
{
    return orig_cursor_;
}

void Screen::set_orig_cursor(int cursor)
{
    orig_cursor_ = cursor;
}

short Screen::orig_fore() const
{
    return orig_fore_;
}

void Screen::set_orig_fore(short fore)
{
    orig_fore_ = fore;
}

short Screen::orig_back() const
{
    return orig_back_;
}

void Screen::set_orig_back(short back)
{
    orig_back_ = back;
}

bool Screen::orig_attr() const
{
    return orig_attr_;
}

void Screen::set_orig_attr(bool attr)
{
    orig_attr_ = attr;
}

int Screen::mouse_wait() const
{
    return mouse_wait_;
}

void Screen::set_mouse_wait(int ms)
{
    mouse_wait_ = ms;
}

bool Screen::audible() const
{
    return audible_;
}

void Screen::set_audible(bool aud)
{
    audible_ = aud;
}

int Screen::restore_mode() const
{
    return restore_;
}

void Screen::set_restore_mode(int mode)
{
    restore_ = mode;
}

bool Screen::preserve_mode() const
{
    return preserve_;
}

void Screen::set_preserve_mode(bool preserve)
{
    preserve_ = preserve;
}

bool Screen::mono() const
{
    return mono_;
}

void Screen::set_mono(bool mono)
{
    mono_ = mono;
}

bool Screen::key_code() const
{
    return key_code_;
}

void Screen::set_key_code(bool code)
{
    key_code_ = code;
}

unsigned long Screen::key_modifiers() const
{
    return key_modifiers_;
}

void Screen::set_key_modifiers(unsigned long mods)
{
    key_modifiers_ = mods;
}

const MOUSE_STATUS& Screen::mouse_status() const
{
    return mouse_status_;
}

void Screen::set_mouse_status(const MOUSE_STATUS& status)
{
    mouse_status_ = status;
}

bool Screen::return_key_modifiers() const
{
    return return_key_modifiers_;
}

void Screen::set_return_key_modifiers(bool ret)
{
    return_key_modifiers_ = ret;
}

bool Screen::resized() const
{
    return resized_;
}

void Screen::set_resized(bool resized)
{
    resized_ = resized;
}

mmask_t Screen::trap_mbe() const
{
    return trap_mbe_;
}

void Screen::set_trap_mbe(mmask_t trap)
{
    trap_mbe_ = trap;
}

bool Screen::color_started() const
{
    return color_started_;
}

void Screen::set_color_started(bool started)
{
    color_started_ = started;
}

short Screen::line_color() const
{
    return line_color_;
}

void Screen::set_line_color(short color)
{
    line_color_ = color;
}

void Screen::set_colors(int colors)
{
    colors_ = colors;
}

FILE* Screen::dbfp() const
{
    return db_fp_;
}

Window* Screen::lastscr() const
{
    return last_scr_;
}

}}}//qor::ui::qurses
