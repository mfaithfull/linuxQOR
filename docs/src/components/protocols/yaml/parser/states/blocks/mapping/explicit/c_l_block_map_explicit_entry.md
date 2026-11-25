# c_l_block_map_explicit_entry

One `c-l-block-map-explicit-entry(n)` production: an explicit
block-mapping entry (`?` key, optional `:` value).

## Contract

- The pair is created and appended to the frame's mapping at entry;
  the key node attaches through the throwaway capture slot so its
  pending properties apply (D8).
- The value decision is a peek-only probe (no commit on MORE_DATA, so
  the phase stays idempotent, D3): the capture slot pop and the own
  slot push happen only once the probe has proved.
- A proved value consumes the following line's s-indent(n) and runs
  `l-block-map-explicit-value`; otherwise the value is the empty node
  (`e-node`).
- The finish pops the entry's own slot.
