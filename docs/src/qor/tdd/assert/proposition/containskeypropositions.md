# ContainsKeyPropositions contract

`ContainsKeyPropositions<T, U>` adds key-presence checks to an associative container
subject. `U` must provide `find` and `end`.

## Propositions

- `containsKey(key)` — the container holds an entry for `key`.
- `doesNotContainKey(key)` — the container holds no entry for `key`.

Each returns `T&` via `dynamic_cast`, so checks chain.

## Design commitments

- Presence is judged with the container's own `find`; the key type is templated per call,
  so it must be acceptable to the container's lookup (for ordered containers, comparable
  with the container's key type).
- The mixin says nothing about the mapped value: entry-level value checking belongs to
  the map subject's own `containsEntry` proposition.