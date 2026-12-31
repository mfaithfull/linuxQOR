// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/window.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_WINDOW
#define QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_WINDOW

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/chtype.h"
#include "src/framework/ui/qurses/core/internal.h"
#include <unordered_map>
#include <vector>
#include <wchar.h>

namespace qor { namespace ui { namespace qurses {

class Screen;

/* Window — owns its fields directly (docs/CPP_PLAN6.md §5 / step 7).
 *
 * The _win C struct is dissolved into direct members; there is no handle()
 * bridge and no WINDOW* -> Window* registry. The factories return Window*
 * directly. */
class qor_pp_module_interface(QOR_QURSES) Window {
public:
    ~Window();

    /* Factories. Each returns a registry-tracked Window; the WINDOW* handed
     * back to C callers is Window::handle(). */
    static Window* Create(int rows, int cols, int begy = 0, int begx = 0);
    static Window* CreateSub(Window* parent, int rows, int cols,
                             int begy, int begx);
    static Window* CreateDer(Window* parent, int rows, int cols,
                             int begy, int begx);
    static Window* CreateDup(Window* other);

    /* Test-only scaffolding (docs/CPP_PLAN4.md §10 gotcha 7): builds a
     * window without a live screen, for the headless tests. */
    static Window* CreateDetached(int rows, int cols);

    int DelWin();

    int MvWin(int y, int x);
    int MvDerWin(int pary, int parx);
    Window* resize(int nlines, int ncols);
    int Resize(int nlines, int ncols);

    void SyncUp();
    int  SyncOk(bool bf);
    bool IsSubWin() const;
    bool IsSyncOk() const;
    void CursSyncUp();
    void SyncDown();
    /* C++ parent accessor (docs/CPP_PLAN6.md step 4 / §14.1): returns this
     * window's parent Window, or nullptr when it has none. */
    Window* Parent();

    /* Raw line-pointer accessor (docs/CPP_PLAN6.md step 4): exposes the _y[i]
     * row so headless tests can read/write cells without a live screen
     * (AddCh/MvAddCh require screen_started). Removed with the C struct
     * migration (step 7) once lines_ is a direct member. */
    chtype* Line(int i) const;

    /* Internal window allocation helpers (formerly PDC_makenew /
     * PDC_makelines / PDC_sync). Public because the extern "C" trampolines
     * expose them for C linkage; they are not part of the intended C++
     * surface. */
    static Window* makeNew(int nlines, int ncols, int begy, int begx);
    static Window* makeLines(Window* win);
    static void    sync(Window* win);

    void GetBegYx(int& y, int& x) const;
    void GetMaxY(int& y, int& x) const;
    void GetParYx(int& y, int& x) const;
    /* getyx macro replacement (docs/CPP_PLAN6.md §1.2 D4); the getyx macro
     * itself stays in curses.h until step 8. */
    void GetYx(int& y, int& x) const;

    chtype Attr() const;

    int refresh();

    /* refresh.c: rendering (docs/CPP_PLAN4.md step 5). wrefresh/
     * wnoutrefresh/wredrawln/redrawwin are Window methods; the stdscr-level
     * refresh/doupdate are Screen methods in qurses/core/refresh.cpp. */
    int wrefresh();
    int wnoutrefresh();
    int wredrawln(int start, int num);
    int redrawwin();

    /* move.c: cursor positioning within the window. */
    int Move(int y, int x);

    /* touch.c: touch-state bookkeeping over the _firstch/_lastch arrays. */
    int TouchWin();
    int TouchLine(int start, int count);
    int UntouchWin();
    int TouchLn(int y, int n, int changed);
    bool IsLineTouched(int line) const;
    bool IsWinTouched() const;
    static int TouchOverlap(const Window* w1, const Window* w2);

    /* clear.c: erase / clear. */
    int ClrToEol();
    int ClrToBot();
    int Erase();
    int Clear();

    /* scroll.c: scrolling within the scrolling region. */
    int Scroll(int n);
    int Scroll();

    /* delch.c / deleteln.c: character and line deletion / insertion. */
    int DelCh();
    int MvDelCh(int y, int x);
    int DelLine();
    int MvDelLine(int y, int x);
    int InsDelLn(int n);
    int InsLine();
    int MvInsLine(int y, int x);

    /* addch.c: character output. */
    int AddCh(chtype ch);
    int MvAddCh(int y, int x, chtype ch);
    int EchoChar(chtype ch);
    int AddRawCh(chtype ch);
    int MvAddRawCh(int y, int x, chtype ch);
    int AddWCh(const cchar_t *wch);
    int MvAddWCh(int y, int x, const cchar_t *wch);
    int EchoWChar(const cchar_t *wch);

    /* addchstr.c: chtype/cchar_t string output. */
    int AddChNStr(const chtype *ch, int n);
    int AddChStr(const chtype *ch);
    int MvAddChStr(int y, int x, const chtype *ch);
    int MvAddChNStr(int y, int x, const chtype *ch, int n);
    int AddWChNStr(const cchar_t *wch, int n);
    int AddWChStr(const cchar_t *wch);
    int MvAddWChStr(int y, int x, const cchar_t *wch);
    int MvAddWChNStr(int y, int x, const cchar_t *wch, int n);

    /* addstr.c: narrow/wide string output. */
    int AddNStr(const char *str, int n);
    int AddStr(const char *str);
    int MvAddStr(int y, int x, const char *str);
    int MvAddNStr(int y, int x, const char *str, int n);
    int AddNWStr(const wchar_t *wstr, int n);
    int AddWStr(const wchar_t *wstr);
    int MvAddWStr(int y, int x, const wchar_t *wstr);
    int MvAddNWStr(int y, int x, const wchar_t *wstr, int n);

    /* inch.c: character readback. */
    chtype Inch();
    chtype MvInch(int y, int x);
    int InWCh(cchar_t *wcval);
    int MvInWCh(int y, int x, cchar_t *wcval);

    /* inchstr.c: string readback. */
    int InChNStr(chtype *ch, int n);
    int InChStr(chtype *ch);
    int MvInChStr(int y, int x, chtype *ch);
    int MvInChNStr(int y, int x, chtype *ch, int n);
    int InWChNStr(cchar_t *wch, int n);
    int InWChStr(cchar_t *wch);
    int MvInWChStr(int y, int x, cchar_t *wch);
    int MvInWChNStr(int y, int x, cchar_t *wch, int n);

    /* insch.c: character insertion. */
    int InsCh(chtype ch);
    int MvInsCh(int y, int x, chtype ch);
    int InsRawCh(chtype ch);
    int MvInsRawCh(int y, int x, chtype ch);
    int InsWCh(const cchar_t *wch);
    int MvInsWCh(int y, int x, const cchar_t *wch);

    /* insstr.c: string insertion. */
    int InsNStr(const char *str, int n);
    int InsStr(const char *str);
    int MvInsStr(int y, int x, const char *str);
    int MvInsNStr(int y, int x, const char *str, int n);
    int InsNWStr(const wchar_t *wstr, int n);
    int InsWStr(const wchar_t *wstr);
    int MvInsWStr(int y, int x, const wchar_t *wstr);
    int MvInsNWStr(int y, int x, const wchar_t *wstr, int n);

    /* instr.c: string extraction. */
    int InNStr(char *str, int n);
    int InStr(char *str);
    int MvInStr(int y, int x, char *str);
    int MvInNStr(int y, int x, char *str, int n);
    int InNWStr(wchar_t *wstr, int n);
    int InWStr(wchar_t *wstr);
    int MvInWStr(int y, int x, wchar_t *wstr);
    int MvInNWStr(int y, int x, wchar_t *wstr, int n);

    /* bkgd.c: background manipulation. */
    int Bkgd(chtype ch);
    void BkgdSet(chtype ch);
    chtype GetBkgd();
    int Bkgrnd(const cchar_t *wch);
    void BkgrndSet(const cchar_t *wch);
    int GetBkgrnd(cchar_t *wch);

    /* border.c: border and line drawing. */
    int Border(chtype ls, chtype rs, chtype ts, chtype bs,
               chtype tl, chtype tr, chtype bl, chtype br);
    int Box(chtype verch, chtype horch);
    int HLine(chtype ch, int n);
    int VLine(chtype ch, int n);
    int MvHLine(int y, int x, chtype ch, int n);
    int MvVLine(int y, int x, chtype ch, int n);
    int BorderSet(const cchar_t *ls, const cchar_t *rs, const cchar_t *ts,
                  const cchar_t *bs, const cchar_t *tl, const cchar_t *tr,
                  const cchar_t *bl, const cchar_t *br);
    int BoxSet(const cchar_t *verch, const cchar_t *horch);
    int HLineSet(const cchar_t *wch, int n);
    int VLineSet(const cchar_t *wch, int n);
    int MvHLineSet(int y, int x, const cchar_t *wch, int n);
    int MvVLineSet(int y, int x, const cchar_t *wch, int n);

    /* attr.c: attribute and color manipulation. */
    int AttrSet(chtype attrs);
    int AttrOn(chtype attrs);
    int AttrOff(chtype attrs);
    int StandEnd();
    int StandOut();
    chtype GetAttrs();
    int ColorSet(short color_pair, void *opts);
    int AttrGet(attr_t *attrs, short *color_pair, void *opts);
    int AttrOff(attr_t attrs, void *opts);
    int AttrOn(attr_t attrs, void *opts);
    int AttrSet(attr_t attrs, short color_pair, void *opts);
    int Chgat(int n, attr_t attr, short color, const void *opts);
    int MvChgat(int y, int x, int n, attr_t attr, short color, const void *opts);
    int UnderEnd();
    int UnderScore();

    /* inopts.c: window-level input options (docs/CPP_PLAN4.md §3.2). The
     * screen-level counterparts (cbreak/echo/...) are Screen methods in
     * qurses/core/inopts.cpp. */
    int Keypad(bool bf);
    int NoDelay(bool flag);
    void Timeout(int delay);
    int GetDelay();
    bool IsKeypad() const;
    bool IsNoDelay() const;
    int IntrFlush(bool bf);
    int NoTimeout(bool flag);
    bool IsNoTimeout() const;

    /* outopts.c: window-level output options. The screen-level
     * counterparts (raw_output/setscrreg) are Screen methods in
     * qurses/core/outopts.cpp. */
    int ClearOk(bool bf);
    int Idlok(bool bf);
    void Idcok(bool bf);
    void ImmedOk(bool bf);
    int LeaveOk(bool bf);
    int SetScrReg(int top, int bottom);
    int GetScrReg(int *top, int *bot);
    int ScrollOk(bool bf);
    bool IsCleared() const;
    bool IsIdlok() const;
    bool IsIdcok() const;
    bool IsImmedOk() const;
    bool IsLeaveOk() const;
    bool IsScrollOk() const;

    /* mouse.c: window-relative mouse queries. */
    void MousePosition(int *y, int *x);
    bool Encloses(int y, int x) const;
    bool MouseTrafo(int *y, int *x, bool to_screen);

    /* overlay.c: window copying (static — operate between two windows). */
    static int Overlay(const Window* src, Window* dst);
    static int Overwrite(const Window* src, Window* dst);
    static int CopyWin(const Window* src, Window* dst, int src_tr, int src_tc,
                       int dst_tr, int dst_tc, int dst_br, int dst_bc, int overlay);

    /* pad.c: pad factories and methods. */
    static Window* createPad(int nlines, int ncols);
    static Window* createSubPad(Window* orig, int nlines, int ncols,
                                int begy, int begx);
    int Prefresh(int py, int px, int sy1, int sx1, int sy2, int sx2);
    int PnoutRefresh(int py, int px, int sy1, int sx1, int sy2, int sx2);
    int PechoChar(chtype ch);
    int PechoWChar(const cchar_t *wch);
    bool IsPad();

    /* printw.c: formatted output. The v* forms are the real implementation;
     * the variadic members route through them (docs/CPP_PLAN4.md §4.4). */
    int PrintWV(const char *fmt, va_list varglist);
    int PrintW(const char *fmt, ...);
    int MvPrintW(int y, int x, const char *fmt, ...);

    /* scanw.c: formatted input. vwscanw is the real implementation; the
     * variadic members route through it. */
    int ScanWV(const char *fmt, va_list varglist);
    int ScanW(const char *fmt, ...);
    int MvScanW(int y, int x, const char *fmt, ...);

    /* getch.c: window-level input (docs/CPP_PLAN4.md step 4). wgetch is the
     * main input loop; the screen-level counterparts (mvgetch/get_wch/
     * mvget_wch) and the buffer/ungetch operations are Screen methods in
     * qurses/core/getch.cpp. */
    int GetCh();
    int MvGetCh(int y, int x);
    int GetWCh(wint_t *wch);
    int MvGetWCh(int y, int x, wint_t *wch);

    /* getstr.c: window-level string input. The stdscr wrappers (getstr/
     * getnstr/get_wstr/...) are Screen methods in qurses/core/getstr.cpp. */
    int GetNStr(char *str, int n);
    int GetStr(char *str);
    int MvGetStr(int y, int x, char *str);
    int MvGetNStr(int y, int x, char *str, int n);
    int GetNWStr(wint_t *wstr, int n);
    int GetWStr(wint_t *wstr);
    int MvGetWStr(int y, int x, wint_t *wstr);
    int MvGetNWStr(int y, int x, wint_t *wstr, int n);

    /* getyx.c: scalar coordinate accessors. */
    int GetBegY() const;
    int GetBegX() const;
    int GetCurY() const;
    int GetCurX() const;
    int GetParY() const;
    int GetParX() const;
    int GetMaxY() const;
    int GetMaxX() const;

    /* scr_dump.cpp: window serialization (Phase 5, docs/CPP_PLAN5.md). putwin
     * writes this window (and its ancestor chain for subwindows); getwin
     * rebuilds one from a QPD v1 dump with line sharing. Old "PDC"-marked
     * dumps are rejected (marker mismatch). */
    int PutWin(FILE* filep);
    static Window* GetWin(FILE* filep);

    /* Raw line-pointer array accessor (docs/CPP_PLAN6.md step 10): the
     * wincon/x11 backends read curscr's rows through this. */
    chtype** Lines() const { return lines_; }

    /* Stable window identifier (Phase 5, docs/CPP_PLAN5.md §3): assigned once
     * by the Window factories from Screen's incrementing counter (step 7:
     * Screen::track is gone). Used to serialize _parent as an id rather than
     * a pointer. Ids start at 1; 0 means unassigned. */
    std::uint32_t windowId() const { return window_id_; }

private:
    Window() = default;

    /* Struct-level touch cores for internal callers (makeNew, mvwin, wsyncup,
     * wsyncdown). Retyped from ::_win* to Window* in the step 7 field
     * migration (docs/CPP_PLAN6.md §5). */
    static void touchAll(Window* win);
    static bool anyTouched(const Window* win);

    /* overlay.c: private helper for overlay/overwrite (leaky-global fix, §4.2). */
    static int copyOverlap(const Window* src_w, Window* dst_w, bool overlay);

    /* overlay.c: copywin core — the row blit shared by copyOverlap and
     * CopyWin. A private static member (not a file-static) so it can reach
     * the line/firstch/lastch arrays directly (step 7 field migration). */
    static int copyWin(const Window* src_w, Window* dst_w, int src_tr,
                       int src_tc, int src_br, int src_bc, int dst_tr,
                       int dst_tc, bool overlay);

    /* scr_dump.cpp: record serialization helpers (Phase 5, docs/CPP_PLAN5.md §6.4). */
    static bool writeRecord(FILE* f, Window* win);
    static Window* readRecord(FILE* f,
                              std::unordered_map<std::uint32_t, Window*>& by_id,
                              std::vector<Window*>& reconstructed);

    /* getch.c file-static helpers (getch.c:97-303) as private static methods
     * (docs/CPP_PLAN4.md §3.2/§4). wgetch drives them; as Window members they
     * reach the Screen input state through the Screen friendship. */
    static int  getBox(int *y_start, int *y_end, int *x_start, int *x_end);
    static void highlight();
    static void copySelection();
    static int  pasteClipboard();
    static int  mouseKey();

    /* ---- direct _win fields (docs/CPP_PLAN6.md §5 / step 7) ---- */
    int   cur_y_ = 0;
    int   cur_x_ = 0;
    int   max_y_ = 0;
    int   max_x_ = 0;
    int   beg_y_ = 0;
    int   beg_x_ = 0;
    int   flags_ = 0;              /* _SUBWIN / _PAD / _SUBPAD bits */
    chtype attrs_ = 0;
    chtype bkgd_ = ' ';
    bool  clear_ = false;
    bool  leaveit_ = false;
    bool  scroll_ = false;
    bool  nodelay_ = false;
    bool  immed_ = false;
    bool  sync_ = false;
    bool  use_keypad_ = false;
    chtype** lines_ = nullptr;     /* row pointers; subwindows alias the parent */
    int*  first_ch_ = nullptr;
    int*  last_ch_ = nullptr;
    int   top_marg_ = 0;
    int   bottom_marg_ = 0;
    int   delay_ms_ = 0;
    int   par_x_ = -1;
    int   par_y_ = -1;
    Window* parent_ = nullptr;

    struct PadData
    {
        int pad_y_ = -1;
        int pad_x_ = -1;
        int pad_top_ = -1;
        int pad_left_ = -1;
        int pad_bottom_ = -1;
        int pad_right_ = -1;
    } pad_;

    std::uint32_t window_id_ = 0;

    friend class Screen;
};

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_WINDOW
