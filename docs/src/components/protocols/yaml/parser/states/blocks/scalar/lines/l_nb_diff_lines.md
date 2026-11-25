# l_nb_diff_lines

One `l-nb-diff-lines(n)` production: same-kind line runs joined across
breaks.

## Contract

- The first group is `l-nb-same-lines(n)`, then
  `(b-as-line-feed l-nb-same-lines(n))*`.
- The star ends unless the break plus blank lines are provably
  followed by another nb line (peek-only, D2/D3).
- The join break enters the text as one line feed (b-as-line-feed).
