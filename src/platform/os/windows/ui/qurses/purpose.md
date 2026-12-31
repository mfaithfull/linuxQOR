Intends to provide the Windows console backend for the portable curses screen layer,
ported from the PDCurses wincon sources.

The backend owns the Windows console implementation of the abstract Platform interface
that the core screen drives: character output, keyboard input, colour, the clipboard,
and console resizing. WinConPlatform is the concrete Platform; the qor::ui::win::Qurses
feature is the Windows-specific implementation of the qor::ui::Qurses contract. It owns
the platform instance and installs it through the injection seam (Screen::SetPlatform)
before the core screen init runs, so the backend core types resolve through the
qor::ui::qurses namespace rather than being redeclared here.

qor::ui::win::qurses

WinConPlatform

qor::ui::win

Qurses