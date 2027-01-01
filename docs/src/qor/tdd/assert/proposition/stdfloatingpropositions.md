# FloatingPropositions contract

`FloatingPropositions<T, U>` (file `stdfloatingpropositions.h`) adds the floating-point
proposition surface to the floating subject. It requires both `getValue()` and
`getTolerance()` from the subject.

## Propositions

- `isEqualTo(other)` / `isNotEqualTo(other)` — **tolerant** equality: the relative
  difference `|value - other| / other` is compared against the subject's tolerance.
  This shadows `IsEqualToPropositions`'s exact equality on the floating subject.
- `isNan()` / `isNotNan()` — the special not-a-number value.
- `isFinite()` / `isNotFinite()` — finite vs infinity/NaN.
- `isPositiveInfinity()` / `isNegativeInfinity()` — the signed infinities.
- `isZero()` / `isNotZero()` — exact zero (no tolerance).

Each returns `T&` via `dynamic_cast`, so checks chain.

## Design commitments

- Tolerant equality divides by `other`: comparing against zero makes the relative
  difference meaningless (division by zero), so `isZero` exists for that case and
  tolerant equality assumes a non-zero expected value.
- The tolerance comes from the subject (`FloatingSubject::isWithin`), defaulting to
  `std::numeric_limits<T>::epsilon()`; the mixin itself holds no tolerance state.
- Special-value propositions (`isNan`, infinities) use the standard `<cmath>`/
  `<limits>` queries and are exact.