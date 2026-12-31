# WinConPlatform — the Windows console platform

`WinConPlatform` is the `winqor_qurses` backend's implementation of the abstract
`qor::ui::qurses::Platform` interface, ported from the PDCurses `wincon` platform
layer. It drives the Windows console: character output, keyboard input, color,
the clipboard, cursor state, and console resizing.

## Contract

- `WinConPlatform` implements every pure-virtual operation of `Platform`. The
  backend-specific operations that carry no-op defaults in the interface
  (clipboard, blink, bold, title) are overridden here because the Windows console
  supports them.
- The instance holds a reference to the `Screen` it serves. Construction binds
  that reference only; it does not install the platform. Installation happens
  through the injection seam when the concrete `qor::ui::win::Qurses` feature
  calls `Screen::SetPlatform`, so the platform never reaches into the screen's
  private state itself.
- The concrete feature keeps the instance alive for the lifetime of the screen,
  so the `Screen`'s non-owning platform pointer stays valid until shutdown.
- The console state this platform reads and writes — the output and input
  handles, the color table, the cursor store, and the terminal-mode flags — is
  module-internal to `winqor_qurses` and is declared in the internal console
  header rather than exported.