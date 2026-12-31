// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/mouse.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_MOUSE
#define QOR_PP_H_FRAMEWORK_UI_QURSES_MOUSE

#include "src/framework/ui/qurses/chtype.h"

namespace qor { namespace ui { namespace qurses {

using mmask_t = unsigned int;

inline constexpr int BUTTON_RELEASED        = 0x0000;
inline constexpr int BUTTON_PRESSED         = 0x0001;
inline constexpr int BUTTON_CLICKED         = 0x0002;
inline constexpr int BUTTON_DOUBLE_CLICKED  = 0x0003;
inline constexpr int BUTTON_TRIPLE_CLICKED  = 0x0004;
inline constexpr int BUTTON_MOVED           = 0x0005;
inline constexpr int WHEEL_SCROLLED         = 0x0006;
inline constexpr int BUTTON_ACTION_MASK     = 0x0007;

inline constexpr int BUTTON_SHIFT           = 0x0008;
inline constexpr int BUTTON_CONTROL         = 0x0010;
inline constexpr int BUTTON_ALT             = 0x0020;
inline constexpr int BUTTON_MODIFIER_MASK   = 0x0038;

inline constexpr int MOUSE_MOVED            = 0x0008;
inline constexpr int MOUSE_POSITION         = 0x0010;
inline constexpr int MOUSE_WHEEL_UP         = 0x0020;
inline constexpr int MOUSE_WHEEL_DOWN       = 0x0040;
inline constexpr int MOUSE_WHEEL_LEFT       = 0x0080;
inline constexpr int MOUSE_WHEEL_RIGHT      = 0x0100;

inline constexpr mmask_t BUTTON1_RELEASED        = 0x00000001;
inline constexpr mmask_t BUTTON1_PRESSED         = 0x00000002;
inline constexpr mmask_t BUTTON1_CLICKED         = 0x00000004;
inline constexpr mmask_t BUTTON1_DOUBLE_CLICKED  = 0x00000008;
inline constexpr mmask_t BUTTON1_TRIPLE_CLICKED  = 0x00000010;
inline constexpr mmask_t BUTTON1_MOVED           = 0x00000010;

inline constexpr mmask_t BUTTON2_RELEASED        = 0x00000020;
inline constexpr mmask_t BUTTON2_PRESSED         = 0x00000040;
inline constexpr mmask_t BUTTON2_CLICKED         = 0x00000080;
inline constexpr mmask_t BUTTON2_DOUBLE_CLICKED  = 0x00000100;
inline constexpr mmask_t BUTTON2_TRIPLE_CLICKED  = 0x00000200;
inline constexpr mmask_t BUTTON2_MOVED           = 0x00000200;

inline constexpr mmask_t BUTTON3_RELEASED        = 0x00000400;
inline constexpr mmask_t BUTTON3_PRESSED         = 0x00000800;
inline constexpr mmask_t BUTTON3_CLICKED         = 0x00001000;
inline constexpr mmask_t BUTTON3_DOUBLE_CLICKED  = 0x00002000;
inline constexpr mmask_t BUTTON3_TRIPLE_CLICKED  = 0x00004000;
inline constexpr mmask_t BUTTON3_MOVED           = 0x00004000;

inline constexpr mmask_t BUTTON4_RELEASED        = 0x00008000;
inline constexpr mmask_t BUTTON4_PRESSED         = 0x00010000;
inline constexpr mmask_t BUTTON4_CLICKED         = 0x00020000;
inline constexpr mmask_t BUTTON4_DOUBLE_CLICKED  = 0x00040000;
inline constexpr mmask_t BUTTON4_TRIPLE_CLICKED  = 0x00080000;

inline constexpr mmask_t BUTTON5_RELEASED        = 0x00100000;
inline constexpr mmask_t BUTTON5_PRESSED         = 0x00200000;
inline constexpr mmask_t BUTTON5_CLICKED         = 0x00400000;
inline constexpr mmask_t BUTTON5_DOUBLE_CLICKED  = 0x00800000;
inline constexpr mmask_t BUTTON5_TRIPLE_CLICKED  = 0x01000000;

inline constexpr mmask_t MOUSE_WHEEL_SCROLL       = 0x02000000;
inline constexpr mmask_t BUTTON_MODIFIER_SHIFT    = 0x04000000;
inline constexpr mmask_t BUTTON_MODIFIER_CONTROL  = 0x08000000;
inline constexpr mmask_t BUTTON_MODIFIER_ALT      = 0x10000000;

inline constexpr mmask_t ALL_MOUSE_EVENTS         = 0x1fffffff;
inline constexpr mmask_t REPORT_MOUSE_POSITION    = 0x20000000;

/* Data members are underscored so the D7 accessors (x()/y()/…) can share
 * the struct (docs/CPP_PLAN6.md §1.2 D7); step 7 wires Screen::mouse_status()
 * to populate them from the backend MOUSE_STATUS. */
struct MouseStatus {
    int   x_  = 0;
    int   y_  = 0;
    short button_[3] = {0, 0, 0};
    int   changes_ = 0;

    int   x() const { return x_; }
    int   y() const { return y_; }

    int   buttonState(int idx) const { return button_[idx - 1]; }
    bool  buttonChanged(int idx) const { return (changes_ & (1 << (idx - 1))) != 0; }
    bool  anyButtonChanged() const { return (changes_ & BUTTON_ACTION_MASK) != 0; }

    bool  moved() const { return (changes_ & MOUSE_MOVED) != 0; }
    bool  posReport() const { return (changes_ & MOUSE_POSITION) != 0; }
    bool  wheelUp() const { return (changes_ & MOUSE_WHEEL_UP) != 0; }
    bool  wheelDown() const { return (changes_ & MOUSE_WHEEL_DOWN) != 0; }
    bool  wheelLeft() const { return (changes_ & MOUSE_WHEEL_LEFT) != 0; }
    bool  wheelRight() const { return (changes_ & MOUSE_WHEEL_RIGHT) != 0; }
};

struct MouseEvent {
    short id = 0;
    int   x = 0;
    int   y = 0;
    int   z = 0;
    mmask_t bstate = 0;
};

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_MOUSE
