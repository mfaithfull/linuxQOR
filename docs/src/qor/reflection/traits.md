# traits.h contract

Reflectability traits for aggregates. Provides `is_reflectable` and
`is_implicitly_reflectable` in namespace `qor::reflection`.

## Guarantees

- `is_reflectable<T, WhatFor>` is a user-specialisable trait. The primary
  template has no `value` member, meaning "unknown". Users may specialise
  it to `std::true_type` or `std::false_type` to force or prevent
  reflectability for a specific type.
- `is_implicitly_reflectable<T, WhatFor>` is an `integral_constant<bool>`
  that answers whether `T` can be reflected. It consults `is_reflectable`
  first; if `is_reflectable` has a `value`, that decides. Otherwise it
  falls through to the automatic detection in `detail::possible_reflectable`.
- `is_implicitly_reflectable_v<T, WhatFor>` is the variable template
  equivalent.
- The `const`, `volatile`, and `const volatile` specialisations of
  `is_reflectable` forward to the unqualified type.

## Assumptions

- `WhatFor` is a tag type that allows different contexts to have different
  reflectability decisions for the same type. The default is `void`.
- Automatic detection requires `std::is_aggregate` (C++17) or the loophole
  engine. Without either, `qor_pp_refl_enable_implicit_reflection` is 0 and
  implicit detection does not work.