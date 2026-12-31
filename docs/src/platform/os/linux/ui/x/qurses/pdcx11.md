# pdcx11.h — the module-internal X11 header

`pdcx11.h` is the shared internal header of the `linqor_qurses` module. It
declares the X11/Xt globals, the application-data record, and the backend helper
declarations the ported x11 sources use, and it is module-internal: nothing
outside `linqor_qurses` includes it.

## Contract

- The header is internal to the backend module. It is not part of any public
  surface and is not folded into `x11_platform.h`; the ported x11 sources include
  it directly.
- It pulls the X11 and Xt headers the backend needs, plus the core internals for
  the shared constants and types.
- It declares the process-wide X11 state the backend shares across translation
  units: the color table, the input context, the application-data record, the Xt
  application context, the top-level and drawing widgets, the graphics contexts,
  the font metrics and dimensions, and the blink, window-entry, resize, and
  cursor-visibility flags.
- It declares the application-data record that carries the per-application X11
  resources (colors, fonts, cursor, blink rates, scrollbar width).
- It declares the backend-internal helper functions (cursor display, blink,
  keyboard setup, redraw) that the backend translation units own and reach across
  TUs through these declarations.
- These globals are owned by the backend; the `X11Platform` implementation
  initializes and reads them as the X11 screen is opened, resized, and torn down.