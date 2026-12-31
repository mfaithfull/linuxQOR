Intends to provide the portable curses screen layer for QOR, ported from the prepared PDCurses C++ sources.

The core owns the process-wide screen state, the window model, the character and key
types, and the abstract Platform interface that the platform backends (winqor_qurses,
linqor_qurses) implement. There is one screen per process: the qor::ui::Qurses feature
drives its lifecycle, and a backend's concrete feature installs its Platform through the
injection seam (Screen::SetPlatform) before the core screen init runs.

qor::ui::qurses

Screen
Window
Panel
Platform

qor::ui

Qurses