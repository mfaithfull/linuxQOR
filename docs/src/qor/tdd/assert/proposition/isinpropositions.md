# IsInPropositions contract

`IsInPropositions<T, U>` adds set-membership checking: is the asserted value one of a
given collection of values.

## Propositions

- `isIn(r)` / `isNotIn(r)` over `std::initializer_list<U>`, over any iterable range with
  `begin()`/`end()`, and over template-template containers `List<U>`.

Membership is a linear scan comparing each element with `operator==`.

## Design commitments

- The scanned collection is passed by value and iterated once per proposition; elements
  need only be equality-comparable with the value type, not ordered.
- The mixin carries its own private copy of the range-scan helper rather than using
  `CheckUtil`; the two implementations are equivalent linear scans.
- Failure messages stream the candidate range through `FailMessage::fact(key, begin,
  end)`, so elements must be streamable.