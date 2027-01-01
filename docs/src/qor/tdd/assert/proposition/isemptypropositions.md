# IsEmptyPropositions contract

`IsEmptyPropositions<T, U>` adds emptiness checks to a subject whose value provides
`empty()`.

## Propositions

- `isEmpty()` — the container/value holds no elements.
- `isNotEmpty()` — the container/value holds at least one element.

Each returns `T&` via `dynamic_cast`, so checks chain.

## Design commitments

- Emptiness is judged with the value's `empty()`; the mixin makes no assumption about
  element type or ordering.
- The failure wording mentions maps, but the mixin applies to any `Base`-derived subject
  whose value offers `empty()` — strings and string views included.