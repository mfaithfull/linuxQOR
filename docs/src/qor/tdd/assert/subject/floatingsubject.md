# FloatingSubject contract

`FloatingSubject<T>` is the subject built for floating-point expressions. It is the only
subject that carries **tolerance** state.

## Propositions

- `FloatingPropositions` — equality with tolerance, `isNan`/`isNotNan`,
  `isFinite`/`isNotFinite`, `isPositiveInfinity`/`isNegativeInfinity`,
  `isZero`/`isNotZero`.
- `IsInPropositions` — membership in a set of values.
- `ComparisonPropositions` — `isLessThan`, `isAtMost`, `isGreaterThan`, `isAtLeast`.

## Tolerance

- The subject stores a tolerance initialised to `std::numeric_limits<T>::epsilon()`.
- `isWithin(tolerance)` replaces the tolerance and returns the subject for chaining. The
  floating equality propositions judge the **relative** difference against the tolerance,
  so `isWithin` must be applied before the equality proposition to take effect.
- Tolerance is mutable state on the subject, unlike the rest of the captured context.

## Design commitments

- The value is captured by value; the tolerance is per-subject, so two assertions over the
  same value can use different tolerances.
- The mixin requires both `getValue()` and `getTolerance()`; this subject is the only
  place those two come from together.