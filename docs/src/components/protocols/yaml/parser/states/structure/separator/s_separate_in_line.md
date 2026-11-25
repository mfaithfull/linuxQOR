# s_separate_in_line

State for the `s-separate-in-line` production: inline white within one
line.

## Contract

- Commits the inline white run at the read head and pops with SUCCESS.
- A zero-width match is legal only at column 0 (the
  `<start-of-line>` alternative); elsewhere an empty run is a grammar
  error.
- Never crosses a line break: the run stops at the break or end of
  input.
