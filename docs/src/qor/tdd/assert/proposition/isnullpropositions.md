# IsNullPropositions contract

`IsNullPropositions<T, U>` adds nullness checking to a subject whose value is a pointer
or pointer-like type (`U` must support boolean conversion).

## Propositions

- `isNull()` — the value is null.
- `isNotNull()` — the value is non-null.

Each returns `T&` via `dynamic_cast`, so checks chain.

## Design commitments

- Nullness is judged by converting the value to bool — the same test as `if (ptr)`.
- This is the safe predecessor to `hasValueThat()`: chaining `.isNotNull().hasValueThat()`
  avoids dereferencing a null value.