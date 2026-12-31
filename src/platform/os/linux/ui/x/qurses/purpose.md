Intends to provide the X11 backend for the portable curses screen layer,
ported from the PDCurses x11 sources.

The backend owns the X11 implementation of the abstract Platform interface
that the core screen drives: character output, keyboard input, colour, the
clipboard, scrollbars, and window resizing. X11Platform is the concrete
Platform; the qor::ui::lin::x::Qurses feature is the Linux-specific
implementation of the qor::ui::Qurses contract. It owns the platform instance
and installs it through the injection seam (Screen::SetPlatform) before the
core screen init runs, so the backend core types resolve through the
qor::ui::qurses namespace rather than being redeclared here.

qor::ui::lin::x::qurses

X11Platform

qor::ui::lin::x

Qurses