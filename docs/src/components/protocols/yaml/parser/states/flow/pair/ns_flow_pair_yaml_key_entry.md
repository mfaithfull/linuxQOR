# ns_flow_pair_yaml_key_entry

One `ns-flow-pair-yaml-key-entry(n,c)` production: the pair's YAML key
entry.

## Contract

- The key/value frame machinery is inherited from
  `FlowKeyEntryFrameBase`; this class supplies the children.
- The key child is `ns-s-implicit-yaml-key` (the pair key is the
  key-context implicit form); the value child is
  `c-ns-flow-map-separate-value`.
- The direct frame runs: the pair dispatch already established that a
  `:` follows the key, so the separate-value chain is pushed directly
  (it latches when the shape turns out wrong, D7).
- The key node attaches through the pair production's open mapping so
  its pending anchor/tag applies normally (D8); the pair lands in the
  single-pair mapping the pair production shares.
