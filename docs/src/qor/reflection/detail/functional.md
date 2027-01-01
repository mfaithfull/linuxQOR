# detail/functional.h contract

Field-by-field comparison, hashing, and binary-visit implementations.

## Guarantees

- `equal_impl<I, N>`, `not_equal_impl<I, N>`, `less_impl<I, N>`,
  `greater_impl<I, N>`, `greater_equal_impl<I, N>`, `less_equal_impl<I, N>`
  are recursive template structs that compare fields at index `I` and
  recurse to `I + 1`. The base case `I == N` compares tuple sizes.
- `hash_impl<I, N>` combines the hash of each field using
  `hash_combine` (from Boost.ContainerHash / MurmurHash3).
- `hash_combine` has overloads for `std::size_t`, `std::uint32_t`, and
  `std::uint64_t`.
- `compute_hash<T>(value, long)` uses `std::hash<T>` when available;
  the `int` overload is a `static_assert` failure.
- `binary_visit<Visitor>(x, y)` compares `x` and `y` field-by-field using
  the visitor, with `N = min(fields_count(x), fields_count(y))`. On
  C++17 or the loophole engine, it uses `tie_as_tuple` directly; on
  C++14 classic, it uses nested `for_each_field_dispatcher`.
- `min_size` is a local min implementation that avoids including `<algorithm>`.

## Assumptions

- The comparison semantics are lexicographic: fields are compared in order,
  the first difference decides, and tuple size is the tiebreaker.
- The hash combination follows the MurmurHash3 and Boost.ContainerHash
  conventions.