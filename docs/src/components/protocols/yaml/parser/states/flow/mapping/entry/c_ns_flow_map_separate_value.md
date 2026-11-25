# c_ns_flow_map_separate_value

One `c-ns-flow-map-separate-value(n,c)` production: the `: ` value
after a separator.

## Contract

- The value chain (separator, value node, attach) is inherited from
  `FlowValueChainBase`; this class supplies the `:` consumption.
- The `:` is committed only when the char behind it is not
  `ns-plain-safe(c)` (flow indicators excluded in the flow contexts):
  a plain-safe follower means the `:` can only belong to a plain
  scalar, so this production latches as a grammar error (D7).
