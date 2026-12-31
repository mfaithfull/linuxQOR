# Platform — the backend interface

`Platform` is the abstract interface every qurses backend implements. The core
defines the operations a backend must provide; a backend module supplies a
concrete implementation and installs it into the `Screen` through the injection
seam. The core never links a backend, so no factory symbol crosses the module
boundary.

## Contract

- The pure-virtual operations cover the screen lifecycle (open, close, free),
  cursor positioning and line output, screen update, resize, terminal-mode
  save and restore, keyboard input and flushing, mouse presence and state,
  color capability and content, the bell, cursor visibility, terminal geometry,
  and the system name. A backend must implement all of them.
- Backend-specific operations — clipboard, blink/bold/title, and scrollbars —
  carry no-op defaults, so a backend that does not support a feature, and the
  headless `NullPlatform` test double, compile without overrides. The defaults
  report failure or do nothing rather than trapping.
- A `Platform` instance outlives the `Screen` that uses it: the `Screen` holds
  a non-owning pointer installed via `Screen::SetPlatform`, so the backend keeps
  the instance alive for the lifetime of the screen.
- Backends derive from this interface and register their concrete
  `qor::ui::Qurses` feature class in their own module; the framework module
  declares `ImplementsQurses()` but does not define it, so
  `qor_pp_module_requires(Qurses)` resolves against the linked backend.