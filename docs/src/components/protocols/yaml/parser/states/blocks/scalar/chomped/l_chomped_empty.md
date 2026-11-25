# l_chomped_empty

One `l-chomped-empty(n)` production: the trailing blank lines after a
block scalar's last text line.

## Contract

- Dispatches by chomp mode: KEEP runs `l-keep-empty`, CLIP and STRIP
  run `l-strip-empty`.
