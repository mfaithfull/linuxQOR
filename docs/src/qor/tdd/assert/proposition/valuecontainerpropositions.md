# ValueContainsPropositions contract

`ValueContainsPropositions<T, U>` adds contained-value checks to a subject whose value
exposes the held value through `value()` — currently the optional subject.

## Propositions

- `contains(other)` — the held value equals `other`.
- `doesNotContain(other)` — the held value differs from `other`.

Each returns `T&` via `dynamic_cast`, so checks chain.

## Design commitments

- The proposition calls `value()` on the container, which throws when no value is held;
  presence must be established first (the optional subject's `isPresent()`) before
  chaining containment.
- The name says "contains" but the judgement is equality of the single held value, not
  a scan of a collection.