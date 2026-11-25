# l_comment

State for the `l-comment` production: one complete comment or blank
line, separator included.

## Contract

- Commits exactly one whole comment-line unit (separator, optional
  comment text, line break) and pops with SUCCESS.
- The unit's inline separator must be non-empty or the unit must start at
  column 0: the `s-separate-in-line` alternative is enforced, so an
  indented bare comment is a grammar error.
- No complete unit at the read head is a grammar error; a partial unit at
  the buffer edge returns MORE_DATA.
