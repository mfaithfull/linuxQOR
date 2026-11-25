# c_s_implicit_json_key

One `c-s-implicit-json-key` production: a JSON node key plus an optional
in-line separator.

## Contract

- The key is a `c-flow-json-node(n=0, ctx)`: the JSON node's own
  properties/separator discipline applies, but no line-crossing
  separator is allowed inside the key.
- An optional `s-separate-in-line` follows the key.
- The grammar's 1024-character ceiling is enforced over everything the
  production commits; exceeding it is a grammar error.
