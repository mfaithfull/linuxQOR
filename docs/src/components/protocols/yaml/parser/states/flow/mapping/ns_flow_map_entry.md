# ns_flow_map_entry

One `ns-flow-map-entry(n,c)` production: the explicit (`?`) or implicit
entry dispatch.

## Contract

- `?` counts as the mapping-key indicator only when followed by white,
  a break, or end-of-stream; otherwise it starts plain content and the
  entry takes the implicit form.
- The explicit form commits the `?`, requires a separator to start
  (`s-separate` latches without one, D7), then runs
  `ns-flow-map-explicit-entry`.
- Everything else runs `ns-flow-map-implicit-entry`.
