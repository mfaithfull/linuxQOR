# StackSubject contract

`StackSubject<T>` is the subject built for `std::stack` expressions.

## Propositions

From mixins:

- `HasSizePropositions` — `hasSize` / `hasSizeThat`.
- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another stack.

## Design commitments

- `std::stack` exposes no iteration, so whole-container equality relies on the underlying
  container's equality operator; where the container has none, the equality proposition
  does not compile.
- The stack is held by const reference and must outlive the subject.