# c_ns_flow_pair_json_key_entry

One `c-ns-flow-pair-json-key-entry(n,c)` production: the pair's JSON
key entry.

## Contract

- The key/value frame machinery is inherited from
  `FlowKeyEntryFrameBase`; this class supplies the children.
- The key child is `c-s-implicit-json-key` (the pair key is the
  key-context implicit form); the value child is
  `c-ns-flow-map-adjacent-value`.
- The direct frame runs: the JSON key form takes the `:` with no
  plain-safe lookahead.
- The pair lands in the single-pair mapping the pair production
  shares.
