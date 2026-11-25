# c_flow_json_content

One `c-flow-json-content(n,c)` production: the JSON collection or
quoted-scalar content.

## Contract

- Dispatches on the start char: `[` to `c-flow-sequence`, `{` to
  `c-flow-mapping`, `'` to `c-single-quoted`, `"` to `c-double-quoted`.
- Any other start is a grammar error: the plain and alias forms belong
  to the YAML content productions, not here.
