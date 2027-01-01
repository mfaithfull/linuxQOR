# detail/core17.h contract

The C++17 reflection engine, used when structured bindings are available.

## Guarantees

- Provides `tie_as_tuple` and `for_each_field_dispatcher` in
  `qor::reflection::detail` using C++17 structured bindings.
- Includes `core17_generated.h` which contains the generated structured
  binding implementations for aggregates up to a supported field count.
- On non-MSVC compilers, uses `do_structured_bindings_work` to verify
  that structured bindings can be applied to the type before using them.
  On MSVC, the generated code in `core17_generated.h` is used directly
  because MSVC fails to compile the verification code.

## Assumptions

- This engine is selected when `qor_pp_refl_use_cpp17 == 1`.
- The generated header supports a finite number of fields; the exact
  limit is determined by the generator script.