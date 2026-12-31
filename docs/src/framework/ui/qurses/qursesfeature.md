# Qurses — the screen lifecycle feature

`qor::ui::Qurses` is the `app::IFeature` that drives the screen lifecycle over
the injection seam, mirroring `qor::ui::Terminal`. The framework module declares
the feature and the `ImplementsQurses()` marker; each platform backend defines
the marker and supplies the concrete feature class.

## Contract

- `Setup()` is the injection point: the backend's concrete class installs its
  `Platform` (`Screen::SetPlatform`) before the core screen init runs. The base
  `Setup()` runs `Screen::InitScr()`, which throws `qor::Serious` when no
  platform was installed — the error propagates to the issue handler rather than
  exiting the process.
- `Shutdown()` ends the screen only while it is alive (`EndWin()`), so shutting
  down an unstarted or already-ended screen is a no-op.
- The capability queries `HasResize()`/`HasColor()`/`HasClipboard()`/`HasWide()`
  are virtual and answered per backend; the framework base answers false. The
  ported testcurs demo gates its menu entries on these runtime queries instead
  of the `PDCURSES`/`XCURSES`/`A_COLOR` preprocessor defines, so the
  cross-platform example stays honest about what each backend supports.
- `ImplementsQurses()` is declared with the `QOR_QURSES` module interface but
  defined by no framework source; each backend defines it via
  `qor_pp_module_provide`, so `qor_pp_module_requires(Qurses)` in an app or test
  resolves against the linked backend and fails to link when no backend is
  present.
- The feature carries a GUID and an `ExternalFactory` declaration mirroring the
  `Terminal` feature; platform backends register concrete derived classes
  through the type registry.