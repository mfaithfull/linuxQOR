# ns_flow_map_yaml_key_entry

One `ns-flow-map-yaml-key-entry(n,c)` production: a YAML node key with
the separated `: ` value form.

## Contract

- The key/value frame machinery is inherited from
  `FlowKeyEntryFrameBase`; this class supplies the children.
- The key child is `ns-flow-yaml-node(n,c)`; the value child is
  `c-ns-flow-map-separate-value`.
- The pair lands in the mapping the chain shares.
