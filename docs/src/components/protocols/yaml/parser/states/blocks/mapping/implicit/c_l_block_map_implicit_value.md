# c_l_block_map_implicit_value

One `c-l-block-map-implicit-value(n)` production: the value after an
implicit block-mapping key.

## Contract

- The implicit key production stopped at the `:` with its inline
  separator consumed; the `:` commit here is defensive.
- The node chain (properties, separator, node) is inherited from
  `BlockNodeChainBase` in BLOCK-OUT context.
- The value node attaches to the entry's Mapping open container, which
  fills the entry's Pair value; the view front ends at a content line
  start or end of stream.
