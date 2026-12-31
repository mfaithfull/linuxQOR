// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/keys.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_KEYS
#define QOR_PP_H_FRAMEWORK_UI_QURSES_KEYS

#include "src/framework/ui/qurses/chtype.h"

namespace qor { namespace ui { namespace qurses {

inline constexpr int KEY_CODE_YES  = 0x100;
inline constexpr int KEY_BREAK     = 0x101;
inline constexpr int KEY_DOWN      = 0x102;
inline constexpr int KEY_UP        = 0x103;
inline constexpr int KEY_LEFT      = 0x104;
inline constexpr int KEY_RIGHT     = 0x105;
inline constexpr int KEY_HOME      = 0x106;
inline constexpr int KEY_BACKSPACE = 0x107;
inline constexpr int KEY_F0        = 0x108;

inline constexpr int KEY_DL        = 0x148;
inline constexpr int KEY_IL        = 0x149;
inline constexpr int KEY_DC        = 0x14a;
inline constexpr int KEY_IC        = 0x14b;
inline constexpr int KEY_EIC       = 0x14c;
inline constexpr int KEY_CLEAR     = 0x14d;
inline constexpr int KEY_EOS       = 0x14e;
inline constexpr int KEY_EOL       = 0x14f;
inline constexpr int KEY_SF        = 0x150;
inline constexpr int KEY_SR        = 0x151;
inline constexpr int KEY_NPAGE     = 0x152;
inline constexpr int KEY_PPAGE     = 0x153;
inline constexpr int KEY_STAB      = 0x154;
inline constexpr int KEY_CTAB      = 0x155;
inline constexpr int KEY_CATAB     = 0x156;
inline constexpr int KEY_ENTER     = 0x157;
inline constexpr int KEY_SRESET    = 0x158;
inline constexpr int KEY_RESET     = 0x159;
inline constexpr int KEY_PRINT     = 0x15a;
inline constexpr int KEY_LL        = 0x15b;
inline constexpr int KEY_ABORT     = 0x15c;
inline constexpr int KEY_SHELP     = 0x15d;
inline constexpr int KEY_LHELP     = 0x15e;
inline constexpr int KEY_BTAB      = 0x15f;
inline constexpr int KEY_BEG       = 0x160;
inline constexpr int KEY_CANCEL    = 0x161;
inline constexpr int KEY_CLOSE     = 0x162;
inline constexpr int KEY_COMMAND   = 0x163;
inline constexpr int KEY_COPY      = 0x164;
inline constexpr int KEY_CREATE    = 0x165;
inline constexpr int KEY_END       = 0x166;
inline constexpr int KEY_EXIT      = 0x167;
inline constexpr int KEY_FIND      = 0x168;
inline constexpr int KEY_HELP      = 0x169;
inline constexpr int KEY_MARK      = 0x16a;
inline constexpr int KEY_MESSAGE   = 0x16b;
inline constexpr int KEY_MOVE      = 0x16c;
inline constexpr int KEY_NEXT      = 0x16d;
inline constexpr int KEY_OPEN      = 0x16e;
inline constexpr int KEY_OPTIONS   = 0x16f;
inline constexpr int KEY_PREVIOUS  = 0x170;
inline constexpr int KEY_REDO      = 0x171;
inline constexpr int KEY_REFERENCE = 0x172;
inline constexpr int KEY_REFRESH   = 0x173;
inline constexpr int KEY_REPLACE   = 0x174;
inline constexpr int KEY_RESTART   = 0x175;
inline constexpr int KEY_RESUME    = 0x176;
inline constexpr int KEY_SAVE      = 0x177;
inline constexpr int KEY_SBEG      = 0x178;
inline constexpr int KEY_SCANCEL   = 0x179;
inline constexpr int KEY_SCOMMAND  = 0x17a;
inline constexpr int KEY_SCOPY     = 0x17b;
inline constexpr int KEY_SCREATE   = 0x17c;
inline constexpr int KEY_SDC       = 0x17d;
inline constexpr int KEY_SDL       = 0x17e;
inline constexpr int KEY_SELECT    = 0x17f;
inline constexpr int KEY_SEND      = 0x180;
inline constexpr int KEY_SEOL      = 0x181;
inline constexpr int KEY_SEXIT     = 0x182;
inline constexpr int KEY_SFIND     = 0x183;
inline constexpr int KEY_SHOME     = 0x184;
inline constexpr int KEY_SIC       = 0x185;

inline constexpr int KEY_SLEFT     = 0x187;
inline constexpr int KEY_SMESSAGE  = 0x188;
inline constexpr int KEY_SMOVE     = 0x189;
inline constexpr int KEY_SNEXT     = 0x18a;
inline constexpr int KEY_SOPTIONS  = 0x18b;
inline constexpr int KEY_SPREVIOUS = 0x18c;
inline constexpr int KEY_SPRINT    = 0x18d;
inline constexpr int KEY_SREDO     = 0x18e;
inline constexpr int KEY_SREPLACE  = 0x18f;
inline constexpr int KEY_SRIGHT    = 0x190;
inline constexpr int KEY_SRSUME    = 0x191;
inline constexpr int KEY_SSAVE     = 0x192;
inline constexpr int KEY_SSUSPEND  = 0x193;
inline constexpr int KEY_SUNDO     = 0x194;
inline constexpr int KEY_SUSPEND   = 0x195;
inline constexpr int KEY_UNDO      = 0x196;

inline constexpr int ALT_0         = 0x197;
inline constexpr int ALT_1         = 0x198;
inline constexpr int ALT_2         = 0x199;
inline constexpr int ALT_3         = 0x19a;
inline constexpr int ALT_4         = 0x19b;
inline constexpr int ALT_5         = 0x19c;
inline constexpr int ALT_6         = 0x19d;
inline constexpr int ALT_7         = 0x19e;
inline constexpr int ALT_8         = 0x19f;
inline constexpr int ALT_9         = 0x1a0;
inline constexpr int ALT_A         = 0x1a1;
inline constexpr int ALT_B         = 0x1a2;
inline constexpr int ALT_C         = 0x1a3;
inline constexpr int ALT_D         = 0x1a4;
inline constexpr int ALT_E         = 0x1a5;
inline constexpr int ALT_F         = 0x1a6;
inline constexpr int ALT_G         = 0x1a7;
inline constexpr int ALT_H         = 0x1a8;
inline constexpr int ALT_I         = 0x1a9;
inline constexpr int ALT_J         = 0x1aa;
inline constexpr int ALT_K         = 0x1ab;
inline constexpr int ALT_L         = 0x1ac;
inline constexpr int ALT_M         = 0x1ad;
inline constexpr int ALT_N         = 0x1ae;
inline constexpr int ALT_O         = 0x1af;
inline constexpr int ALT_P         = 0x1b0;
inline constexpr int ALT_Q         = 0x1b1;
inline constexpr int ALT_R         = 0x1b2;
inline constexpr int ALT_S         = 0x1b3;
inline constexpr int ALT_T         = 0x1b4;
inline constexpr int ALT_U         = 0x1b5;
inline constexpr int ALT_V         = 0x1b6;
inline constexpr int ALT_W         = 0x1b7;
inline constexpr int ALT_X         = 0x1b8;
inline constexpr int ALT_Y         = 0x1b9;
inline constexpr int ALT_Z         = 0x1ba;

inline constexpr int CTL_LEFT      = 0x1bb;
inline constexpr int CTL_RIGHT     = 0x1bc;
inline constexpr int CTL_PGUP      = 0x1bd;
inline constexpr int CTL_PGDN      = 0x1be;
inline constexpr int CTL_HOME      = 0x1bf;
inline constexpr int CTL_END       = 0x1c0;

inline constexpr int KEY_A1        = 0x1c1;
inline constexpr int KEY_A2        = 0x1c2;
inline constexpr int KEY_A3        = 0x1c3;
inline constexpr int KEY_B1        = 0x1c4;
inline constexpr int KEY_B2        = 0x1c5;
inline constexpr int KEY_B3        = 0x1c6;
inline constexpr int KEY_C1        = 0x1c7;
inline constexpr int KEY_C2        = 0x1c8;
inline constexpr int KEY_C3        = 0x1c9;

inline constexpr int PADSLASH      = 0x1ca;
inline constexpr int PADENTER      = 0x1cb;
inline constexpr int CTL_PADENTER  = 0x1cc;
inline constexpr int ALT_PADENTER  = 0x1cd;
inline constexpr int PADSTOP       = 0x1ce;
inline constexpr int PADSTAR       = 0x1cf;
inline constexpr int PADMINUS      = 0x1d0;
inline constexpr int PADPLUS       = 0x1d1;
inline constexpr int CTL_PADSTOP   = 0x1d2;
inline constexpr int CTL_PADCENTER = 0x1d3;
inline constexpr int CTL_PADPLUS   = 0x1d4;
inline constexpr int CTL_PADMINUS  = 0x1d5;
inline constexpr int CTL_PADSLASH  = 0x1d6;
inline constexpr int CTL_PADSTAR   = 0x1d7;
inline constexpr int ALT_PADPLUS   = 0x1d8;
inline constexpr int ALT_PADMINUS  = 0x1d9;
inline constexpr int ALT_PADSLASH  = 0x1da;
inline constexpr int ALT_PADSTAR   = 0x1db;
inline constexpr int ALT_PADSTOP   = 0x1dc;
inline constexpr int CTL_INS       = 0x1dd;
inline constexpr int ALT_DEL       = 0x1de;
inline constexpr int ALT_INS       = 0x1df;
inline constexpr int CTL_UP        = 0x1e0;
inline constexpr int CTL_DOWN      = 0x1e1;
inline constexpr int CTL_TAB       = 0x1e2;
inline constexpr int ALT_TAB       = 0x1e3;
inline constexpr int ALT_MINUS     = 0x1e4;
inline constexpr int ALT_EQUAL     = 0x1e5;
inline constexpr int ALT_HOME      = 0x1e6;
inline constexpr int ALT_PGUP      = 0x1e7;
inline constexpr int ALT_PGDN      = 0x1e8;
inline constexpr int ALT_END       = 0x1e9;
inline constexpr int ALT_UP        = 0x1ea;
inline constexpr int ALT_DOWN      = 0x1eb;
inline constexpr int ALT_RIGHT     = 0x1ec;
inline constexpr int ALT_LEFT      = 0x1ed;
inline constexpr int ALT_ENTER     = 0x1ee;
inline constexpr int ALT_ESC       = 0x1ef;
inline constexpr int ALT_BQUOTE    = 0x1f0;
inline constexpr int ALT_LBRACKET  = 0x1f1;
inline constexpr int ALT_RBRACKET  = 0x1f2;
inline constexpr int ALT_SEMICOLON = 0x1f3;
inline constexpr int ALT_FQUOTE    = 0x1f4;
inline constexpr int ALT_COMMA     = 0x1f5;
inline constexpr int ALT_STOP      = 0x1f6;
inline constexpr int ALT_FSLASH    = 0x1f7;
inline constexpr int ALT_BKSP      = 0x1f8;
inline constexpr int CTL_BKSP      = 0x1f9;
inline constexpr int PAD0          = 0x1fa;

inline constexpr int CTL_PAD0      = 0x1fb;
inline constexpr int CTL_PAD1      = 0x1fc;
inline constexpr int CTL_PAD2      = 0x1fd;
inline constexpr int CTL_PAD3      = 0x1fe;
inline constexpr int CTL_PAD4      = 0x1ff;
inline constexpr int CTL_PAD5      = 0x200;
inline constexpr int CTL_PAD6      = 0x201;
inline constexpr int CTL_PAD7      = 0x202;
inline constexpr int CTL_PAD8      = 0x203;
inline constexpr int CTL_PAD9      = 0x204;

inline constexpr int ALT_PAD0      = 0x205;
inline constexpr int ALT_PAD1      = 0x206;
inline constexpr int ALT_PAD2      = 0x207;
inline constexpr int ALT_PAD3      = 0x208;
inline constexpr int ALT_PAD4      = 0x209;
inline constexpr int ALT_PAD5      = 0x20a;
inline constexpr int ALT_PAD6      = 0x20b;
inline constexpr int ALT_PAD7      = 0x20c;
inline constexpr int ALT_PAD8      = 0x20d;
inline constexpr int ALT_PAD9      = 0x20e;

inline constexpr int CTL_DEL       = 0x20f;
inline constexpr int ALT_BSLASH    = 0x210;
inline constexpr int CTL_ENTER     = 0x211;

inline constexpr int SHF_PADENTER  = 0x212;
inline constexpr int SHF_PADSLASH  = 0x213;
inline constexpr int SHF_PADSTAR   = 0x214;
inline constexpr int SHF_PADPLUS   = 0x215;
inline constexpr int SHF_PADMINUS  = 0x216;
inline constexpr int SHF_UP        = 0x217;
inline constexpr int SHF_DOWN      = 0x218;
inline constexpr int SHF_IC        = 0x219;
inline constexpr int SHF_DC        = 0x21a;

inline constexpr int KEY_MOUSE     = 0x21b;
inline constexpr int KEY_SHIFT_L   = 0x21c;
inline constexpr int KEY_SHIFT_R   = 0x21d;
inline constexpr int KEY_CONTROL_L = 0x21e;
inline constexpr int KEY_CONTROL_R = 0x21f;
inline constexpr int KEY_ALT_L     = 0x220;
inline constexpr int KEY_ALT_R     = 0x221;
inline constexpr int KEY_RESIZE    = 0x222;
inline constexpr int KEY_SUP       = 0x223;
inline constexpr int KEY_SDOWN     = 0x224;

inline constexpr int KEY_MIN = KEY_BREAK;
inline constexpr int KEY_MAX = KEY_SDOWN;

inline constexpr int KEY_F(int n) { return KEY_F0 + n; }

inline constexpr int PDC_KEY_MODIFIER_SHIFT   = 1;
inline constexpr int PDC_KEY_MODIFIER_CONTROL = 2;
inline constexpr int PDC_KEY_MODIFIER_ALT     = 4;
inline constexpr int PDC_KEY_MODIFIER_NUMLOCK = 8;

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_KEYS
