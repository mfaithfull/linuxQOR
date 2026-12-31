# Window — the window model

`Window` owns its fields directly: geometry, attributes, background, mode
flags, cell rows, touch bookkeeping, and parent linkage. There is no C `_win`
struct and no `WINDOW*` handle registry — the factories return `Window`
pointers directly.

## Contract

- Factories create windows tracked by the screen: `Create` for a standalone
  window, `CreateSub` for a subwindow, `CreateDer` for a derived window, and
  `CreateDup` for a duplicate. `CreateDetached` builds a window without a live
  screen, for the headless tests.
- A subwindow shares the parent's cell rows, so its writes are visible through
  the parent. `Parent()` exposes the parent window, or null when there is none.
- Touch bookkeeping drives redraw: the touch operations mark regions dirty and
  the refresh operations render them; the scroll region is bounded by the
  window's top and bottom margins.
- `Screen` is a friend: the window model reaches `Screen` state (the window-id
  counter, the standard and cursor windows) directly.
- Each window carries a stable id assigned by the screen; an id of 0 means no
  parent.