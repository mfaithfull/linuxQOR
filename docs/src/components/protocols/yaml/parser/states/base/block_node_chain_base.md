# block_node_chain_base

Cross-folder base owning the absorbed `s-l+block-indented` /
`s-l+block-node` node chain shared by the four block entry states
(`c-l-block-map-explicit-key`, `l-block-map-explicit-value`,
`c-l-block-map-implicit-value`, `c-l-block-seq-entry`).

## Contract

- The leaf owns phase 0 (its entry indicator: `?`, `:`, or `-`); the base
  owns phases 1-9: same-line dispatch, following-line dispatch after
  `s-l-comments`, block-scalar header handoff, the `s-separate` +
  `ns-flow-node` tail, and the `c-ns-properties` branches.
- `RunNodeChain` returns true when a child was pushed or the view is short
  (the leaf reports `MORE_DATA`), false when the node completed (the leaf
  reports `SUCCESS` and pops its step). The base pushes and pops no open
  container: the node attaches to the innermost open container, the
  entry's frame.
- The context rule is carried by `ctx`: in BLOCK-OUT a following block
  sequence may sit at the entry's own column n (`seq-space(n,BLOCK-OUT)`),
  in BLOCK-IN following content must sit deeper than n. The same predicate
  decides the empty-node branch and the properties-line throw.
- `allowCompact` enables the same-line compact sequence/mapping branches;
  the implicit-key value production has no compact branch (its compact
  forms belong to the sequence entry's `s-l+block-indented`), so its
  sequence- and map-shaped same-line content flows to the node branch.
- `label` names the production in the properties throws; the entry-indicator
  throws stay in the leaf.

## Decisions

- The four leaves carried byte-identical chains except for the context, the
  compact branches, and the error labels; the base is the frozen union of
  them (ImplementYamlReviewFixes, review 2.1 factor), so behaviour did not
  change and the fixture bar is the regression record.
