# l_nb_diff_lines

State for the `(b-as-line-feed l-nb-same-lines(n))*` continuation of a
block scalar text run whose following lines differ in run type.

## Contract

- Phase 0 pushes the first `l-nb-same-lines`; the star ends unless
  `NextTextLineAt` proves another nb-char line at column n past the
  break and its blank lines.
- A provable continuation pushes `b-as-space` to consume the join break;
  on resume the state contributes the line feed and the next group.
- Star-end (scan result 0 or -2) pops the step with SUCCESS; the parent
  owns whatever follows.

## Decisions

- The continuation probe was a folded-or-spaced double probe; one
  nb-char probe replaces it because nb-char is exactly ns-char union
  s-white (ImplementYamlReviewFixes, review 2.4 factor).
