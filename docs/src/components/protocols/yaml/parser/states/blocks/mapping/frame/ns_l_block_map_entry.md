# ns_l_block_map_entry

One `ns-l-block-map-entry(n)` production: the block-mapping entry
dispatcher.

## Contract

- The `?` explicit form needs its white/EOL/EOS lookahead (the same
  shape the frame loop proved); `?`content is a plain implicit key.
- The explicit form runs `c-l-block-map-explicit-entry`, everything
  else `ns-l-block-map-implicit-entry`.
