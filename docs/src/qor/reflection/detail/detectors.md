# detail/detectors.h contract

SFINAE-based detectors for operator availability (comparison, hashing,
streaming).

## Guarantees

- `not_appliable<Detector, T, U>::value` is true when the detector
  expression does not compile (returns `can_not_apply`).
- Each detector (`comp_eq_detector`, `comp_ne_detector`, `comp_lt_detector`,
  `comp_le_detector`, `comp_gt_detector`, `comp_ge_detector`,
  `hash_detector`, `ostreamable_detector`, `istreamable_detector`) uses
  the two-overload trick: a `long` overload for the valid expression and
  an `int` overload returning `can_not_apply`. The `long` overload wins
  when the expression is well-formed.
- The MSVC helper pattern (`*_msvc_helper`) is used because MSVC has
  issues with direct SFINAE on template aliases in some contexts.

## Assumptions

- `can_not_apply` is an empty struct used as a sentinel type. Its
  identity is compared with `std::is_same` to determine whether the
  detector compiled.