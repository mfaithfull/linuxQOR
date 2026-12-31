// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/acs.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_ACS
#define QOR_PP_H_FRAMEWORK_UI_QURSES_ACS

#include "src/framework/ui/qurses/chtype.h"

namespace qor { namespace ui { namespace qurses {

inline constexpr chtype Acs(chtype w) {
    return static_cast<chtype>(w) | A_ALTCHARSET;
}

inline constexpr chtype ACS_ULCORNER  = Acs('l');
inline constexpr chtype ACS_LLCORNER  = Acs('m');
inline constexpr chtype ACS_URCORNER  = Acs('k');
inline constexpr chtype ACS_LRCORNER  = Acs('j');
inline constexpr chtype ACS_RTEE      = Acs('u');
inline constexpr chtype ACS_LTEE      = Acs('t');
inline constexpr chtype ACS_BTEE      = Acs('v');
inline constexpr chtype ACS_TTEE      = Acs('w');
inline constexpr chtype ACS_HLINE     = Acs('q');
inline constexpr chtype ACS_VLINE     = Acs('x');
inline constexpr chtype ACS_PLUS      = Acs('n');

inline constexpr chtype ACS_S1        = Acs('o');
inline constexpr chtype ACS_S9        = Acs('s');
inline constexpr chtype ACS_DIAMOND   = Acs('`');
inline constexpr chtype ACS_CKBOARD   = Acs('a');
inline constexpr chtype ACS_DEGREE    = Acs('f');
inline constexpr chtype ACS_PLMINUS   = Acs('g');
inline constexpr chtype ACS_BULLET    = Acs('~');

inline constexpr chtype ACS_LARROW    = Acs(',');
inline constexpr chtype ACS_RARROW    = Acs('+');
inline constexpr chtype ACS_DARROW    = Acs('.');
inline constexpr chtype ACS_UARROW    = Acs('-');
inline constexpr chtype ACS_BOARD     = Acs('h');
inline constexpr chtype ACS_LANTERN   = Acs('i');
inline constexpr chtype ACS_BLOCK     = Acs('0');

inline constexpr chtype ACS_S3        = Acs('p');
inline constexpr chtype ACS_S7        = Acs('r');
inline constexpr chtype ACS_LEQUAL    = Acs('y');
inline constexpr chtype ACS_GEQUAL    = Acs('z');
inline constexpr chtype ACS_PI        = Acs('{');
inline constexpr chtype ACS_NEQUAL    = Acs('|');
inline constexpr chtype ACS_STERLING  = Acs('}');

inline constexpr chtype ACS_BSSB      = ACS_ULCORNER;
inline constexpr chtype ACS_SSBB      = ACS_LLCORNER;
inline constexpr chtype ACS_BBSS      = ACS_URCORNER;
inline constexpr chtype ACS_SBBS      = ACS_LRCORNER;
inline constexpr chtype ACS_SBSS      = ACS_RTEE;
inline constexpr chtype ACS_SSSB      = ACS_LTEE;
inline constexpr chtype ACS_SSBS      = ACS_BTEE;
inline constexpr chtype ACS_BSSS      = ACS_TTEE;
inline constexpr chtype ACS_BSBS      = ACS_HLINE;
inline constexpr chtype ACS_SBSB      = ACS_VLINE;
inline constexpr chtype ACS_SSSS      = ACS_PLUS;

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_ACS
