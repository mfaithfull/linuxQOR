# c_nb_comment_text

State for the `c-nb-comment-text` production: `#` followed by the
non-break character run of the comment body.

## Contract

- Demands `#` at the read head and commits it plus every following
  `nb-char`, stopping at the line break or end of input without consuming
  either.
- A missing `#` is a grammar error; end of input before the `#` is a
  grammar error too (the caller must not enter this state at EOS).
- The comment body is consumed, never retained: comments carry no value.
