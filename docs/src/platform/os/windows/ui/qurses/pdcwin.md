# pdcwin.h — the module-internal console header

`pdcwin.h` is the shared internal header of the `winqor_qurses` module. It
declares the Win32 console globals and the color record the ported wincon sources
use, and it is module-internal: nothing outside `winqor_qurses` includes it.

## Contract

- The header is internal to the backend module. It is not part of any public
  surface and is not folded into `wincon_platform.h`; the ported wincon sources
  include it directly.
- It fixes the console compilation environment before pulling `<windows.h>`:
  secure-CRT deprecation warnings are suppressed, Unicode is enabled, and the
  lean-and-mean Win32 subset is selected.
- It declares the process-wide console state the backend shares across translation
  units: the color table, the output and input console handles, the quick-edit and
  last-blink flags, the real and ANSI cursor stores, the saved foreground,
  background, and underline attributes, and the ConEmu, Windows-Terminal, and
  ANSI detection flags.
- The color record and the table extent come from the core internals, so the
  backend's color model stays consistent with the portable core rather than
  defining its own.
- These globals are owned by the backend; the `WinConPlatform` implementation
  initializes and reads them as the console is opened, resized, and torn down.