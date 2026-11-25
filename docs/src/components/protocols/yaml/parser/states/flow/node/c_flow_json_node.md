# c_flow_json_node

One `c-flow-json-node(n,c)` production: optional properties plus JSON
content.

## Contract

- Properties start: `c-ns-properties`, then a mandatory `s-separate`
  (the grammar only applies properties with a separator in front of the
  JSON content; latching without one is the strict route, D7), then
  `c-flow-json-content`.
- A JSON content start with no properties runs `c-flow-json-content`
  directly.
- Any other start, or end-of-stream, is a grammar error.
