# l_block_map_explicit_value

One `l-block-map-explicit-value` production: the `:` of an explicit block
mapping pair (`?`-key form) followed by `s-l+block-node(n,BLOCK-OUT)`.

## Contract

- The `:` is consumed, then the value node is dispatched by a same-line probe
  (literal/folded header, properties-only line, flow node, or end-of-line)
  and, when the line ends, by a following-line probe that resolves the block
  collection or scalar at its own column.
- When the value opens with `c-ns-properties`, the properties land in the env
  and the node is handed over afterwards. If node content continues on the
  same line as the last property token (the cross-line-properties case), the
  in-line separator between the properties and the node is consumed by
  `s-separate` before `ns-flow-node` runs; `ns-flow-node` never skips a
  leading separator itself.
- Properties that end their line hand over through `s-l-comments` to the
  following content line; properties with no following node are a hard error.

## Decisions

- The same-line-continuation branch reuses the `s-separate` then
  `ns-flow-node` chain rather than pushing `ns-flow-node` directly, so a
  separator left unconsumed by the property production is always taken
  before the node (ImplementYamlReviewFixes, review 3.2 fix).
