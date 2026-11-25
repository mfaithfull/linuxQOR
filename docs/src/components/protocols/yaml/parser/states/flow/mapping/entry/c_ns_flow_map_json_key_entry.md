# c_ns_flow_map_json_key_entry

One `c-ns-flow-map-json-key-entry(n,c)` production: a JSON node key
with the adjacent `:` value form.

## Contract

- The key/value frame machinery is inherited from
  `FlowKeyEntryFrameBase`; this class supplies the children.
- The key child is `c-flow-json-node(n,c)`; the value child is
  `c-ns-flow-map-adjacent-value` (the `:` glued to the key).
- The dispatched frame runs: after the key, the optional separator and
  the `:` decide between the adjacent-value chain and the `e-node`
  empty-value alternative; the JSON-style `:v` with no separator is
  valid here, unlike the separate-value chain.
- The pair lands in the mapping the chain shares, carrying the
  explicit-key state passed down from the entry chain.
