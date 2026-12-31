# Qurses — the Windows console screen feature

`qor::ui::win::Qurses` is the Windows-specific implementation of the
`qor::ui::Qurses` screen-lifecycle feature, mirroring `qor::ui::win::Terminal`.
It is the concrete feature class the `winqor_qurses` module registers, and it is
the injection point that installs the Windows console platform.

## Contract

- `Setup()` is the injection point: it obtains the process-wide `Screen`
  singleton, constructs the backend's `WinConPlatform`, installs it through
  `Screen::SetPlatform`, and only then runs the base `qor::ui::Qurses::Setup()`,
  which runs the core screen init. Installing before the base init is what lets
  the core find a platform instead of throwing.
- The feature owns its platform instance for the lifetime of the screen, so the
  `Screen`'s non-owning platform pointer stays valid until shutdown.
- `Shutdown()` defers to the base feature, which ends the screen only while it is
  alive, so shutting down an unstarted or already-ended screen is a no-op.
- The capability queries answer per the Windows console: resize, color,
  clipboard, and wide-character support are all reported true, so the ported
  testcurs demo gates its menu entries on them honestly.
- The class carries no new GUID. It rides the base `qor::ui::Qurses` GUID and
  factory declaration and registers through the type registry as the concrete
  implementation of `qor::ui::Qurses`.