# s_b_comment

State for the `s-b-comment` production: separator, comment text and
line break as one unit.

## Contract

- Commits exactly one whole comment-line unit and pops with SUCCESS.
- Unlike `l-comment` it imposes no line-start condition: the caller's
  context already fixed the separator.
- No complete unit at the read head is a grammar error; a partial unit at
  the buffer edge returns MORE_DATA.
