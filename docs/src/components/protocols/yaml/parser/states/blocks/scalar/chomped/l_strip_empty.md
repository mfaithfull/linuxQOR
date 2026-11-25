# l_strip_empty

One `l-strip-empty(n)` production: the CLIP/STRIP trailing blank lines.

## Contract

- The blank-line star consumes the lines but never enters them into
  the text (breaks are discarded).
- An optional trailing comment run (`l-trail-comments`) follows when
  the base's peek proves it.
