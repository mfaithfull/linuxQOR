# qurses.h — the portable curses surface

The umbrella header of the `qor_qurses` module. Including it pulls the whole
portable public surface — character and key types, the `Platform` interface,
the `Screen` singleton, the `Window` model and panels — into
`qor::ui::qurses`.

## Contract

- One include gives the complete portable surface. A caller that needs only a
  slice may include the narrower headers directly (`chtype.h`, `keys.h`,
  `mouse.h`, `acs.h`, `version.h`, or the core headers) instead.
- Everything the header exposes lives in `qor::ui::qurses`. The module never
  links a platform backend: a backend supplies a `Platform` implementation
  through the injection seam (see `core/platform.md` and `core/screen.md`), so
  no backend symbol is required to use the surface.
- There is one screen per process. Screen creation goes through the `Screen`
  singleton lifecycle (`Screen::InitScr`/`Screen::Get`), driven by the
  `qor::ui::Qurses` feature, not through named terminal constructors.
- The header declares no lifecycle entry points of its own; it re-exports the
  core surface so callers do not have to know which core header declares what.