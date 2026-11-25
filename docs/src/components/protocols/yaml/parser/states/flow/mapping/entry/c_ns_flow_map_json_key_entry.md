# c_ns_flow_map_json_key_entry

One `c-ns-flow-map-json-key-entry(n,c)` production: a JSON node key
with the adjacent `:` value form.

## Contract

- The key/value frame machinery is inherited from
  `FlowKeyEntryFrameBase`; this class supplies the children.
- The key child is `c-flow-json-node(n,c)`; the value child is
  `c-ns-flow-map-adjacent-value` (the `:` glued to the key).
- The pair lands in the mapping the chain shares.
