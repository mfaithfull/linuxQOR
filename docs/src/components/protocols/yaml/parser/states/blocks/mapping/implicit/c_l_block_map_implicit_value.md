# c_l_block_map_implicit_value

One `c-l-block-map-implicit-value` production: the `:` of an implicit block
mapping pair followed by `s-l+block-node(n,BLOCK-OUT)`. The implicit key has
already been read and stopped at the `:`; this state consumes the value side.

## Contract

- The `:` is consumed defensively; the value node is dispatched by a
  same-line probe (literal/folded header, properties-only line, flow node,
  or end-of-line) and, when the line ends, by a following-line probe that
  resolves the block collection or scalar at its own column.
- A block sequence following the value may sit at the mapping's own column
  (`s-l+seq-space(n,BLOCK-OUT)`); a block mapping only at the one deeper
  column. A value never continues onto the first following line - it starts
  fresh.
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
