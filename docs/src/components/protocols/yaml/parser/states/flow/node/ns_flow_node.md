# ns_flow_node

One `ns-flow-node(n,c)` production: alias, properties plus content, or
content.

## Contract

- An alias start runs `c-ns-alias-node`; the node is complete when the
  alias resolves.
- Properties start: `c-ns-properties`, then `s-separate` plus
  `ns-flow-content` when a separator starts, otherwise the empty scalar
  (which applies the pending property through the env, D8).
- Otherwise `ns-flow-content` directly.
- End-of-stream is a grammar error: the empty-node productions own that
  case.
