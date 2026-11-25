# s_double_escaped

State for the `s-double-escaped` production: a line break escaped by a
trailing backslash inside a double-quoted scalar.

## Contract

- Consumes inline white, the `\`, the following line break, the
  `l-empty(n,FLOW-IN)*` blank lines and the `s-flow-line-prefix(n)`
  (exactly `n` spaces plus optional inline white).
- Contributes nothing to the scalar text: the escaped break and the
  fold are removed entirely.
- A missing `\`, a missing break after it, or a continuation line under
  column `n` is a grammar error; phases are idempotent across
  MORE_DATA re-entries.
