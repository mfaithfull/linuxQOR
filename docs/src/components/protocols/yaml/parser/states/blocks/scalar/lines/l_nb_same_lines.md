# l_nb_same_lines

One `l-nb-same-lines(n)` production: leading blank lines plus one run
of same-kind block-scalar lines.

## Contract

- Every leading blank line (l-empty(n,BLOCK-IN)*) contributes one line
  feed to the text.
- The run type is chosen by the first text line: s-white at column n
  selects the spaced run (`l-nb-spaced-lines`), otherwise the folded
  run (`l-nb-folded-lines`); the pusher proved one of the two follows.
