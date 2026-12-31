# Screen — the process-wide screen state

`Screen` owns the process-wide curses state: the standard and cursor windows,
terminal geometry, terminal-mode, color, mouse and ripoffline state, and the
injected `Platform`. There is one `Screen` per process.

## Contract

- `Get()` returns the single static instance. `InitScr()` drives initialization
  and returns the live screen; it is idempotent while the screen is alive — a
  second call returns the existing screen without re-opening the platform.
- The platform is injected, not linked. The backend installs its implementation
  with `SetPlatform()` before `InitScr()` runs. `InitScr()` throws
  `qor::Serious` when no platform was injected, and throws `qor::Serious` when
  the platform's `scr_open()` fails — a failed screen init is fatal and
  propagates to the issue handler rather than exiting the process.
- `platform()` reads the injected pointer; `ensure_platform()` accounts for the
  injected-null case by throwing `qor::Serious`. Code that may run before
  injection uses `ensure_platform()`.
- `alive()` reports whether the screen is live. `EndWin()` closes the platform
  screen and marks it not alive. The `qor::ui::Qurses` feature drives this
  lifecycle through `Setup()`/`Shutdown()`.
- `StdScr()`/`CursCr()` expose the standard and cursor windows. `Window` is a
  friend, so the window model reaches `Screen` state directly.
- Screen state lives in `Screen`'s direct members; there is no C `SCREEN` struct
  and no C-linkage global screen state.