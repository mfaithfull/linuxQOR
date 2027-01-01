# ProfileDisable contract

`profile_disable.inl` is the other half of the profiling region toggle: including it
undefines `qor_pp_profile_enabled` and redefines it as false.

## Contract

- The file is designed to be `#include`-d: the profiling umbrella exposes its path as the
  macro `qor_pp_profile_end`, and consumers write `#include qor_pp_profile_end` to close
  the region opened by `qor_pp_profile_begin`.
- Everything after the include in the translation unit sees the flag as false, restoring
  the state the umbrella established.
- Like its counterpart, it affects only the run-time flag; the profiler type used by
  instrumented code is fixed at compile time and is unchanged by the toggle.

## Guarantees and assumptions

- Re-including the file is idempotent.
- Including the disable without a matching enable is harmless: the flag is simply
  redefined to false, the state it would already have outside any region.