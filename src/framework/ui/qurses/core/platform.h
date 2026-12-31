// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/platform.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_PLATFORM
#define QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_PLATFORM

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/chtype.h"

namespace qor { namespace ui { namespace qurses {

class qor_pp_module_interface(QOR_QURSES) Platform {
public:
    virtual ~Platform() = default;

    virtual int  scr_open() = 0;
    virtual void scr_close() = 0;
    virtual void scr_free() = 0;

    virtual void gotoyx(int y, int x) = 0;
    virtual void transform_line(int y, int x, int n, const chtype* line) = 0;
    virtual void doupdate() = 0;
    virtual int  resize_screen(int rows, int cols) = 0;
    virtual void save_screen_mode(int mode) = 0;
    virtual void restore_screen_mode(int mode) = 0;
    virtual void reset_prog_mode() = 0;
    virtual void reset_shell_mode() = 0;

    virtual int  get_key() = 0;
    virtual void flushinp() = 0;
    virtual void napms(int ms) = 0;
    virtual bool check_key() = 0;
    virtual void set_keyboard_binary(bool binary) = 0;

    virtual bool has_mouse() = 0;
    virtual void mouse_set() = 0;
    virtual int  modifiers_set() = 0;

    virtual bool can_change_color() = 0;
    virtual int  init_color(short, short, short, short) = 0;
    virtual int  color_content(short pair, short* r, short* g, short* b) = 0;

    virtual void beep() = 0;
    virtual int  curs_set(int visibility) = 0;
    virtual int  get_cursor_mode() = 0;
    virtual int  get_rows() = 0;
    virtual int  get_columns() = 0;
    virtual const char* sysname() = 0;

    /* Step 10 (D10): backend-specific API — clipboard, blink/bold/title,
     * scrollbar. No-op defaults so NullPlatform and backends that don't
     * support a feature compile without overrides. */

    virtual int  getclipboard(char** contents, long* length) { (void)contents; (void)length; return 1; }
    virtual int  setclipboard(const char* contents, long length) { (void)contents; (void)length; return 1; }
    virtual int  freeclipboard(char* contents) { (void)contents; return 1; }
    virtual int  clearclipboard() { return 1; }

    virtual int  set_blink(bool blinkon) { (void)blinkon; return ERR; }
    virtual int  set_bold(bool boldon) { (void)boldon; return ERR; }
    virtual void set_title(const char* title) { (void)title; }

    virtual int  sb_init() { return ERR; }
    virtual int  sb_set_horz(int total, int viewport, int cur) { (void)total; (void)viewport; (void)cur; return ERR; }
    virtual int  sb_set_vert(int total, int viewport, int cur) { (void)total; (void)viewport; (void)cur; return ERR; }
    virtual int  sb_get_horz(int* total, int* viewport, int* cur) { (void)total; (void)viewport; (void)cur; return ERR; }
    virtual int  sb_get_vert(int* total, int* viewport, int* cur) { (void)total; (void)viewport; (void)cur; return ERR; }
    virtual int  sb_refresh() { return ERR; }
};

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_PLATFORM
