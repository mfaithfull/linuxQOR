# c_l_block_map_explicit_entry

One `c-l-block-map-explicit-entry(n)` production: an explicit
block-mapping entry (`?` key, optional `:` value).

## Contract

- The pair is created and appended to the frame's mapping at entry and
  its key is marked explicit, so a round-trip can restore the `?`
  form.
- The key node attaches through the open mapping so its pending
  properties apply (D8).
- The value decision is a peek-only probe (no commit on MORE_DATA, so
  the phase stays idempotent, D3).
- A proved value consumes the following line's `s-indent(n)` and runs
  `l-block-map-explicit-value`; otherwise the value is the empty node
  (`e-node`).
- On finish the open mapping already holds the pair's key and value
  and the entry pops only its step.
