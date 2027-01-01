# IteratorsSubject contract

`IteratorsSubject<T>` judges a range given as a pair of iterators — the form the dispatch
layer builds for sequence containers (`std::array`, `vector`, `list`, `deque`,
`forward_list`) from their const iterators.

## Propositions

Defined directly on the subject:

- `isEmpty()` / `isNotEmpty()` — the range holds no elements / holds at least one.
- `isEqualTo(ob, oe)` / `isNotEqualTo(ob, oe)` — element-wise equality against another
  iterator range, using `std::equal`.
- `contains(value)` — a value equal to the argument appears in the range, using
  `std::find`.
- `hasSizeThat()` — returns an `IntegralSubject<std::size_t>` over
  `std::distance(begin, end)`, carrying the original fail-on-error flag, file and line,
  so chained size propositions report at the original assertion site.

## Design commitments

- The subject does **not** inherit `Base`; it stores file, line and fail-on-error itself
  and passes them to `FailMessage` directly. It is therefore not a `Base`-derived subject
  and cannot mix in the proposition templates that require `Base`.
- The range is not owned: iterators are captured by value and the referenced elements
  must remain valid and unmodified while the subject judges them.
- `hasSizeThat()` requires a forward-or-better iterator pair, since `std::distance` on
  input iterators is not usable for repeated measurement.
- Failure messages stream the range through `FailMessage::fact(key, begin, end)`, which
  requires the value type to be streamable.