// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/internal.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_INTERNAL
#define QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_INTERNAL

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/chtype.h"
#include <stdio.h>
#include <stdarg.h>

/* Forward declaration for the PDC_* hook signatures that still use WINDOW*.
 * The _win struct is dissolved (step 7); this is a forward-decl only. */
struct _win;
typedef struct _win WINDOW;

/* Global-namespace typedefs for the PDC_* hook signatures and backend code
 * that still use chtype/cchar_t/attr_t as bare names. The qor::ui::qurses:: versions
 * are in chtype.h; these aliases let the C-facing declarations compile. */
typedef qor::ui::qurses::chtype chtype;
typedef qor::ui::qurses::chtype cchar_t;
typedef qor::ui::qurses::chtype attr_t;
typedef unsigned int mmask_t;

/* Step 8 (docs/CPP_PLAN6.md): types and macros that were in legacy_structs.h
 * and are still referenced by core and backend code. These live here until
 * the typed cutover (deferred per §18 item 12 for mouse; step 10 for the
 * PDC_* platform hooks). */

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

/* Mouse status (C type, kept per §18 item 12 — typed cutover deferred). */
typedef struct
{
    int x;
    int y;
    short button[3];
    int changes;
} MOUSE_STATUS;

/* Mouse event (C type). */
typedef struct
{
    short id;
    int x, y, z;
    unsigned int bstate;
} MEVENT;

/* Color pair (C type; qor::ui::qurses::ColorPair is the C++ equivalent in internal.h). */
typedef struct
{
    short f;
    short b;
    int   count;
    bool  set;
} PDC_PAIR;

/* Version info (C type; qor::ui::qurses::Version is the C++ equivalent in version.h). */
typedef struct
{
    short flags;
    short build;
    unsigned char major;
    unsigned char minor;
    unsigned char csize;
    unsigned char bsize;
} PDC_VERSION;

/* Window flags (macros; qor::ui::qurses::WindowFlag is the C++ enum). */
#define _SUBWIN    0x01
#define _PAD       0x10
#define _SUBPAD    0x20

/* No-change / char codes (macros; qurses has constexpr equivalents). */
#define _NO_CHANGE (-1)
#define _ECHAR     0x08
#define _DWCHAR    0x17
#define _DLCHAR    0x15

/* min/max: the legacy macros are gone — they collide with libstdc++'s
 * global min/max declarations in <bits/stl_algobase.h> on GCC (the X11
 * build). Callers use the qor::ui::qurses:: QMax/QMin constexpr equivalents below. */

#define DIVROUND(num, divisor) (((num) + ((divisor) >> 1)) / (divisor))

#define PDC_CLICK_PERIOD 150
#define PDC_COLOR_PAIRS  256
#define PDC_MAXCOL       768
#define _INBUFSIZ        512
#define NUNGETCH         256



/* Key modifier flags (macros; keys.h has constexpr equivalents). */
#define PDC_KEY_MODIFIER_SHIFT   1
#define PDC_KEY_MODIFIER_CONTROL 2
#define PDC_KEY_MODIFIER_ALT     4
#define PDC_KEY_MODIFIER_NUMLOCK 8

/* ACS constants (macros; acs.h has constexpr equivalents). */
#define PDC_ACS(w) ((chtype)w | 0x00010000)
#define ACS_ULCORNER  PDC_ACS('l')
#define ACS_LLCORNER  PDC_ACS('m')
#define ACS_URCORNER  PDC_ACS('k')
#define ACS_LRCORNER  PDC_ACS('j')
#define ACS_RTEE      PDC_ACS('u')
#define ACS_LTEE      PDC_ACS('t')
#define ACS_BTEE      PDC_ACS('v')
#define ACS_TTEE      PDC_ACS('w')
#define ACS_HLINE     PDC_ACS('q')
#define ACS_VLINE     PDC_ACS('x')
#define ACS_PLUS      PDC_ACS('n')
#define ACS_S1        PDC_ACS('o')
#define ACS_S9        PDC_ACS('s')
#define ACS_DIAMOND   PDC_ACS('`')
#define ACS_CKBOARD   PDC_ACS('a')
#define ACS_DEGREE    PDC_ACS('f')
#define ACS_PLMINUS   PDC_ACS('g')
#define ACS_BULLET    PDC_ACS('~')
#define ACS_LARROW    PDC_ACS(',')
#define ACS_RARROW    PDC_ACS('+')
#define ACS_DARROW    PDC_ACS('.')
#define ACS_UARROW    PDC_ACS('-')
#define ACS_BOARD     PDC_ACS('h')
#define ACS_LANTERN   PDC_ACS('i')
#define ACS_BLOCK     PDC_ACS('0')
#define ACS_S3        PDC_ACS('p')
#define ACS_S7        PDC_ACS('r')
#define ACS_LEQUAL    PDC_ACS('y')
#define ACS_GEQUAL    PDC_ACS('z')
#define ACS_PI        PDC_ACS('{')
#define ACS_NEQUAL    PDC_ACS('|')
#define ACS_STERLING  PDC_ACS('}')
#define ACS_BSSB      ACS_ULCORNER
#define ACS_SSBB      ACS_LLCORNER
#define ACS_BBSS      ACS_URCORNER
#define ACS_SBBS      ACS_LRCORNER
#define ACS_SBSS      ACS_RTEE
#define ACS_SSSB      ACS_LTEE
#define ACS_SSBS      ACS_BTEE
#define ACS_BSSS      ACS_TTEE
#define ACS_BSBS      ACS_HLINE
#define ACS_SBSB      ACS_VLINE
#define ACS_SSSS      ACS_PLUS

/* Mouse event codes (macros; mouse.h has constexpr equivalents). */
#define BUTTON_RELEASED         0x0000
#define BUTTON_PRESSED          0x0001
#define BUTTON_CLICKED          0x0002
#define BUTTON_DOUBLE_CLICKED   0x0003
#define BUTTON_TRIPLE_CLICKED   0x0004
#define BUTTON_MOVED            0x0005
#define WHEEL_SCROLLED          0x0006
#define BUTTON_ACTION_MASK      0x0007
#define PDC_BUTTON_SHIFT        0x0008
#define PDC_BUTTON_CONTROL      0x0010
#define PDC_BUTTON_ALT          0x0020
#define BUTTON_MODIFIER_MASK    0x0038
#define PDC_MOUSE_MOVED         0x0008
#define PDC_MOUSE_POSITION      0x0010
#define PDC_MOUSE_WHEEL_UP      0x0020
#define PDC_MOUSE_WHEEL_DOWN    0x0040
#define PDC_MOUSE_WHEEL_LEFT    0x0080
#define PDC_MOUSE_WHEEL_RIGHT   0x0100
#define BUTTON_SHIFT   PDC_BUTTON_SHIFT
#define BUTTON_CONTROL PDC_BUTTON_CONTROL
#define BUTTON_ALT     PDC_BUTTON_ALT
#define MOUSE_X_POS             (Mouse_status.x)
#define MOUSE_Y_POS             (Mouse_status.y)
#define A_BUTTON_CHANGED        (Mouse_status.changes & 7)
#define MOUSE_MOVED             (Mouse_status.changes & PDC_MOUSE_MOVED)
#define MOUSE_POS_REPORT        (Mouse_status.changes & PDC_MOUSE_POSITION)
#define BUTTON_CHANGED(x)       (Mouse_status.changes & (1 << ((x) - 1)))
#define BUTTON_STATUS(x)        (Mouse_status.button[(x) - 1])
#define MOUSE_WHEEL_UP          (Mouse_status.changes & PDC_MOUSE_WHEEL_UP)
#define MOUSE_WHEEL_DOWN        (Mouse_status.changes & PDC_MOUSE_WHEEL_DOWN)
#define MOUSE_WHEEL_LEFT        (Mouse_status.changes & PDC_MOUSE_WHEEL_LEFT)
#define MOUSE_WHEEL_RIGHT       (Mouse_status.changes & PDC_MOUSE_WHEEL_RIGHT)
#define BUTTON1_RELEASED        0x00000001L
#define BUTTON1_PRESSED         0x00000002L
#define BUTTON1_CLICKED         0x00000004L
#define BUTTON1_DOUBLE_CLICKED  0x00000008L
#define BUTTON1_TRIPLE_CLICKED  0x00000010L
#define BUTTON1_MOVED           0x00000010L
#define BUTTON2_RELEASED        0x00000020L
#define BUTTON2_PRESSED         0x00000040L
#define BUTTON2_CLICKED         0x00000080L
#define BUTTON2_DOUBLE_CLICKED  0x00000100L
#define BUTTON2_TRIPLE_CLICKED  0x00000200L
#define BUTTON2_MOVED           0x00000200L
#define BUTTON3_RELEASED        0x00000400L
#define BUTTON3_PRESSED         0x00000800L
#define BUTTON3_CLICKED         0x00001000L
#define BUTTON3_DOUBLE_CLICKED  0x00002000L
#define BUTTON3_TRIPLE_CLICKED  0x00004000L
#define BUTTON3_MOVED           0x00004000L
#define BUTTON4_RELEASED        0x00008000L
#define BUTTON4_PRESSED         0x00010000L
#define BUTTON4_CLICKED         0x00020000L
#define BUTTON4_DOUBLE_CLICKED  0x00040000L
#define BUTTON4_TRIPLE_CLICKED  0x00080000L
#define BUTTON5_RELEASED        0x00100000L
#define BUTTON5_PRESSED         0x00200000L
#define BUTTON5_CLICKED         0x00400000L
#define BUTTON5_DOUBLE_CLICKED  0x00800000L
#define BUTTON5_TRIPLE_CLICKED  0x01000000L
#define MOUSE_WHEEL_SCROLL      0x02000000L
#define BUTTON_MODIFIER_SHIFT   0x04000000L
#define BUTTON_MODIFIER_CONTROL 0x08000000L
#define BUTTON_MODIFIER_ALT     0x10000000L
#define ALL_MOUSE_EVENTS        0x1fffffffL
#define REPORT_MOUSE_POSITION   0x20000000L

/* Key constants (macros; keys.h has constexpr equivalents). */
#define KEY_CODE_YES  0x100
#define KEY_BREAK     0x101
#define KEY_DOWN      0x102
#define KEY_UP        0x103
#define KEY_LEFT      0x104
#define KEY_RIGHT     0x105
#define KEY_HOME      0x106
#define KEY_BACKSPACE 0x107
#define KEY_F0        0x108
#define KEY_F(n)      (KEY_F0 + (n))
#define KEY_MIN       KEY_BREAK
#define KEY_MAX       KEY_SDOWN

/* Color constants (macros). */
#define COLOR_BLACK   0
#ifdef PDC_RGB
# define COLOR_RED    1
# define COLOR_GREEN  2
# define COLOR_BLUE   4
#else
# define COLOR_BLUE   1
# define COLOR_GREEN  2
# define COLOR_RED    4
#endif
#define COLOR_CYAN    (COLOR_BLUE | COLOR_GREEN)
#define COLOR_MAGENTA (COLOR_RED | COLOR_BLUE)
#define COLOR_YELLOW  (COLOR_RED | COLOR_GREEN)
#define COLOR_WHITE   7

/* ERR/OK as macros (chtype.h has constexpr equivalents in qurses namespace). */
#ifndef ERR
#define ERR (-1)
#endif
#ifndef OK
#define OK 0
#endif

/* Additional key constants used by backends (macros; keys.h has constexpr equivalents). */
#define KEY_DL        0x148
#define KEY_IL        0x149
#define KEY_DC        0x14a
#define KEY_IC        0x14b
#define KEY_EIC       0x14c
#define KEY_CLEAR     0x14d
#define KEY_EOS       0x14e
#define KEY_EOL       0x14f
#define KEY_SF        0x150
#define KEY_SR        0x151
#define KEY_NPAGE     0x152
#define KEY_PPAGE     0x153
#define KEY_STAB      0x154
#define KEY_CTAB      0x155
#define KEY_CATAB     0x156
#define KEY_ENTER     0x157
#define KEY_SRESET    0x158
#define KEY_RESET     0x159
#define KEY_PRINT     0x15a
#define KEY_LL        0x15b
#define KEY_ABORT     0x15c
#define KEY_SHELP     0x15d
#define KEY_LHELP     0x15e
#define KEY_BTAB      0x15f
#define KEY_BEG       0x160
#define KEY_CANCEL    0x161
#define KEY_CLOSE     0x162
#define KEY_COMMAND   0x163
#define KEY_COPY      0x164
#define KEY_CREATE    0x165
#define KEY_END       0x166
#define KEY_EXIT      0x167
#define KEY_FIND      0x168
#define KEY_HELP      0x169
#define KEY_MARK      0x16a
#define KEY_MESSAGE   0x16b
#define KEY_MOVE      0x16c
#define KEY_NEXT      0x16d
#define KEY_OPEN      0x16e
#define KEY_OPTIONS   0x16f
#define KEY_PREVIOUS  0x170
#define KEY_REDO      0x171
#define KEY_REFERENCE 0x172
#define KEY_REFRESH   0x173
#define KEY_REPLACE   0x174
#define KEY_RESTART   0x175
#define KEY_RESUME    0x176
#define KEY_SAVE      0x177
#define KEY_SBEG      0x178
#define KEY_SCANCEL   0x179
#define KEY_SCOMMAND  0x17a
#define KEY_SCOPY     0x17b
#define KEY_SCREATE   0x17c
#define KEY_SDC       0x17d
#define KEY_SDL       0x17e
#define KEY_SELECT    0x17f
#define KEY_SEND      0x180
#define KEY_SEOL      0x181
#define KEY_SEXIT     0x182
#define KEY_SFIND     0x183
#define KEY_SHOME     0x184
#define KEY_SIC       0x185
#define KEY_SLEFT     0x187
#define KEY_SMESSAGE  0x188
#define KEY_SMOVE     0x189
#define KEY_SNEXT     0x18a
#define KEY_SOPTIONS  0x18b
#define KEY_SPREVIOUS 0x18c
#define KEY_SPRINT    0x18d
#define KEY_SREDO     0x18e
#define KEY_SREPLACE  0x18f
#define KEY_SRIGHT    0x190
#define KEY_SRSUME    0x191
#define KEY_SSAVE     0x192
#define KEY_SSUSPEND  0x193
#define KEY_SUNDO     0x194
#define KEY_SUSPEND   0x195
#define KEY_UNDO      0x196
#define ALT_0         0x197
#define ALT_1         0x198
#define ALT_2         0x199
#define ALT_3         0x19a
#define ALT_4         0x19b
#define ALT_5         0x19c
#define ALT_6         0x19d
#define ALT_7         0x19e
#define ALT_8         0x19f
#define ALT_9         0x1a0
#define ALT_A         0x1a1
#define ALT_B         0x1a2
#define ALT_C         0x1a3
#define ALT_D         0x1a4
#define ALT_E         0x1a5
#define ALT_F         0x1a6
#define ALT_G         0x1a7
#define ALT_H         0x1a8
#define ALT_I         0x1a9
#define ALT_J         0x1aa
#define ALT_K         0x1ab
#define ALT_L         0x1ac
#define ALT_M         0x1ad
#define ALT_N         0x1ae
#define ALT_O         0x1af
#define ALT_P         0x1b0
#define ALT_Q         0x1b1
#define ALT_R         0x1b2
#define ALT_S         0x1b3
#define ALT_T         0x1b4
#define ALT_U         0x1b5
#define ALT_V         0x1b6
#define ALT_W         0x1b7
#define ALT_X         0x1b8
#define ALT_Y         0x1b9
#define ALT_Z         0x1ba
#define CTL_LEFT      0x1bb
#define CTL_RIGHT     0x1bc
#define CTL_PGUP      0x1bd
#define CTL_PGDN      0x1be
#define CTL_HOME      0x1bf
#define CTL_END       0x1c0
#define KEY_A1        0x1c1
#define KEY_A2        0x1c2
#define KEY_A3        0x1c3
#define KEY_B1        0x1c4
#define KEY_B2        0x1c5
#define KEY_B3        0x1c6
#define KEY_C1        0x1c7
#define KEY_C2        0x1c8
#define KEY_C3        0x1c9
#define PADSLASH      0x1ca
#define PADENTER      0x1cb
#define CTL_PADENTER  0x1cc
#define ALT_PADENTER  0x1cd
#define PADSTOP       0x1ce
#define PADSTAR       0x1cf
#define PADMINUS      0x1d0
#define PADPLUS       0x1d1
#define CTL_PADSTOP   0x1d2
#define CTL_PADCENTER 0x1d3
#define CTL_PADPLUS   0x1d4
#define CTL_PADMINUS  0x1d5
#define CTL_PADSLASH  0x1d6
#define CTL_PADSTAR   0x1d7
#define ALT_PADPLUS   0x1d8
#define ALT_PADMINUS  0x1d9
#define ALT_PADSLASH  0x1da
#define ALT_PADSTAR   0x1db
#define ALT_PADSTOP   0x1dc
#define CTL_INS       0x1dd
#define ALT_DEL       0x1de
#define ALT_INS       0x1df
#define CTL_UP        0x1e0
#define CTL_DOWN      0x1e1
#define CTL_TAB       0x1e2
#define ALT_TAB       0x1e3
#define ALT_MINUS     0x1e4
#define ALT_EQUAL     0x1e5
#define ALT_HOME      0x1e6
#define ALT_PGUP      0x1e7
#define ALT_PGDN      0x1e8
#define ALT_END       0x1e9
#define ALT_UP        0x1ea
#define ALT_DOWN      0x1eb
#define ALT_RIGHT     0x1ec
#define ALT_LEFT      0x1ed
#define ALT_ENTER     0x1ee
#define ALT_ESC       0x1ef
#define ALT_BQUOTE    0x1f0
#define ALT_LBRACKET  0x1f1
#define ALT_RBRACKET  0x1f2
#define ALT_SEMICOLON 0x1f3
#define ALT_FQUOTE    0x1f4
#define ALT_COMMA     0x1f5
#define ALT_STOP      0x1f6
#define ALT_FSLASH    0x1f7
#define ALT_BKSP      0x1f8
#define CTL_BKSP      0x1f9
#define PAD0          0x1fa
#define CTL_PAD0      0x1fb
#define CTL_PAD1      0x1fc
#define CTL_PAD2      0x1fd
#define CTL_PAD3      0x1fe
#define CTL_PAD4      0x1ff
#define CTL_PAD5      0x200
#define CTL_PAD6      0x201
#define CTL_PAD7      0x202
#define CTL_PAD8      0x203
#define CTL_PAD9      0x204
#define ALT_PAD0      0x205
#define ALT_PAD1      0x206
#define ALT_PAD2      0x207
#define ALT_PAD3      0x208
#define ALT_PAD4      0x209
#define ALT_PAD5      0x20a
#define ALT_PAD6      0x20b
#define ALT_PAD7      0x20c
#define ALT_PAD8      0x20d
#define ALT_PAD9      0x20e
#define CTL_DEL       0x20f
#define ALT_BSLASH    0x210
#define CTL_ENTER     0x211
#define SHF_PADENTER  0x212
#define SHF_PADSLASH  0x213
#define SHF_PADSTAR   0x214
#define SHF_PADPLUS   0x215
#define SHF_PADMINUS  0x216
#define SHF_UP        0x217
#define SHF_DOWN      0x218
#define SHF_IC        0x219
#define SHF_DC        0x21a
#define KEY_MOUSE     0x21b
#define KEY_SHIFT_L   0x21c
#define KEY_SHIFT_R   0x21d
#define KEY_CONTROL_L 0x21e
#define KEY_CONTROL_R 0x21f
#define KEY_ALT_L     0x220
#define KEY_ALT_R     0x221
#define KEY_RESIZE    0x222
#define KEY_SUP       0x223
#define KEY_SDOWN     0x224


#ifdef __cplusplus
extern "C" {
#endif


int     PDC_mbtowc(wchar_t *, const char *, size_t);
size_t  PDC_mbstowcs(wchar_t *, const char *, size_t);
size_t  PDC_wcstombs(char *, const wchar_t *, size_t);

void    PDC_debug(const char *, ...);

#ifdef __cplusplus
}
#endif

namespace qor { namespace ui { namespace qurses {

class Window;

inline constexpr int NO_CHANGE = -1;

inline constexpr int ECHAR     = 0x08;
inline constexpr int DWCHAR    = 0x17;
inline constexpr int DLCHAR    = 0x15;

inline constexpr int CLICK_PERIOD   = 150;
inline constexpr int COLOR_PAIRS    = 256;
inline constexpr int MAXCOL         = 768;
inline constexpr int INBUFSIZ       = 512;

constexpr int QMax(int a, int b) { return (a > b) ? a : b; }
constexpr int QMin(int a, int b) { return (a < b) ? a : b; }

enum WindowFlag : int {
    SUBWIN = 0x01,
    PAD    = 0x10,
    SUBPAD = 0x20
};

struct ColorPair {
    short f = 0;
    short b = 0;
    int   count = 0;
    bool  set = false;
};

struct RipOffline {
    int line = 0;
    int (*init)(Window*, int) = nullptr;
};

/* Clipboard return codes (step 10: CLIP_* constexpr family; the old
 * PDC_CLIP_* macros are gone — the backends use these). */
inline constexpr int CLIP_SUCCESS      = 0;
inline constexpr int CLIP_ACCESS_ERROR = 1;
inline constexpr int CLIP_EMPTY        = 2;
inline constexpr int CLIP_MEMORY_ERROR = 3;


}}}//qor::ui::qurses


#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_INTERNAL
