# detail/possible_reflectable.h contract

Automatic reflectability detection for `is_implicitly_reflectable`.

## Guarantees

- `possible_reflectable<T, WhatFor>(long)` checks whether the user has
  specialised `is_reflectable<T, WhatFor>`. If the trait has a `value`
  member, that value is returned.
- `possible_reflectable<T, WhatFor>(int)` is the fallback when the user
  has not specialised the trait:
  - When `qor_pp_refl_enable_implicit_reflection` is 1 and
    `__cpp_lib_is_aggregate` is available, it returns
    `std::is_aggregate<remove_cv_t<T>>::value`.
  - When implicit reflection is enabled but `__cpp_lib_is_aggregate` is
    not available, it returns `true` (optimistic).
  - When implicit reflection is disabled, it returns `false`.

## Assumptions

- The `long`/`int` overload pair implements SFINAE: the `long` overload
  is preferred when `is_reflectable<T, WhatFor>::value` exists.