# detail/unsafe_declval.h contract

A link-time-asserted replacement for `std::declval` that works in
potentially-evaluated contexts.

## Guarantees

- `unsafe_declval<T>()` returns a value of type `T` without constructing
  one. It dereferences a null pointer (offset by 42 to suppress warnings)
  and casts the result to `T`.
- `report_if_you_see_link_error_with_this_function()` is declared but
  never defined. If the linker requires it, `unsafe_declval` was used at
  runtime, which is a bug.
- The function is `constexpr` and `noexcept`, making it usable in
  constant expressions where `std::declval` may not be (GCC rejects
  `std::declval` in potentially-evaluated contexts).

## Assumptions

- This function must never be called at runtime. The undefined
  `report_if_you_see_link_error_with_this_function` serves as a
  link-time guard.