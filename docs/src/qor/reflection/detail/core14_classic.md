# detail/core14_classic.h contract

The C++14 classic reflection engine, used when neither C++17 structured
bindings nor the loophole are available.

## Guarantees

- Provides `tie_as_tuple` and `for_each_field_dispatcher` in
  `qor::reflection::detail` using offset-based field access.
- Uses `offset_based_getter` to compute field references at runtime
  through offset arithmetic, since C++14 structured bindings are not
  available.
- Uses `fields_count` to determine the number of fields, and
  `make_flat_tuple_of_references` to build the tie tuple.

## Assumptions

- This engine is the fallback when `qor_pp_refl_use_cpp17 == 0` and
  `qor_pp_refl_use_loophole == 0`. It has higher compile-time cost than
  the other engines due to the offset-based access machinery.