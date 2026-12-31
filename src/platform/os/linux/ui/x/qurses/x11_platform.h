// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/x11_platform.md

#ifndef QOR_PP_H_OS_LINUX_UI_X_QURSES_X11_PLATFORM
#define QOR_PP_H_OS_LINUX_UI_X_QURSES_X11_PLATFORM

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <Intrinsic.h>

using namespace qor::ui::qurses;

/* pdc_set_args storage lives in x11_platform.cpp; scr_open() reads it
   through these accessors. */
namespace qor { namespace ui { namespace lin { namespace x { namespace qurses {

int  pdc_saved_argc();
char **pdc_saved_argv();
void pdc_set_args(int c, char **v);

}}}}}//qor::ui::lin::x::qurses

namespace qor { namespace ui { namespace lin { namespace x { namespace qurses {

class qor_pp_module_interface(QOR_LINQURSES) X11Platform : public Platform {
public:
    explicit X11Platform(::qor::ui::qurses::Screen* screen);
    ~X11Platform() override = default;

    int  scr_open() override;
    void scr_close() override;
    void scr_free() override;

    void gotoyx(int y, int x) override;
    void transform_line(int y, int x, int n, const chtype* line) override;
    void doupdate() override;
    int  resize_screen(int rows, int cols) override;
    void save_screen_mode(int mode) override;
    void restore_screen_mode(int mode) override;
    void reset_prog_mode() override;
    void reset_shell_mode() override;

    int  get_key() override;
    void flushinp() override;
    void napms(int ms) override;
    bool check_key() override;
    void set_keyboard_binary(bool binary) override;

    bool has_mouse() override;
    void mouse_set() override;
    int  modifiers_set() override;

    bool can_change_color() override;
    int  init_color(short, short, short, short) override;
    int  color_content(short pair, short* r, short* g, short* b) override;

    void beep() override;
    int  curs_set(int visibility) override;
    int  get_cursor_mode() override;
    int  get_rows() override;
    int  get_columns() override;
    const char* sysname() override;

    // Step 10: backend-specific API — now Platform virtuals with overrides.
    int  sb_init() override;
    int  sb_set_horz(int total, int viewport, int cur) override;
    int  sb_set_vert(int total, int viewport, int cur) override;
    int  sb_get_horz(int* total, int* viewport, int* cur) override;
    int  sb_get_vert(int* total, int* viewport, int* cur) override;
    int  sb_refresh() override;
    int  getclipboard(char** contents, long* length) override;
    int  setclipboard(const char* contents, long length) override;
    int  freeclipboard(char* contents) override;
    int  clearclipboard() override;
    int  set_blink(bool blinkon) override;
    int  set_bold(bool boldon) override;
    void set_title(const char* title) override;

    // X11-internal helpers (not Platform virtuals).
    void xcurses_exit();
    bool scrollbar_init(const char* program_name);

private:
    ::qor::ui::qurses::Screen& screen_;

    // Scrollbar state (folded from the legacy x11/sb.c)
    bool sb_started_ = false;
    Widget scroll_box_ = nullptr;
    Widget scroll_vert_ = nullptr;
    Widget scroll_horiz_ = nullptr;
    int sb_viewport_y_ = 0;
    int sb_viewport_x_ = 0;
    int sb_total_y_ = 0;
    int sb_total_x_ = 0;
    int sb_cur_y_ = 0;
    int sb_cur_x_ = 0;

    // Xt callbacks: static members so they can be passed as plain function
    // pointers; the instance arrives as the callback's client_data.
    static void scroll_up_down(Widget w, XtPointer client_data,
                               XtPointer call_data);
    static void scroll_left_right(Widget w, XtPointer client_data,
                                  XtPointer call_data);
    static void thumb_up_down(Widget w, XtPointer client_data,
                              XtPointer call_data);
    static void thumb_left_right(Widget w, XtPointer client_data,
                                 XtPointer call_data);
};

}}}}}//qor::ui::lin::x::qurses

#endif//QOR_PP_H_OS_LINUX_UI_X_QURSES_X11_PLATFORM
