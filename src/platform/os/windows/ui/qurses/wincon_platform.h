// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/wincon_platform.md

#ifndef QOR_PP_H_OS_WINDOWS_UI_QURSES_WINCON_PLATFORM
#define QOR_PP_H_OS_WINDOWS_UI_QURSES_WINCON_PLATFORM

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/core/platform.h"
#include "src/framework/ui/qurses/core/screen.h"

using namespace qor::ui::qurses;

namespace qor { namespace ui { namespace win { namespace qurses {

class qor_pp_module_interface(QOR_WINQURSES) WinConPlatform : public Platform {
public:
    explicit WinConPlatform(Screen* screen);
    ~WinConPlatform() override = default;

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

    int  getclipboard(char** contents, long* length) override;
    int  setclipboard(const char* contents, long length) override;
    int  freeclipboard(char* contents) override;
    int  clearclipboard() override;
    int  set_blink(bool blinkon) override;
    int  set_bold(bool boldon) override;
    void set_title(const char* title) override;

    void blink_text();

private:
    Screen& screen_;
};

}}}}//qor::ui::win::qurses

#endif//QOR_PP_H_OS_WINDOWS_UI_QURSES_WINCON_PLATFORM