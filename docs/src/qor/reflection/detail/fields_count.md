# detail/fields_count.h contract

Compile-time field count detection for aggregates.

## Guarantees

- `fields_count<T>()` returns the number of fields in aggregate `T` as a
  `constexpr std::size_t`. It enforces preconditions via `static_assert`:
  the type must be complete, not a reference, not polymorphic,
  aggregate-initializable, and (without guaranteed copy elision) copy or
  move constructible.
- For arrays, the count is `sizeof(T) / sizeof(remove_all_extents_t<T>)`.
- For classes, the count is found by binary search over the upper bound
  `sizeof(T) * CHAR_BIT`, using `is_initializable` to test whether a
  given number of universal constructors can initialise the type.
- `is_initializable<T, N>` tests whether `T` can be aggregate-initialised
  from `N` universal constructor placeholders. Copy-constructible types
  use lvalue references; move-only types use rvalue references.
- `assert_first_not_base` enforces that inherited types are not reflected
  (the first argument must not be a base class of the type).
- On compilers without `__cpp_lib_is_aggregate`, a hand-made
  `is_aggregate_initializable_n` trait is used as a fallback.

## Assumptions

- The binary search has O(log N) template instantiation depth and
  O(N * log N) total cost. The upper bound is capped by
  `fields_count_compiler_limitation_next` (1024 on MSVC <= 1920).
- The `ubiq_lref_constructor` and `ubiq_rref_constructor` structs have
  conversion operators to any reference type, allowing them to stand in
  for any field during initialisation testing.
- Clang diagnostics are suppressed around the field-count machinery to
  avoid warnings from the universal constructor trick.