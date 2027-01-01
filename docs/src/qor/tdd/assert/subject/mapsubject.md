# MapSubject contract

`MapSubject<T>` is the subject built for `std::map` and `std::unordered_map` expressions.

## Propositions

From mixins:

- `ContainsKeyPropositions` — `containsKey` / `doesNotContainKey`.
- `HasSizePropositions` — `hasSize` / `hasSizeThat`.
- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another map.

Defined directly:

- `containsEntry(key, value)` — the key is present **and** its mapped value equals the
  argument.
- `doesNotContainEntry(key, value)` — the pair is absent (key missing, or key present
  with a different value).

## Design commitments

- The map is held by const reference: the subject judges the container as it stands when
  each proposition runs, and the container must outlive the subject.
- Entry propositions judge value equality with `operator!=`/`==` on the mapped value, so
  the value type must be comparable.
- Ordered and unordered maps share one subject because every proposition offered works
  identically on both; only lookup cost differs.