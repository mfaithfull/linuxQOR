# ns_s_implicit_yaml_key

One `ns-s-implicit-yaml-key` production: a YAML node key plus an
optional in-line separator.

## Contract

- The key is an `ns-flow-yaml-node(n=0, ctx)`: no line-crossing
  separator inside an implicit key.
- An optional `s-separate-in-line` follows the key.
- The grammar's 1024-character ceiling is measured over everything the
  production commits (properties and content included); exceeding it is
  a grammar error.
