# b_l_folded

State for the `b-l-folded(n,c)` production: a line break plus the
trailing blank lines it folds.

## Contract

- Commits one line break, then greedily commits every following complete
  blank line of the context; with no blank lines the result is exactly
  `b-as-space`.
- Blank-line acceptance is context- and `n`-bounded (the caller's
  indentation column and flow/block context decide which lines count).
- A missing break is a grammar error; a partial break or blank line at
  the buffer edge returns MORE_DATA and re-entry continues the greedy
  scan (idempotent phases).
