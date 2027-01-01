# SetSubject contract

`SetSubject<C>` is the subject built for `std::set` and `std::unordered_set` expressions.

## Propositions

From mixins:

- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another set.
- `HasSizePropositions` — `hasSize` / `hasSizeThat`.

## Design commitments

- No key-presence propositions are mixed in: set membership is a container-level claim,
  and whole-container equality plus size covers the judgeable surface. Adding
  `contains`-style propositions would need the key type extracted from the container.
- The set is held by const reference and must outlive the subject.
- Ordered and unordered sets share one subject; every offered proposition works
  identically on both.