# SpanSubject contract

`SpanSubject<T>` is the subject built for `std::span` expressions, and exists only when
the library feature-test macro reports span support (`__cpp_lib_span >= 202002L`). Where
span is unavailable the header defines nothing and the dispatch layer offers no span
overload.

## Propositions

From mixins:

- `HasSizePropositions` — `hasSize` / `hasSizeThat`.
- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.

## Design commitments

- A span is a non-owning view, so only size and emptiness are judgeable; no element
  access is offered beyond what the size propositions need.
- The span is captured by value and does not own the referenced elements: the view's
  target must remain valid while the subject judges it.