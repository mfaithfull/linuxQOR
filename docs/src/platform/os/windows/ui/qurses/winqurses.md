# winqor_qurses — the Windows console backend

The `winqor_qurses` module is the Windows backend of the portable qurses screen
layer, ported from the PDCurses `wincon` sources. It supplies the concrete
`Platform` implementation for the Windows console and the Windows-specific
`qor::ui::Qurses` feature class, both living under `qor::ui::win`.

## Contract

- The module has no public umbrella header. Its surface is consumed through the
  injection seam and the registered `qor::ui::Qurses` feature, never by
  including backend headers, so a caller never names a backend symbol directly.
- The backend implements the abstract `qor::ui::qurses::Platform` interface and
  installs its implementation into the `Screen` through the injection seam
  (`Screen::SetPlatform`). No factory symbol crosses the module boundary, so the
  portable core never links this backend.
- The backend's own support code lives in `qor::ui::win::qurses` (the platform
  implementation and the module-internal console header); the concrete feature
  class lives in `qor::ui::win`, mirroring `qor::ui::win::Terminal`.
- References to core types (`Screen`, `Platform`, `chtype`, `attr_t`) resolve
  through a using-directive on `qor::ui::qurses`; the backend never redeclares a
  core type.
- The concrete feature registers itself in the type registry and defines
  `ImplementsQurses()` for the `QOR_WINQURSES` module interface, so
  `qor_pp_module_requires(Qurses)` resolves against this linked backend and fails
  to link when no backend is present.
- This first port keeps direct Win32 calls in the console layer and drops the
  legacy `HAVE_NO_INFOEX` fallback, so the Console Ex functions bind statically
  from the SDK rather than resolving at runtime.