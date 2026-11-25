# l_nb_folded_lines

State for the `(b-l-folded(n,BLOCK-IN) s-nb-folded-text(n))*`
continuation of a block scalar folded-text run.

## Contract

- Phase 0 pushes the first `s-nb-folded-text`; the star ends unless
  `NextTextLineAt` with the ns-char predicate proves a folded line at
  column n past the break and its blank lines.
- The blank-line count returned by the scan is kept and drives the fold
  text on resume: zero blanks fold the join to one space, k blanks
  contribute k line feeds.
- A provable continuation pushes `b-l-folded` (BLOCK-IN) to consume the
  break and the blank lines, then the next folded line; star-end pops
  the step with SUCCESS.

## Decisions

- The inline blank-counting loop and shape probe were replaced by the
  shared `NextTextLineAt` call, which returns the blank count
  (ImplementYamlReviewFixes, review 2.4 factor).
