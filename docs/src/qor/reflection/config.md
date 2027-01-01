# config.h contract

Configuration macros for qor_reflection. Defines the feature-detection and
capability macros that control which reflection engines are active.

## Macros defined

- `qor_pp_refl_not_supported`: set to 1 when the compiler does not support
  reflection at all. Set before `qor_pp_refl_enabled` is evaluated.
- `qor_pp_refl_use_loophole`: 1 when the loophole engine is available
  (MSVC 14.2+, or GCC without Clang 8+). 0 otherwise.
- `qor_pp_refl_use_cpp17`: 1 when C++17 structured bindings are available.
  Controls whether the C++17 engine or the loophole/classic engine is used.
- `qor_pp_refl_use_std_make_integral_sequence`: 1 when the standard library
  provides a linear-depth `make_integer_sequence` (libstdc++ since GCC 7.3,
  all MSVC). 0 otherwise, in which case a custom implementation is used.
- `qor_pp_refl_has_guaranteed_copy_elision`: 1 when guaranteed copy elision
  is available (`__cpp_guaranteed_copy_elision`, excluding MSVC 1928).
- `qor_pp_refl_enable_implicit_reflection`: 1 when `std::is_aggregate` is
  available, enabling implicit reflectability detection.
- `qor_pp_refl_name_enabled`: 1 when field-name extraction is available
  (C++20 with non-type template args, or Clang 12+).
- `qor_pp_refl_core_name_parsing`: compiler-specific string-parsing parameters
  for the name extraction engine.
- `qor_pp_refl_maybe_unused`: `[[maybe_unused]]` when available, otherwise
  empty.
- `qor_pp_refl_enabled`: 1 when reflection is supported, 0 otherwise.
  Controlled by `qor_pp_refl_not_supported`.

## Override contract

All macros above respect user-defined values: if a macro is already defined
before `config.h` is included, the user's value is kept. This allows
forcing a specific engine or disabling reflection with
`-Dqor_pp_refl_enabled=0`.

`qor_pp_refl_begin_module_export` and `qor_pp_refl_end_module_export` are
empty by default. They exist so that a future module export mechanism can
wrap the public declarations without changing every header.