# PriorityQueueSubject contract

`PriorityQueueSubject<T>` is the subject built for `std::priority_queue` expressions.

## Propositions

From mixins:

- `HasSizePropositions` — `hasSize` / `hasSizeThat`.
- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.

## Design commitments

- A priority queue exposes no iteration and no element access beyond `top()`, so only
  size and emptiness are judgeable; no equality or containment propositions are offered.
- The queue is held by const reference and must outlive the subject.