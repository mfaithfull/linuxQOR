# ns_flow_pair

One `ns-flow-pair(n,c)` production: a single `? :`-style pair presented
as a one-pair mapping.

## Contract

- A `?` with the indicator guard runs `s-separate` (mandatory, D7) plus
  the reused `ns-flow-map-explicit-entry` production (D1), which covers
  `? : v`; otherwise `ns-flow-pair-entry`.
- The mapping is created at entry so the finish's wrap is always
  defined.
- On completion the state attaches `Wrap(map)` through the slot the
  parent pushed (the sequence's reused SeqItem slot, D4), popping
  nothing of its own.
