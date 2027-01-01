# IsEqualToPropositions contract

`IsEqualToPropositions<T, U>` adds equality checking to a subject. It is the most widely
mixed-in proposition set: bool, integral, floating, complex, generic, pointer-like and
container subjects all carry it.

## Propositions

- `isEqualTo(other)` — the value equals `other` under `operator==`.
- `isNotEqualTo(other)` — the value differs from `other`.

Each returns `T&` via `dynamic_cast`, so checks chain.

## Design commitments

- Equality is exact: `operator==` on the value type, no tolerance. Tolerant equality for
  floating values is provided by `FloatingPropositions`, which shadows this mixin's
  `isEqualTo` on the floating subject.
- The comparison operand is templated per call, so any type comparable with the value
  type can be used.
- For pointer-like subjects, equality compares pointer identity, not pointees.