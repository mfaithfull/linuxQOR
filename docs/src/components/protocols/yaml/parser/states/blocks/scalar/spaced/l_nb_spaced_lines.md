# l_nb_spaced_lines

One `l-nb-spaced-lines(n)` production: a run of spaced block-scalar
lines.

## Contract

- The first line is `s-nb-spaced-text(n)`, then
  `(b-l-spaced(n) s-nb-spaced-text(n))*`.
- The next join is taken only when the break, its blank lines and the
  following spaced line are all provable (peek-only, D2/D3).
