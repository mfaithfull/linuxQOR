# s_single_next_line

State for the `s-single-next-line` production: one continuation line of
a single-quoted scalar and the right-recursive continuation after it.

## Contract

- Consumes the break and line prefix via `s-flow-folded`, folds it to
  one space plus one line feed per blank line, then the optional
  `ns-single-char` plus its in-line run; an absent optional group means
  the break ended the text.
- The right-recursive alternative is taken by re-entering the same
  frame, so continuation depth does not grow the workflow stack.
- Trailing inline white before a non-break is preserved verbatim (the
  `| s-white*` alternative); no escaped-break branch exists here.
