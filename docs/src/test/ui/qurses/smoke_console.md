# smoke_console

Windows-only live-console smoke: initscr against a real console, window creation and geometry, attributes, cell round-trip, wide output, refresh, and stdscr output/readback. Skips cleanly when stdin is not a console.

Installs WinConPlatform through the injection seam before Screen::InitScr — the QOR equivalent of the source's platform bootstrap — so the test does not depend on which platform a prior case injected. The handle is kept for process lifetime, as in backend_platform: a new_ref handle owns the object and Screen stores the raw pointer.