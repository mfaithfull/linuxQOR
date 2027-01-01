# parameters/dontcare.h contract

The wildcard argument: `DontCare` matches any actual argument — its templated `operator==`
accepts everything — and prints as `_`.

## What it guarantees

- The wildcard object is the translation-unit-static instance named by
  `qor_pp_mock_dontcare_name` (default `_`); the mocks.h umbrella hoists it to the global
  namespace, and tests write it directly as an argument placeholder.
- `InParam` and `OutParam` derive from it, inheriting the match-any behaviour; their distinct
  behaviour comes from the assignment rules at call time (parameters/assignsingle.md).

## Assumptions

- The object is stateless, so the per-translation-unit instance is equivalent to a shared
  one; `DontCare::instance()` exposes it.