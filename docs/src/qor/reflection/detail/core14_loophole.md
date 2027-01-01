# detail/core14_loophole.h contract

The C++14 loophole reflection engine, used when the loophole is available
(MSVC 14.2+ or GCC without Clang 8+) but C++17 structured bindings are
not.

## Guarantees

- Provides `tie_as_tuple` and `for_each_field_dispatcher` in
  `qor::reflection::detail` using a technique that exploits a compiler
  loophole in how MSVC and GCC handle certain aggregate initialisation
  patterns.
- Uses `offset_based_getter` and `fields_count` similar to the classic
  engine, but with a different initialisation strategy that avoids some
  of the classic engine's limitations.

## Assumptions

- The loophole is compiler-specific and relies on behaviour that is not
  guaranteed by the standard. It may break with compiler updates.
- This engine is selected when `qor_pp_refl_use_loophole == 1` and
  `qor_pp_refl_use_cpp17 == 0`.