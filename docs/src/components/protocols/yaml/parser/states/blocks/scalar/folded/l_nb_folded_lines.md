# l_nb_folded_lines

One `l-nb-folded-lines(n)` production: a run of folded block-scalar
lines.

## Contract

- The first line is `s-nb-folded-text(n)`, then
  `(b-l-folded(n,BLOCK-IN) s-nb-folded-text(n))*`.
- The next fold is taken only when the break, its blank lines and the
  following folded line are all provable (peek-only, D2/D3).
- The fold text is computed here: 0 blank lines fold to one space,
  k blank lines to k line feeds.
