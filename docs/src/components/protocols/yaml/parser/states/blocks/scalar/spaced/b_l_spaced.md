# b_l_spaced

One `b-l-spaced(n)` production: the join break plus the blank lines
before a spaced block-scalar line.

## Contract

- The join break enters the text as one line feed (b-as-line-feed).
- Every following complete blank line of at most n spaces
  (l-empty(n,BLOCK-IN)*) contributes one line feed.
- Text is appended to the caller's shared accumulator.
