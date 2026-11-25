# c_ns_flow_map_adjacent_value

One `c-ns-flow-map-adjacent-value(n,c)` production: the `:` glued
directly after a JSON key.

## Contract

- The value chain (separator, value node, attach) is inherited from
  `FlowValueChainBase`; this class supplies the `:` consumption.
- The `:` is committed with no plain-safe lookahead: `{"a":1}` is valid
  in the JSON key form.
