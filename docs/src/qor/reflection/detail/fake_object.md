# detail/fake_object.h contract

A link-time assert mechanism for returning non-default-constructible
types in name extraction.

## Guarantees

- `wrapper<T>` holds a `const T value` with external linkage.
- `do_not_use_qor_reflection_with_local_types<T>` is an `extern` variable
  that serves as a link-time assert: if the linker requires it, then
  `fake_object()` is being used at runtime with a local type, which is
  not supported.
- `fake_object<T>()` returns a const reference to the wrapper's value.
  It is used exclusively in member name retrieval where neither
  `std::declval` nor `unsafe_declval` are usable (C++20 context).

## Assumptions

- Clang diagnostics for `-Wundefined-internal` and `-Wundefined-var-template`
  are suppressed around this header because the extern variable is
  intentionally never defined.