# MultiMapSubject contract

`MultiMapSubject<T>` is the subject built for `std::multimap` and
`std::unordered_multimap` expressions.

## Propositions

From mixins:

- `HasSizePropositions` — `hasSize` / `hasSizeThat`.
- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another multimap.

## Design commitments

- Key-presence propositions are deliberately **not** mixed in: a multimap can hold several
  values per key, so "contains the key" is a weaker claim than for a map, and entry-level
  checking belongs to the value set. Only size, emptiness and whole-container equality are
  offered.
- The multimap is held by const reference and must outlive the subject.