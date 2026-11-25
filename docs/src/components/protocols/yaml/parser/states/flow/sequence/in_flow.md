# in_flow

One `in-flow` production: the sequence's inner-context wrapper.

## Contract

- Maps the outer context to the grammar's inner context: FLOW-KEY for
  the key contexts (BLOCK-KEY, FLOW-KEY), FLOW-IN otherwise.
- Runs `ns-s-flow-seq-entries(n, inner)` as its only child.
