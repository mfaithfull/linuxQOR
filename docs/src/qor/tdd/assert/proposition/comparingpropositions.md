# ComparisonPropositions contract

`ComparisonPropositions<T, U>` is the mixin that adds ordered comparisons to a subject.
`T` is the subject type, `U` the value type; the subject supplies `getValue()` through
`Base`.

## Propositions

- `isLessThan(other)` — the value is strictly below `other`.
- `isAtMost(other)` — the value is `<=` `other`.
- `isGreaterThan(other)` — the value is strictly above `other`.
- `isAtLeast(other)` — the value is `>=` `other`.

Each returns `T&` via `dynamic_cast`, so comparisons chain onto the subject.

## Design commitments

- Comparison uses the value type's relational operators; no tolerance or epsilon
  machinery — tolerant ordering belongs to the floating subject's equality propositions.
- The mixin inherits `Base` virtually and requires only `getValue()`; any `Base`-derived
  subject can mix it in.
- Known defect: `isLessThan`'s failure message text is wrong ("value is not finite");
  the judged condition itself is correct. Do not rely on the message wording.