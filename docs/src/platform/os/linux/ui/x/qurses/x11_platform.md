# X11Platform — the X11 window-system platform

`X11Platform` is the `linqor_qurses` backend's implementation of the abstract
`qor::ui::qurses::Platform` interface, ported from the PDCurses `x11` platform
layer. It drives the X11 window system through the Xt toolkit: character output,
keyboard input, color, the clipboard, the scrollbar widget, cursor state, and
window resizing.

## Contract

- `X11Platform` implements every pure-virtual operation of `Platform`. The
  scrollbar operations and the clipboard, blink, bold, and title operations are
  overridden here because the X11 window system supports them.
- The instance holds a reference to the `Screen` it serves. Construction binds
  that reference only; it does not install the platform. Installation happens
  through the injection seam when the concrete `qor::ui::lin::x::Qurses` feature
  calls `Screen::SetPlatform`, so the platform never reaches into the screen's
  private state itself.
- The concrete feature keeps the instance alive for the lifetime of the screen,
  so the `Screen`'s non-owning platform pointer stays valid until shutdown.
- The X11 state this platform reads and writes — the application data, the Xt
  application context, the top-level and drawing widgets, the graphics contexts,
  the color table, and the font metrics — is module-internal to `linqor_qurses`
  and is declared in the internal X11 header rather than exported.
- The saved-args hook (`pdc_saved_argc` / `pdc_saved_argv` / `pdc_set_args`) is
  kept with its defaults; the screen opens through the Xt application resources,
  and command-line resource overrides are not wired in this first port.