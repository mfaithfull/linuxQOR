# When contract

The instant an issue was raised.

## What it is

`When` captures a single `std::chrono::time_point` from the
high-resolution clock, taken at construction. Because a derived issue
constructs its `When` during construction, before any handling, the
stamp records the moment of the raise — not the moment of handling or
reporting.

## Contract

- The time point is fixed at construction and never updated: there is no
  setter, and copy and assignment duplicate the captured instant.
- A `When` can be constructed from a reference to another `When`,
  copying its instant — the path the issue copy constructor uses.
- `TimePoint()` returns the captured instant by value.

## Assumptions of callers

- The clock is the platform's high-resolution clock; its epoch,
  resolution and monotonicity are whatever the platform provides.
- Nothing here converts to wall-clock or calendar time. Callers that
  need dates bring their own conversion; the instant is for ordering
  and measuring elapsed time between raises.