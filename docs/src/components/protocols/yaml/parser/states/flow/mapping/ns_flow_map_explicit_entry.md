# ns_flow_map_explicit_entry

One `ns-flow-map-explicit-entry(n,c)` production: the entry after the
`?` indicator and its separator.

## Contract

- When the next char is a collect-entry `,` or the mapping end `}`, the
  entry is the `e-node e-node` null-key, null-value pair: the key
  `e-node` attaches into the capture slot, the value `e-node` into the
  pair itself (D4).
- Otherwise the explicit key carries a value-less entry through
  `ns-flow-map-implicit-entry`.
- The pair lands in the mapping the chain shares.
