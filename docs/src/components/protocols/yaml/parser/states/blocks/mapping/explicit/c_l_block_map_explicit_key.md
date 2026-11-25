# c_l_block_map_explicit_key

One `c-l-block-map-explicit-key(n)` production: the explicit key of a
block-mapping entry.

## Contract

- The entry dispatcher proved the `?` and its white/EOL/EOS lookahead;
  the `?` commit here is defensive.
- The node chain (properties, separator, node) is inherited from
  `BlockNodeChainBase` in BLOCK-OUT context.
- The key node attaches to the entry's Mapping open container, which
  fills the entry's Pair key; the view front ends at a content line
  start or end of stream.
