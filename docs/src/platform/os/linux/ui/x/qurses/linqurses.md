# linqor_qurses — the X11 backend

The `linqor_qurses` module is the X11 backend of the portable qurses screen
layer, ported from the PDCurses `x11` sources. It supplies the concrete
`Platform` implementation for the X11 window system and the Linux-specific
`qor::ui::Qurses` feature class, both living under `qor::ui::lin::x`.

## Contract

- The module has no public umbrella header. Its surface is consumed through the
  injection seam and the registered `qor::ui::Qurses` feature, never by
  including backend headers, so a caller never names a backend symbol directly.
- The backend implements the abstract `qor::ui::qurses::Platform` interface and
  installs its implementation into the `Screen` through the injection seam
  (`Screen::SetPlatform`). No factory symbol crosses the module boundary, so the
  portable core never links this backend.
- The backend's own support code lives in `qor::ui::lin::x::qurses` (the platform
  implementation, the module-internal X11 header, and the C scrollbar widget); the
  concrete feature class lives in `qor::ui::lin::x`, mirroring the Linux ui
  modules.
- References to core types (`Screen`, `Platform`, `chtype`, `attr_t`) resolve
  through a using-directive on `qor::ui::qurses`; the backend never redeclares a
  core type.
- The concrete feature registers itself in the type registry and defines
  `ImplementsQurses()` for the `QOR_LINQURSES` module interface, so
  `qor_pp_module_requires(Qurses)` resolves against this linked backend and fails
  to link when no backend is present.
- The backend links the X11 toolkit libraries it needs (X11, Xt, Xmu, Xpm, Xaw);
  the scrollbar widget is ported as C with its MIT X attribution kept.