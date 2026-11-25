# block_scalar_line_shape_base

Cross-folder base owning the predicate-parameterized column-shape probe
for the block scalar text lines and the star-continuation scan built on
it (SplitBlockScalarStates).

## Contract

- `ColumnShapeAt` proves the line shape at view offset off: n s-space
  items then a pred() character at column n. 1 = provable, 0 = not one,
  -1 = more data. The named wrappers fix the predicate to the production
  shape: literal (nb-char), folded (ns-char), spaced (s-white).
- `NextTextLineAt` is the star-continuation scan shared by the block
  scalar line states: the break at the view front, every provable blank
  line of at most n spaces after it, then the pred() shape at column n.
  1 = the continuation is provable, 0 = the star ends (EOS or the shape
  fails), -1 = more data is needed to decide, -2 = there is no break at
  the view front. `blanks` returns the number of blank lines skipped.
- The scan proves only: it commits nothing. The caller's join state
  (b-as-space, b-l-spaced, b-l-folded, b-nb-literal-next) consumes the
  break and the blank lines once the continuation is taken.
- A -2 result is caller policy: the line-star states end the star, the
  literal content frame treats it as a grammar violation.

## Decisions

- The line-star states each carried the same break + blank-lines +
  shape scan inline; `NextTextLineAt` is the frozen union of them
  (ImplementYamlReviewFixes, review 2.4 factor), so behaviour did not
  change and the fixture bar is the regression record.
- The diff-lines continuation was a folded-or-spaced double probe; one
  nb-char probe replaces it because nb-char is exactly ns-char union
  s-white, and both probes always needed the same data.
