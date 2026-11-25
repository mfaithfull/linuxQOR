# ns_flow_map_explicit_entry

One `ns-flow-map-explicit-entry(n,c)` production: the entry after the
`?` indicator and its separator.

## Contract

- When the next char is a collect-entry `,` or the mapping end `}`, the
  entry is the `e-node e-node` null-key, null-value pair: the pair is
  created and appended with the explicit-key flag set, and both
  `e-node`s attach through the open mapping into the pair (D4).
- Otherwise the entry runs through `ns-flow-map-implicit-entry`,
  passing the explicit-key state down so the chosen key entry marks
  its pair explicit and retains the key node (D1 reuse).
- The pair lands in the mapping the chain shares; that mapping is the
  open container routing the key and value nodes into the pair.
