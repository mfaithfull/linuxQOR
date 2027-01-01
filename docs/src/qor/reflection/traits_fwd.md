# traits_fwd.h contract

Forward declaration of `is_reflectable` in namespace `qor::reflection`.

## Guarantees

- Declares the primary template `is_reflectable<T, WhatFor>` without
  defining it. This allows other headers to reference the trait in
  partial specialisations or SFINAE contexts before the full definition
  in `traits.h` is available.
- The declaration is empty-bodied: no members, no `value`.

## Assumptions

- Consumers that specialise `is_reflectable` must include `traits_fwd.h`
  or `traits.h` before the specialisation. The forward declaration makes
  the template name visible for partial specialisation.