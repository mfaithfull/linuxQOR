# s_double_next_line

State for the `s-double-next-line` production: one continuation line of
a double-quoted scalar and the right-recursive continuation after it.

## Contract

- Consumes the break via `s-double-break`, then the optional
  `ns-double-char` plus its in-line run; when the optional group is
  absent the break ended the text and the state succeeds.
- The right-recursive alternative is taken by re-entering the same
  frame (bounded lookahead on the next flow break), so continuation
  depth does not grow the workflow stack.
- Trailing inline white before a non-break is preserved verbatim into
  the text (the `| s-white*` alternative).
