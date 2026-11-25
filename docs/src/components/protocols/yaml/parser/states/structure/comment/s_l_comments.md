# s_l_comments

State for the `s-l-comments` production: the greedy run of comment
units that follows a token or directive.

## Contract

- Commits every complete comment-line unit at the read head, then pops
  with SUCCESS at the first content line or end of input; the run may be
  empty.
- An empty run is legal only at column 0 (the `<start-of-line>`
  alternative); elsewhere, with no unit matched, the production has no
  match and the input is a grammar error.
- A partial unit at the buffer edge returns MORE_DATA and the run
  resumes where it stopped (idempotent re-entry).
