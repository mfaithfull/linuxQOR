# l_block_map_explicit_value

One `l-block-map-explicit-value(n)` production: the value of an
explicit block-mapping entry.

## Contract

- The entry proved the shape and consumed this line's s-indent(n); the
  front is the `:` and the commit is defensive.
- The node chain (properties, separator, node) is inherited from
  `BlockNodeChainBase` in BLOCK-OUT context.
- The value node attaches to the entry's Mapping open container, which
  fills the entry's Pair value; the view front ends at a content line
  start or end of stream.
