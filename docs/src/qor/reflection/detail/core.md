# detail/core.h contract

Engine selector for the reflection core. Chooses which engine implementation
to include based on the configured C++ standard and compiler capabilities.

## Guarantees

- When `qor_pp_refl_use_cpp17` is 1, includes `core17.h`.
- When `qor_pp_refl_use_loophole` is 1 (and C++17 is not active), includes
  `core14_loophole.h`.
- Otherwise, includes `core14_classic.h`.

Each engine provides `tie_as_tuple` and `for_each_field_dispatcher` in
`qor::reflection::detail`. The entire reflection library is built on top
of these two functions.

## Assumptions

- Exactly one engine is selected. The selection is mutually exclusive
  through the configuration macros.