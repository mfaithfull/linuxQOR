# s_ns_plain_next_line

State for the `s-ns-plain-next-line(n,c)` production: one folded
continuation line of a plain scalar.

## Contract

- Demands a flow break, consumes it and the line prefix via
  `s-flow-folded`, folds it to one space plus one line feed per blank
  line, then consumes the continuation plain character and the rest of
  the line.
- The continuation character may not be a `#` introduced by the fold:
  the break is not an ns-char, so a comment cannot start a
  continuation line.
- A missing break or missing continuation character is a grammar error;
  the caller only enters this state when the continuation is provable.
