# PrettyPrint contract

`prettyprint.h` provides `operator<<` overloads for the standard containers and
pointer-like types the assertion subjects judge, so failure messages can stream "Got"
values that would otherwise have no stream representation. The overloads live in
`qor::assert::util`, which is where `FailMessage`'s streaming happens, so they are
found by ordinary lookup from the message builder.

## Coverage and rendering commitments

- `std::map`, `std::unordered_map`, `std::multimap`, `std::unordered_multimap` render as
  "[type k->v ... ]"; elements are streamed, so key and value types must be streamable.
- `std::set`, `std::unordered_set` render as "[type e ... ]".
- `std::optional` renders "[std::optional value ]" when populated, "[std::optional ]"
  when empty — it never throws on the empty case.
- `std::stack` and `std::priority_queue` render only size and, when non-empty, `top` —
  these containers expose no iteration, and the rendering makes that visible.
- `std::unique_ptr` renders the pointee when owned, empty brackets when null.
- `std::weak_ptr` renders the **raw address** of the lock target when not expired, not
  the pointee; expired weak pointers render empty brackets.
- `std::span` renders its elements and exists only when `__cpp_lib_span >= 202002L`.

## Design commitments

- The operators are read-only: rendering never mutates the container, and for
  `weak_ptr` it takes a temporary lock, extending the pointee's life only for the
  duration of the stream operation.
- These are diagnostic renderings for failure messages, not a general-purpose formatting
  library; the exact bracket layout is part of the failure-text contract that test
  output and readers rely on.