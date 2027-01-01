# HasSizePropositions contract

`HasSizePropositions<T, U>` adds size checks to a subject whose value provides `size()`.

## Propositions

- `hasSize(size)` — the value's size equals the argument exactly.
- `hasSizeThat()` — returns an `IntegralSubject<std::size_t>` over the current size,
  carrying the original fail-on-error flag, file and line, so chained propositions report
  at the original assertion site.

## Design commitments

- Size is judged with the value's `size()`, cast to `std::size_t`.
- The mixin is shared by containers, strings, string views, stacks, priority queues and
  spans; every value it is mixed into must provide `size()`.
- `hasSizeThat()` transfers severity and location from the mixin's `Base`.