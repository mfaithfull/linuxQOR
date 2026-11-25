# c_ns_flow_map_empty_key_entry

One `c-ns-flow-map-empty-key-entry(n,c)` production: `: value` with an
empty key.

## Contract

- The key/value frame machinery is inherited from
  `FlowKeyEntryFrameBase`; this class supplies the children.
- The key child is `e-node` (the empty node); the value child is
  `c-ns-flow-map-separate-value`.
- The direct frame runs: the value chain follows the key
  unconditionally.
- The pair lands in the mapping the chain shares, carrying the
  explicit-key state passed down from the entry chain.
