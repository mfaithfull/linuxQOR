# printing/argumentprinter.h contract

Tuple rendering for call reports: `printTuple`/`printTupleW` write a tuple in parentheses
with comma-separated elements, for both narrow and wide streams.

## Behaviour

- Narrow output suppresses the leading comma and routes each element through the `output`
  helper, which requires an `operator<<` for the element type. Wide output appends a comma
  after every element, including the last.
- A `wchar_t*` element is special-cased in narrow output by streaming its first two
  characters as narrow chars — a truncation, not a translation; wide strings in reports are
  not rendered faithfully.
- An empty tuple prints as `()`; `TCall` additionally prints `()` itself when the mocked
  signature has no parameters at all (tcall.md).

## Assumptions

- Element types must support `operator<<` on the chosen stream; types that do not cannot be
  printed through this path.