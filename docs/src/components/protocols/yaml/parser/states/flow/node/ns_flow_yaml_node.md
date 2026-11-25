# ns_flow_yaml_node

One `ns-flow-yaml-node(n,c)` production: alias, properties plus YAML
content, or YAML content.

## Contract

- The same dispatch shape as `ns-flow-node`, but the content side is
  `ns-flow-yaml-content` (plain only): JSON collections and quoted
  scalars are excluded from the YAML node form.
- Properties start: `c-ns-properties`, then `s-separate` plus content
  when a separator starts, otherwise the empty scalar applying the
  pending property through the env (D8).
- End-of-stream is a grammar error: the empty-node productions own that
  case.
