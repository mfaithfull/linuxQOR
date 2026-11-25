# ns_l_block_map_implicit_entry

One `ns-l-block-map-implicit-entry(n)` production: an implicit
block-mapping entry (key `:` value).

## Contract

- Key-form dispatch is a peek-only probe (D2/D3): the line's first
  `:` being the mapping-value indicator at offset 0 selects the
  empty-key alternative (`e-scalar` key), otherwise the implicit key
  production (`ns-s-block-map-implicit-key`).
- The pair is created and appended to the frame's mapping at entry;
  the key and value nodes attach through the open mapping, which
  routes them into the pair. The pair's key is not marked explicit:
  this is the implicit form.
- The value runs `c-l-block-map-implicit-value`; on finish the open
  mapping already holds the pair's key and value and the entry pops
  only its step.
