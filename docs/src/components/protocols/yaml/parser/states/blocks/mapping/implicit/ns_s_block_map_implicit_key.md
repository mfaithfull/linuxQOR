# ns_s_block_map_implicit_key

One `ns-s-block-map-implicit-key` production: the implicit key of a
block-mapping entry.

## Contract

- A bounded property-skipping selector (as in the flow implicit
  entries, peek only, D2) chooses the key form: a JSON content start
  directly or behind the property tokens runs
  `c-s-implicit-json-key(BLOCK_KEY)`, otherwise
  `ns-s-implicit-yaml-key(BLOCK_KEY)`.
- The key node attaches to the entry's Mapping open container, which
  fills the entry's Pair key.
