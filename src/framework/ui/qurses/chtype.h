// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/chtype.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_CHTYPE
#define QOR_PP_H_FRAMEWORK_UI_QURSES_CHTYPE

#include <cstdint>

namespace qor { namespace ui { namespace qurses {

using chtype = std::uint32_t;
using attr_t = std::uint32_t;

inline constexpr chtype A_NORMAL     = 0x00000000u;
inline constexpr chtype A_ALTCHARSET = 0x00010000u;
inline constexpr chtype A_RIGHT      = 0x00020000u;
inline constexpr chtype A_LEFT       = 0x00040000u;
inline constexpr chtype A_ITALIC     = 0x00080000u;
inline constexpr chtype A_UNDERLINE  = 0x00100000u;
inline constexpr chtype A_REVERSE    = 0x00200000u;
inline constexpr chtype A_BLINK      = 0x00400000u;
inline constexpr chtype A_BOLD       = 0x00800000u;
inline constexpr chtype A_ATTRIBUTES = 0xffff0000u;
inline constexpr chtype A_CHARTEXT   = 0x0000ffffu;
inline constexpr chtype A_COLOR      = 0xff000000u;
inline constexpr int     COLOR_SHIFT = 24;
inline constexpr chtype A_STANDOUT   = A_REVERSE | A_BOLD;

constexpr chtype COLOR_PAIR(int p) { return static_cast<chtype>(p) << COLOR_SHIFT; }

/* Pair-number extraction (docs/CPP_PLAN6.md §1.2 D6): the inverse of
 * COLOR_PAIR. curses.h's PAIR_NUMBER macro is undefined by callers that need
 * the qualified form; the value is identical either way. */
constexpr int PAIR_NUMBER(chtype n) { return static_cast<int>((n & A_COLOR) >> COLOR_SHIFT); }

inline constexpr int ERR = -1;
inline constexpr int OK  = 0;

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_CHTYPE
