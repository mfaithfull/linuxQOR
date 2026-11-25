# l_keep_empty

One `l-keep-empty(n)` production: the KEEP-mode trailing blank lines.

## Contract

- Every kept blank line (l-empty(n,BLOCK-IN)*) contributes one line
  feed.
- An optional trailing comment run (`l-trail-comments`) follows when
  the base's peek proves it.
