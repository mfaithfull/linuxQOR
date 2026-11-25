# s_flow_folded

State for the `s-flow-folded(n)` production: the break, blank lines and
flow line prefix joining two lines inside a flow collection.

## Contract

- Commits optional inline white that must end at a line break, then every
  following complete blank line (FLOW_IN context), then the
  `s-flow-line-prefix(n)`: exactly `n` spaces plus optional inline white.
- Anything other than white-then-break at the read head is a grammar
  error; the prefix scan is idempotent across MORE_DATA re-entries.
- The state consumes the fold entirely; the caller resumes directly at
  the next flow content.
