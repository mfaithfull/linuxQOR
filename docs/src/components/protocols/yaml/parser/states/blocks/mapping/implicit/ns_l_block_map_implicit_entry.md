# ns_l_block_map_implicit_entry

One `ns-l-block-map-implicit-entry(n)` production: an implicit
block-mapping entry (key `:` value).

## Contract

- Key-form dispatch is a peek-only probe (D2/D3): the line's first
  `:` being the mapping-value indicator at offset 0 selects the
  empty-key alternative (`e-scalar` key), otherwise the implicit key
  production (`ns-s-block-map-implicit-key`).
- The pair is created and appended to the frame's mapping at entry;
  the key lands from the capture slot, then the entry's own MapPair
  slot is pushed for the value chain.
- The value runs `c-l-block-map-implicit-value`; the finish pops the
  entry's own slot.
