# l_nb_spaced_lines

State for the `(b-l-spaced(n) s-nb-spaced-text(n))*` continuation of a
block scalar spaced-text run.

## Contract

- Phase 0 pushes the first `s-nb-spaced-text`; the star ends unless
  `NextTextLineAt` with the s-white predicate proves a spaced line at
  column n past the break and its blank lines.
- A provable continuation pushes `b-l-spaced` to consume the join, then
  the next spaced-text line; star-end pops the step with SUCCESS.

## Decisions

- The inline break + blank-lines + shape scan was replaced by the shared
  `NextTextLineAt` call (ImplementYamlReviewFixes, review 2.4 factor).
