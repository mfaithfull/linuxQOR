# ns_flow_pair

One `ns-flow-pair(n,c)` production: a single `? :`-style pair presented
as a one-pair mapping.

## Contract

- A `?` with the indicator guard runs `s-separate` (mandatory, D7) plus
  the reused `ns-flow-map-explicit-entry` production (D1), which covers
  `? : v`; otherwise `ns-flow-pair-entry`.
- The mapping is created at entry, marked with the flow form, and
  pushed on the env's open-container stack so the entry's key/value
  nodes land in it; creating it at entry keeps the finish's wrap
  always defined.
- On completion the state pops its own open container, then attaches
  `Wrap(map)` through the parent's open container (D4).
