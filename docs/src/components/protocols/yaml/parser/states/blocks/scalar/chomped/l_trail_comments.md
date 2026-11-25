# l_trail_comments

One `l-trail-comments(n)` production: the trailing comment lines after
a block scalar.

## Contract

- The first comment line is `s-indent-less-than(n)` plus
  `c-nb-comment-text` plus `b-comment`.
- Every following comment or blank line (l-comment*) is taken greedily,
  stopping at the first content line or end of stream without
  consuming it.
