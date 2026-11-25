# s_double_break

State for the `s-double-break` production: the break between two lines
of a double-quoted scalar.

## Contract

- Demands a flow break at column `n` and dispatches the branch: an
  escaped line break runs `s-double-escaped` and contributes nothing to
  the text; a plain break runs `s-flow-folded` and folds to one space
  plus one line feed per blank line.
- No break where one is demanded is a grammar error.
- The branch is chosen by bounded lookahead before anything is consumed.
