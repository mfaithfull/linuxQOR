# HasLengthPropositions contract

`HasLengthPropositions<T, U>` adds length checks to a subject whose value provides
`length()` — strings and string views.

## Propositions

- `hasLength(length)` — the value's length equals the argument exactly.
- `hasLengthThat()` — returns an `IntegralSubject<std::size_t>` over the current length,
  carrying the original fail-on-error flag, file and line, so chained propositions
  (e.g. `.hasLengthThat().isGreaterThan(0)`) report at the original assertion site.

## Design commitments

- Length is judged with the value's `length()`, cast to `std::size_t`; the exact-match
  proposition takes the expected length as `std::size_t`.
- `hasLengthThat()` transfers severity and location from the mixin's `Base`, which is why
  the mixin requires `Base` and virtual inheritance.