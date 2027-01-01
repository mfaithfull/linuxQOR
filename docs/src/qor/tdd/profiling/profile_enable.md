# ProfileEnable contract

`profile_enable.inl` is one half of the profiling region toggle: including it undefines
`qor_pp_profile_enabled` and redefines it as true.

## Contract

- The file is designed to be `#include`-d, not included normally: the profiling umbrella
  exposes its path as the macro `qor_pp_profile_begin`, and consumers write
  `#include qor_pp_profile_begin` to open a region.
- The effect is lexical and persists: everything after the include in the translation unit
  sees the flag as true, until `profile_disable.inl` is included or the translation unit
  ends. Regions are therefore delimited by pairs of these includes.
- The toggle affects only the run-time flag consulted when profilers are constructed; it
  does not change which profiler type instrumented code instantiates, which is fixed at
  compile time by the configuration macro.

## Guarantees and assumptions

- Re-including the file is idempotent: the undefine-then-define shape means the flag ends
  in the same state regardless of how many times the include appears.
- The file assumes it is included after the profiling umbrella has established the flag,
  so the undefine always operates on a defined macro.