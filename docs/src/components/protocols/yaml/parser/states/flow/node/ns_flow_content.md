# ns_flow_content

One `ns-flow-content(n,c)` production: JSON or YAML content.

## Contract

- A JSON content start selects `c-flow-json-content`, anything else
  `ns-flow-yaml-content`.
- Neither content production matches end-of-stream: the empty-node
  (`e-node`) productions own that case, so EOS here is a grammar error.
