# ns_flow_seq_entry

One `ns-flow-seq-entry(n,c)` production: a pair or a plain node entry.

## Contract

- `PairAhead` is a bounded, non-consuming peek (D2) that decides
  whether the entry matches `ns-flow-pair` (a `:` mapping-value
  following the implicit key, grammar 1064-1104) or is a plain
  `ns-flow-node`: it scans properties, aliases, quoted scalars, nested
  collections and plain text with line folding, and returns 1 (pair),
  0 (node, including scans that end on an unterminated node, which
  latch in the node branch, D7), or -1 (view ran out before the
  decision).
- The pair branch runs `ns-flow-pair`, which pushes its single-pair
  Mapping as the open container and on completion attaches Wrap(map)
  through the enclosing sequence's open container (D4).
