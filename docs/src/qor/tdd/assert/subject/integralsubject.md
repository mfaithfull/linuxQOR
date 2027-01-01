# IntegralSubject contract

`IntegralSubject<T>` is the subject built for integral (non-bool) expressions.

## Propositions

All from mixins:

- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo`.
- `IsInPropositions` — `isIn` / `isNotIn` against a set of values.
- `ComparisonPropositions` — `isLessThan`, `isAtMost`, `isGreaterThan`, `isAtLeast`.

Exact comparisons only: no tolerance state, because integral values compare exactly.

## Design commitments

- The value is captured by value at construction.
- `IntegralSubject<std::size_t>` is also produced internally by `hasSizeThat()` and
  `hasLengthThat()` and by `IteratorsSubject::hasSizeThat()`, so it doubles as the
  continuation subject for size/length propositions. Those internal uses pass the
  original assertion's fail-on-error flag, file and line, so a follow-up violation is
  reported at the original site with the original severity.