# core_conversion_console

Windows-only console conversion lifecycle: mode save/restore round-trip across a geometry mutation (the small ModeState save, never a whole-screen copy), input smoke (ungetch round-trip, timeout/nodelay returning ERR before the platform read), rendering smoke (wnoutrefresh/doupdate/wrefresh/redrawwin touch-state flow), QPD v1 scr_dump/scr_restore serialization, and the endwin lifecycle (def_prog_mode/endwin/reset_prog_mode).

Skips cleanly when stdin is not a console. Installs WinConPlatform through the injection seam before Screen::InitScr, as smoke_console does.