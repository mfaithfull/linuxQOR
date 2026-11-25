# ns_flow_pair_yaml_key_entry

One `ns-flow-pair-yaml-key-entry(n,c)` production: the pair's YAML key
entry.

## Contract

- The key/value frame machinery is inherited from
  `FlowKeyEntryFrameBase`; this class supplies the children.
- The key child is `ns-s-implicit-yaml-key` (the pair key is the
  key-context implicit form); the value child is
  `c-ns-flow-map-separate-value`.
- The key node attaches through the throwaway capture slot so its
  pending anchor/tag applies normally (D8); the pair lands in the
  single-pair mapping the pair production shares.
