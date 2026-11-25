# ns_plain_multi_line

State for the multi-line form of `ns-plain(n,c)`: a plain scalar that
may continue across folded lines.

## Contract

- Parses the first line, then takes an `s-ns-plain-next-line` frame
  only while a bounded lookahead proves the fold is followed by a
  continuation character at column `n`; otherwise the fold belongs to
  the parent and the scalar ends.
- A document marker (`---`/`...` followed by white, break or EOS) on
  the next line is c-forbidden and ends the scalar before it.
- Continuation is a re-entering loop, not nested frames, so scalar
  length does not grow the workflow stack.
