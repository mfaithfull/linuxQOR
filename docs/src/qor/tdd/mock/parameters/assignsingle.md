# parameters/assignsingle.h contract

One-position argument assignment, selected by the configured argument's wrapper type:

- A plain argument assigns nothing.
- `InParam<A>` writes the actual argument value into the pointed-to location — the test's
  variable receives what the mock was actually called with (capture).
- `OutParam<A>` writes the configured value into the actual argument, including through a
  pointer target — the mock's out-parameter receives the test's value.
- `assignTo(a, b)` is the named entry point used by the assigner walk.

Direction is the whole difference: In observes, Out imposes. Both wrappers derive from
`DontCare`, so both match any actual argument; the assignment rules at call time are what
give them their distinct roles.