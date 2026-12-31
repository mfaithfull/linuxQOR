// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/screen.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_SCREEN
#define QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_SCREEN

#include "src/configuration/configuration.h"
#include <array>
#include <string>
#include <unordered_map>
#include <vector>

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/internal.h"
#include "src/framework/ui/qurses/core/platform.h"

namespace qor { namespace ui { namespace qurses {

class Platform;
struct Version;   /* qurses/version.h; forward-declared so the GetVersion
                  * overload below needs no version.h include (which must be
                  * parsed before curses.h defines the PDC_* macros). */

/* Screen — the process-wide curses state (design §3.2).
 *
 * Phase 4 (docs/CPP_PLAN4.md §2.2/§2.3): Screen owns the window registry that
 * bridges the C API (WINDOW*) to the C++ classes (Window*). Step 6 (SP
 * cutover) moved the screen state into the owned SCREEN sp_ member; step 7c
 * (docs/CPP_PLAN6.md §6) dissolved that struct into the direct members below,
 * so the accessors return the members directly and no C SCREEN* survives.
 */

class qor_pp_module_interface(QOR_QURSES) Screen {
public:
    static Screen& InitScr();
    static Screen& Get();

    /* initscr.c: screen lifecycle (docs/CPP_PLAN4.md step 6). EndWin()/
     * IsEndWin()/ResizeTerm()/IsTermResized()/SetTabSize() and
     * GetVersion() are Screen methods; CursesVersion() is a namespace
     * qurses free function (step 2.11, open item 14); newterm/set_term/delscreen are
     * removed (one screen per process, §7 decision 2). */
    int  EndWin();
    bool IsEndWin();
    int  ResizeTerm(int nlines, int ncols);
    bool IsTermResized();
    int  SetTabSize(int tabsize);
    void GetVersion(PDC_VERSION* ver);
    /* qor::ui::qurses::Version overload (docs/CPP_PLAN6.md §1.2 D2 / irregular table):
     * the C++-typed version struct, so callers need not include curses.h. */
    void GetVersion(qor::ui::qurses::Version& ver);

    int  Lines() const;
    int  Cols() const;
    int  TabSize() const { return tabsize_; }
    const char* TtyType() const { return ttytype_.c_str(); }
    bool alive() const;

    Window& StdScr();
    Window& CursCr();

    /* Screen-level (stdscr / physical cursor) operations converted from the
     * C API in step 2a (docs/CPP_PLAN4.md §3.3). Each forwards to the
     * stdscr/curscr Window; they keep the C entry points as extern "C"
     * trampolines in the matching qurses/core source files. */
    int Move(int y, int x);
    int MvCur(int oldrow, int oldcol, int newrow, int newcol);

    int ClrToEol();
    int ClrToBot();
    int Erase();
    int Clear();

    int Scrl(int n);

    int DelCh();
    int MvDelCh(int y, int x);

    int DelLine();
    int MvDelLine(int y, int x);
    int Insdelln(int n);
    int InsertLine();
    int MvInsertLine(int y, int x);

    /* addch.c: stdscr-level character output. */
    int AddCh(chtype ch);
    int MvAddCh(int y, int x, chtype ch);
    int EchoChar(chtype ch);
    int AddRawCh(chtype ch);
    int MvAddRawCh(int y, int x, chtype ch);
    int AddWCh(const cchar_t *wch);
    int MvAddWCh(int y, int x, const cchar_t *wch);
    int EchoWChar(const cchar_t *wch);

    /* addchstr.c: stdscr-level string output. */
    int AddChStr(const chtype *ch);
    int AddChNStr(const chtype *ch, int n);
    int MvAddChStr(int y, int x, const chtype *ch);
    int MvAddChNStr(int y, int x, const chtype *ch, int n);
    int AddWChStr(const cchar_t *wch);
    int AddWChNStr(const cchar_t *wch, int n);
    int MvAddWChStr(int y, int x, const cchar_t *wch);
    int MvAddWChNStr(int y, int x, const cchar_t *wch, int n);

    /* addstr.c: stdscr-level narrow/wide string output. */
    int AddStr(const char *str);
    int AddNStr(const char *str, int n);
    int MvAddStr(int y, int x, const char *str);
    int MvAddNStr(int y, int x, const char *str, int n);
    int AddWStr(const wchar_t *wstr);
    int AddNWStr(const wchar_t *wstr, int n);
    int MvAddWStr(int y, int x, const wchar_t *wstr);
    int MvAddNWStr(int y, int x, const wchar_t *wstr, int n);

    /* inch.c: stdscr-level character readback. */
    chtype Inch();
    chtype MvInch(int y, int x);
    int InWCh(cchar_t *wcval);
    int MvInWCh(int y, int x, cchar_t *wcval);

    /* inchstr.c: stdscr-level string readback. */
    int InChStr(chtype *ch);
    int InChNStr(chtype *ch, int n);
    int MvInChStr(int y, int x, chtype *ch);
    int MvInChNStr(int y, int x, chtype *ch, int n);
    int InWChStr(cchar_t *wch);
    int InWChNStr(cchar_t *wch, int n);
    int MvInWChStr(int y, int x, cchar_t *wch);
    int MvInWChNStr(int y, int x, cchar_t *wch, int n);

    /* insch.c: stdscr-level character insertion. */
    int InsCh(chtype ch);
    int MvInsCh(int y, int x, chtype ch);
    int InsRawCh(chtype ch);
    int MvInsRawCh(int y, int x, chtype ch);
    int InsWCh(const cchar_t *wch);
    int MvInsWCh(int y, int x, const cchar_t *wch);

    /* insstr.c: stdscr-level string insertion. */
    int InsStr(const char *str);
    int InsNStr(const char *str, int n);
    int MvInsStr(int y, int x, const char *str);
    int MvInsNStr(int y, int x, const char *str, int n);
    int InsWStr(const wchar_t *wstr);
    int InsNWStr(const wchar_t *wstr, int n);
    int MvInsWStr(int y, int x, const wchar_t *wstr);
    int MvInsNWStr(int y, int x, const wchar_t *wstr, int n);

    /* instr.c: stdscr-level string extraction. */
    int InStr(char *str);
    int InNStr(char *str, int n);
    int MvInStr(int y, int x, char *str);
    int MvInNStr(int y, int x, char *str, int n);
    int InWStr(wchar_t *wstr);
    int InNWStr(wchar_t *wstr, int n);
    int MvInWStr(int y, int x, wchar_t *wstr);
    int MvInNWStr(int y, int x, wchar_t *wstr, int n);

    /* bkgd.c: stdscr-level background manipulation. */
    int Bkgd(chtype ch);
    void BkgdSet(chtype ch);
    int Bkgrnd(const cchar_t *wch);
    void BkgrndSet(const cchar_t *wch);
    int GetBkgrnd(cchar_t *wch);

    /* border.c: stdscr-level border and line drawing. */
    int Border(chtype ls, chtype rs, chtype ts, chtype bs,
               chtype tl, chtype tr, chtype bl, chtype br);
    int HLine(chtype ch, int n);
    int VLine(chtype ch, int n);
    int MvHLine(int y, int x, chtype ch, int n);
    int MvVLine(int y, int x, chtype ch, int n);
    int BorderSet(const cchar_t *ls, const cchar_t *rs, const cchar_t *ts,
                   const cchar_t *bs, const cchar_t *tl, const cchar_t *tr,
                   const cchar_t *bl, const cchar_t *br);
    int HLineSet(const cchar_t *wch, int n);
    int VLineSet(const cchar_t *wch, int n);
    int MvHLineSet(int y, int x, const cchar_t *wch, int n);
    int MvVLineSet(int y, int x, const cchar_t *wch, int n);

    /* attr.c: stdscr-level attribute and color manipulation. */
    int AttrOff(chtype attrs);
    int AttrOn(chtype attrs);
    int AttrSet(chtype attrs);
    int StandEnd();
    int StandOut();
    int ColorSet(short color_pair, void *opts);
    int AttrGet(attr_t *attrs, short *color_pair, void *opts);
    int AttrOff(attr_t attrs, void *opts);
    int AttrOn(attr_t attrs, void *opts);
    int AttrSet(attr_t attrs, short color_pair, void *opts);
    int Chgat(int n, attr_t attr, short color, const void *opts);
    int MvChgat(int y, int x, int n, attr_t attr, short color,
                const void *opts);
    int UnderEnd();
    int UnderScore();

    /* printw.c / scanw.c: stdscr-level formatted output/input. Variadic
     * members; each routes through the stdscr Window's v* form
     * (docs/CPP_PLAN4.md §4.4). */
    int PrintW(const char *fmt, ...);
    int MvPrintW(int y, int x, const char *fmt, ...);
    int ScanW(const char *fmt, ...);
    int MvScanW(int y, int x, const char *fmt, ...);

    void SetSyx(int y, int x);

    /* refresh.c: rendering (docs/CPP_PLAN4.md step 5). refresh/doupdate are
     * Screen methods; the window-level counterparts (wrefresh/wnoutrefresh/
     * wredrawln/redrawwin) are Window methods in qurses/core/refresh.cpp. */
    int Refresh();
    int Doupdate();

    /* getch.c: screen-level input (docs/CPP_PLAN4.md step 4). The window-
     * level counterparts (wgetch/mwgetch/wget_wch/mvwget_wch) are Window
     * methods in qurses/core/getch.cpp. The input buffers (c_buffer/
     * c_ungch) and selection state (sel_start/sel_end) stay SP-owned until
     * the Step 6 SP cutover (initscr.c, still C, allocates them). */
    /* getch() macro replacement (docs/CPP_PLAN6.md §1.2 D4 / irregular
     * table): forwards to stdscr. */
    int GetCh();
    int MvGetCh(int y, int x);
    int GetWCh(wint_t *wch);
    int MvGetWCh(int y, int x, wint_t *wch);

    int UngetCh(int ch);
    int FlushInp();
    unsigned long GetKeyModifiers();
    int ReturnKeyModifiers(bool flag);
    int UngetWCh(wchar_t wch);

    /* getstr.c: screen-level string input. The window-level counterparts
     * (wgetnstr/wgetstr/wgetn_wstr/wget_wstr/...) are Window methods in
     * qurses/core/getstr.cpp. */
    int GetStr(char *str);
    int MvGetStr(int y, int x, char *str);
    int GetNStr(char *str, int n);
    int MvGetNStr(int y, int x, char *str, int n);
    int GetWStr(wint_t *wstr);
    int MvGetWStr(int y, int x, wint_t *wstr);
    int GetNWStr(wint_t *wstr, int n);
    int MvGetNWStr(int y, int x, wint_t *wstr, int n);

    /* scr_dump.c: screen serialization (docs/CPP_PLAN4.md step 7). These
     * operate on curscr; the window-level putwin/getwin are Window methods
     * in qurses/core/scr_dump.cpp. */
    int ScrDump(const char* filename);
    int ScrInit(const char* filename);
    int ScrRestore(const char* filename);
    int ScrSet(const char* filename);

    /* inopts.c: screen-level input/output modes (docs/CPP_PLAN4.md §3.2).
     * The window-level counterparts (keypad/nodelay/wtimeout/...) are
     * Window methods in qurses/core/inopts.cpp. */
    int CBreak();
    int NoCBreak();
    int Echo();
    int NoEcho();
    int HalfDelay(int tenths);
    int Meta(WINDOW* win, bool bf);
    int NL();
    int NonL();
    int Raw();
    int NoRaw();
    void NoQIFlush();
    void QIFlush();
    void Timeout(int delay);
    int Typeahead(int fildes);
    int CrMode();
    int NoCrMode();

    /* outopts.c: screen-level output options. The window-level counterparts
     * (clearok/idlok/immedok/leaveok/wsetscrreg/scrollok/...) are Window
     * methods in qurses/core/outopts.cpp. */
    int RawOutput(bool bf);
    int SetScrReg(int top, int bottom);

    /* color.c: color pair management. COLORS/COLOR_PAIRS remain the public
     * globals defined in qurses/core/color.cpp until the Phase 6 header
     * work; the color.c statics are private members below. */
    /* COLORS / COLOR_PAIRS accessor replacements (docs/CPP_PLAN6.md §6). */
    int Colors() const;
    int ColorPairs() const;
    bool HasColors();
    int StartColor();
    int InitPair(short pair, short fg, short bg);
    int PairContent(short pair, short* fg, short* bg);
    bool CanChangeColor();
    int InitColor(short color, short red, short green, short blue);
    int ColorContent(short color, short* red, short* green, short* blue);
    int AssumeDefaultColors(int f, int b);
    int UseDefaultColors();
    int FreePair(int pair);
    int FindPair(int fg, int bg);
    int AllocPair(int fg, int bg);
    void init_atrtab();

    /* mouse.c: mouse interface — classic form only (§5.14: the
     * NCURSES_MOUSE_VERSION/PDC_NCMOUSE/nc_getmouse path is dropped). */
    int MouseSet(mmask_t mbe);
    int MouseOn(mmask_t mbe);
    int MouseOff(mmask_t mbe);
    int RequestMousePos();
    mmask_t GetMouse();
    int MouseInterval(int wait);
    mmask_t MouseMask(mmask_t mask, mmask_t* oldmask);
    bool MouseTrafo(int* y, int* x, bool to_screen);
    int UngetMouse(MEVENT* event);
    bool HasMouse();

    /* slk.c: soft label keys. PDC_slk_initialize/PDC_slk_free/
     * PDC_mouse_in_slk become slk_initialize/slk_free/mouse_in_slk and
     * keep extern "C" trampolines for the still-C modules (initscr.c,
     * getch.c) during the transition. */
    int SlkInit(int fmt);
    int SlkSet(int labnum, const char* label, int justify);
    int SlkWSet(int labnum, const wchar_t* label, int justify);
    int SlkRefresh();
    int SlkNoutRefresh();
    char* SlkLabel(int labnum);
    wchar_t* SlkWLabel(int labnum);
    int SlkClear();
    int SlkRestore();
    int SlkTouch();
    int SlkAttrOn(chtype attrs);
    int SlkAttrOn(attr_t attrs, void* opts);
    int SlkAttrOff(chtype attrs);
    int SlkAttrOff(attr_t attrs, void* opts);
    int SlkAttrSet(chtype attrs);
    int SlkAttrSet(attr_t attrs, short color_pair, void* opts);
    int SlkColor(short color_pair);
    void slk_initialize();
    void slk_free();
    int MouseInSlk(int y, int x);

    /* kernel.c: terminal mode save/restore, cursor, sleep, ripped lines.
     * §5.1 rework (decision 5): save/restore uses the ModeState struct
     * below, never a SCREEN-by-value copy. */
    int DefProgMode();
    int DefShellMode();
    int ResetProgMode();
    int ResetShellMode();
    int Resetty();
    int Savetty();
    int CursSet(int visibility);
    int Napms(int ms);
    int RipOffline(int line, int (*init)(Window*, int));
    int DrainNo(int ms);
    int Resetterm();
    int Fixterm();
    int Saveterm();

    void TraceOn();
    void TraceOff();

    /* beep.c: bell / screen flash. */
    int Beep();
    int Flash();

    void SetPlatform(Platform& platform);

    Platform& platform();
    Platform& ensure_platform();

    /* Backend accessors — read Screen's direct members (step 7c: the SCREEN
     * sp_ struct is dissolved into members). screen_started() is folded into
     * alive(). The X11/wincon backends use these; they no longer touch ::SP. */
    ::attr_t screen_attrs() const;
    void set_screen_attrs(::attr_t attrs);

    int screen_lines() const;
    int screen_cols() const;

    int cursor_row() const;
    int cursor_col() const;
    void set_cursor_row(int row);
    void set_cursor_col(int col);

    int cursor_visibility() const;
    void set_cursor_visibility(int vis);
    /* SP->visibility replacement for the demos (docs/CPP_PLAN6.md §13);
     * PascalCase alias of the backend accessor. */
    int CursorVisibility() const;

    int orig_cursor() const;
    void set_orig_cursor(int cursor);

    short orig_fore() const;
    void set_orig_fore(short fore);

    short orig_back() const;
    void set_orig_back(short back);

    bool orig_attr() const;
    void set_orig_attr(bool attr);

    int mouse_wait() const;
    void set_mouse_wait(int ms);

    bool audible() const;
    void set_audible(bool aud);

    int restore_mode() const;
    void set_restore_mode(int mode);

    bool preserve_mode() const;
    void set_preserve_mode(bool preserve);

    bool mono() const;
    void set_mono(bool mono);

    bool key_code() const;
    void set_key_code(bool code);

    unsigned long key_modifiers() const;
    void set_key_modifiers(unsigned long mods);

    const ::MOUSE_STATUS& mouse_status() const;
    void set_mouse_status(const ::MOUSE_STATUS& status);

    bool return_key_modifiers() const;
    void set_return_key_modifiers(bool ret);

    bool resized() const;
    void set_resized(bool resized);

    ::mmask_t trap_mbe() const;
    void set_trap_mbe(::mmask_t trap);

    bool color_started() const;
    void set_color_started(bool started);

    short line_color() const;
    void set_line_color(short color);

    void set_colors(int colors);

    const std::array<chtype, 128>& AcsMap() const { return acs_map_; }

    /* Step 7c: the state lives in Screen's direct members. These two
     * accessors are the only public reads that non-member code needs
     * (PDC_debug's trace file, the console test's lastscr check);
     * everything else reaches the state through Screen/Window methods
     * (Window is a friend). */
    FILE* dbfp() const;
    /* Step 7: lastscr is a Window* now (the ::_win* shadow is gone). */
    Window* lastscr() const;

private:
    Screen() = default;

    Window stdscr_win_;
    Window curscr_win_;
    Window* stdscr_ = nullptr;
    Window* curscr_ = nullptr;
    /* Step 7: slk_winptr / lastscr moved off the SCREEN struct onto Window*
     * members (the ::_win* shadows and the registry are gone). */
    Window* slk_win_ = nullptr;
    Window* last_scr_ = nullptr;

    /* ---- dissolved SCREEN fields (docs/CPP_PLAN6.md §6 / step 7c) ----
     * The SCREEN sp_ struct is gone; each field is now a direct Screen
     * member. "Alive" is alive_ (no separate flag); started_ is the old
     * "SP != NULL" (initscr has run). The input/color buffers are
     * std::vectors (§6 table). stdscr_/curscr_ stay as Window* (D14
     * reinterpretation: after step 5 they are the real stdscr/curscr, like
     * last_scr_ — the ::_win* shadow-pointer premise no longer holds). */
    bool        alive_ = false;
    bool        autocr_ = false;
    bool        cbreak_ = false;
    bool        echo_ = false;
    bool        raw_inp_ = false;
    bool        raw_out_ = false;
    bool        audible_ = false;
    bool        mono_ = false;
    bool        resized_ = false;
    bool        orig_attr_ = false;
    short       orig_fore_ = 0;
    short       orig_back_ = 0;
    int         curs_row_ = 0;
    int         curs_col_ = 0;
    int         visibility_ = 0;
    int         orig_cursor_ = 0;
    int         lines_ = 0;
    int         cols_ = 0;
    mmask_t     trap_mbe_ = 0;
    int         mouse_wait_ = 0;
    int         slk_lines_ = 0;
    int         lines_ripped_off_ = 0;
    int         lines_ripped_off_on_top_ = 0;
    int         delay_tenths_ = 0;
    bool        preserve_ = false;
    int         restore_ = 0;
    unsigned long key_modifiers_ = 0;
    bool        return_key_modifiers_ = false;
    bool        key_code_ = false;
    MOUSE_STATUS mouse_status_ = {};
    short       line_color_ = 0;
    attr_t      term_attrs_ = 0;
    FILE*       db_fp_ = nullptr;
    bool        color_started_ = false;
    bool        dirty_ = false;
    int         sel_start_ = -1;
    int         sel_end_ = -1;
    std::vector<int> in_buffer_;      /* _INBUFSIZ entries (input buffer) */
    int         in_put_index_ = 0;
    int         in_get_index_ = 0;
    std::vector<int> ungot_buffer_;   /* NUNGETCH entries (unget buffer) */
    int         ungot_index_ = 0;
    int         ungot_max_ = 0;
    std::vector<PDC_PAIR> pairs_;     /* PDC_COLOR_PAIRS entries (color pairs) */
    bool started_ = false;

    /* Phase 6 step 5: globals migrated to Screen members (§6). */
    int  tabsize_ = 8;
    std::string ttytype_;
    int  colors_ = 0;
    int  color_pairs_ = PDC_COLOR_PAIRS;

    /* ACS Unicode table (docs/CPP_PLAN6.md §9 / §1.2 D15): the definition
     * formerly in common/acsuni.h (a definition-in-header — a duplicate-symbol
     * hazard when included by two TUs). Entries 0-31 and 127 carry
     * A_ALTCHARSET — the same value qor::ui::qurses::Acs() in qurses/acs.h produces;
     * acs.h is deliberately NOT included here because internal.h (which
     * precedes this header in backend TUs, e.g. via pdcwin.h) defines the
     * ACS_* names as macros and would mangle acs.h's constexpr declarations.
     * The rest are plain code points, exactly as the old table had them.
     * Backends read this through AcsMap(); tests/api_surface.cpp asserts the
     * ACS_* constant equivalence. */
    std::array<chtype, 128> acs_map_ = {
        A_ALTCHARSET | 0,   A_ALTCHARSET | 1,   A_ALTCHARSET | 2,
        A_ALTCHARSET | 3,   A_ALTCHARSET | 4,   A_ALTCHARSET | 5,
        A_ALTCHARSET | 6,   A_ALTCHARSET | 7,   A_ALTCHARSET | 8,
        A_ALTCHARSET | 9,   A_ALTCHARSET | 10,  A_ALTCHARSET | 11,
        A_ALTCHARSET | 12,  A_ALTCHARSET | 13,  A_ALTCHARSET | 14,
        A_ALTCHARSET | 15,  A_ALTCHARSET | 16,  A_ALTCHARSET | 17,
        A_ALTCHARSET | 18,  A_ALTCHARSET | 19,  A_ALTCHARSET | 20,
        A_ALTCHARSET | 21,  A_ALTCHARSET | 22,  A_ALTCHARSET | 23,
        A_ALTCHARSET | 24,  A_ALTCHARSET | 25,  A_ALTCHARSET | 26,
        A_ALTCHARSET | 27,  A_ALTCHARSET | 28,  A_ALTCHARSET | 29,
        A_ALTCHARSET | 30,  A_ALTCHARSET | 31,  ' ',      '!',      '"',
        '#',      '$',      '%',      '&',      '\'',
        '(',      ')',      '*',      0x2192,   0x2190,
        0x2191,   0x2193,   '/',      0x2588,   '1',
        '2',      '3',      '4',      '5',      '6',
        '7',      '8',      '9',      ':',      ';',
        '<',      '=',      '>',      '?',      '@',
        'A',      'B',      'C',      'D',      'E',
        'F',      'G',      'H',      'I',      'J',
        'K',      'L',      'M',      'N',      'O',
        'P',      'Q',      'R',      'S',      'T',
        'U',      'V',      'W',      'X',      'Y',
        'Z',      '[',      '\\',     ']',      '^',
        '_',      0x2666,   0x2592,   'b',      'c',
        'd',      'e',      0x00b0,   0x00b1,   0x2591,
        0x00a4,   0x2518,   0x2510,   0x250c,   0x2514,
        0x253c,   0x23ba,   0x23bb,   0x2500,   0x23bc,
        0x23bd,   0x251c,   0x2524,   0x2534,   0x252c,
        0x2502,   0x2264,   0x2265,   0x03c0,   0x2260,
        0x00a3,   0x00b7,   A_ALTCHARSET | 127
    };

    /* §4.2 leaky-global fix: ripoffline registration storage — kernel.c's
     * non-static linesripped[5]/linesrippedoff, extern-declared by the old
     * initscr.c. lines_ripped_off_ is the direct member holding the consumed
     * count that resize_term() uses. */
    /* Qualified: the member function Screen::RipOffline below would otherwise
     * shadow the namespace-scope struct RipOffline within the class scope. */
    qor::ui::qurses::RipOffline linesripped_[5];
    int linesripped_reg_ = 0;

    /* Stable window-id counter (Phase 5, docs/CPP_PLAN5.md §3). The Window
     * factories assign the next id to each new window. Ids start at 1;
     * 0 means "no parent". */
    std::uint32_t next_window_id_ = 1;

    /* §5.1 (docs/CPP_PLAN4.md decision 5): mode save/restore state.
     * Replaces kernel.c's ctty[3] SCREEN-by-value memcpy — no heap
     * pointers (c_buffer/c_ungch/atrtab/lastscr/dbfp/slk_winptr) are
     * duplicated; only the small mode fields are saved and re-applied. */
    struct ModeState {
        bool been_set = false;
        bool raw_out  = false;
        int  lines    = 0;
        int  cols     = 0;
        int  visibility = 0;
        int  cursrow  = 0;
        int  curscol  = 0;
    };
    ModeState ctty_[3];   /* PDC_SH_TTY, PDC_PR_TTY, PDC_SAVE_TTY */

    void saveMode(int i);
    int  restoreMode(int i);

    /* color.c statics (color.c:120-122) as private members;
     * _normalize/_init_pair_core/_find_oldest as private methods. */
    bool  default_colors = false;
    short first_col = 0;
    int   allocnum = 0;

    void normalize(short* fg, short* bg);
    void init_pair_core(short pair, short fg, short bg);
    int  find_oldest();

    /* mouse.c static ungot (mouse.c:145) as a private member. */
    bool ungot = false;

    /* slk.c file-static helpers (slk.c:45-176) as private methods
     * (docs/CPP_PLAN4.md §4 visibility mapping): they reach slk_win_
     * directly. Called only from the Screen methods below. */
    void draw_one(int num);
    void redraw();
    void slk_calc();

    Platform* platform_ = nullptr;

    friend class Window;
};


/* Step 2.11 (open item 14): the curses version string is a namespace qurses
 * free function, defined in keyname.cpp; the extern "C" trampoline in
 * initscr.cpp forwards to it. */
qor_pp_module_interface(QOR_QURSES) const char* CursesVersion();

/* Stateless free functions (docs/CPP_PLAN6.md §2.11): defined in
 * keyname.cpp / util.cpp; declared here so ported callers (demos, tests)
 * can use the C++ surface instead of the extern "C" trampolines. */
qor_pp_module_interface(QOR_QURSES) char* KeyName(int key);
qor_pp_module_interface(QOR_QURSES) char* KeyName(wchar_t c);
qor_pp_module_interface(QOR_QURSES) bool HasKey(int key);
qor_pp_module_interface(QOR_QURSES) char* Unctrl(chtype c);
qor_pp_module_interface(QOR_QURSES) wchar_t* WUnctrl(cchar_t *wc);

/* Terminal-capability free functions (docs/CPP_PLAN6.md step 5): defined in
 * termattr.cpp; declared here so ported demos/tests call the C++ surface
 * instead of the extern "C" trampolines. */
qor_pp_module_interface(QOR_QURSES) char  erasechar();
qor_pp_module_interface(QOR_QURSES) char  killchar();
qor_pp_module_interface(QOR_QURSES) char  wordchar();
qor_pp_module_interface(QOR_QURSES) char* termname();
qor_pp_module_interface(QOR_QURSES) char* longname();
qor_pp_module_interface(QOR_QURSES) chtype termattrs();


/* UTF-8 converters (docs/CPP_PLAN6.md §8): defined in qurses/core/util.cpp;
 * the extern "C" PDC_mbtowc/PDC_mbstowcs/PDC_wcstombs trampolines forward
 * here. Declared so ported tests can use the C++ surface; they move to
 * qurses/core/charset.cpp in a later step. */
qor_pp_module_interface(QOR_QURSES) int mbtowc(wchar_t *pwc, const char *s, size_t n);
qor_pp_module_interface(QOR_QURSES) size_t mbstowcs(wchar_t *dest, const char *src, size_t n);
qor_pp_module_interface(QOR_QURSES) size_t wcstombs(char *dest, const wchar_t *src, size_t n);

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_SCREEN
