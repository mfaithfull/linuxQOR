# StringViewSubject contract

`StringViewSubject<T>` is the subject built for `std::basic_string_view` expressions.

## Propositions

From mixins:

- `HasLengthPropositions` — `hasLength` / `hasLengthThat`.
- `HasSizePropositions` — `hasSize` / `hasSizeThat`.
- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.

## Design commitments

- A string view is non-owning: the view's target buffer must remain valid and unmodified
  while the subject judges it.
- No equality or substring propositions are mixed in, keeping the surface to what a view
  guarantees (length, size, emptiness).