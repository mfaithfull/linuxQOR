# Profiling contract

`profiling.h` is the umbrella for the runtime's lightweight function-timing facility. It
selects which profiler object instrumented code instantiates, establishes the region
toggles, and pulls in both profiler implementations.

## What it establishes

- The macro `qor_pp_profiling_object` resolves to `FunctionProfiler` when
  `qor_pp_profiling_enabled` is defined — which the configuration header does
  unconditionally — and to `NullProfiler` otherwise. Instrumented code (the interception
  function context) declares its profiler member through this macro, so the choice is a
  compile-time property of the build configuration, and the null variant makes profiling
  compile away at zero cost when disabled.
- `qor_pp_coverage_enabled` defaults to false when the build has not already defined it,
  giving coverage instrumentation an off-by-default switch on the same footing as
  profiling.
- `qor_pp_profile_enabled` defaults to false, and `qor_pp_profile_begin` /
  `qor_pp_profile_end` name the two inline files that flip it. Including
  `qor_pp_profile_begin` turns region profiling on for everything that follows in the
  translation unit; including `qor_pp_profile_end` turns it off again. Consumers delimit
  a region by `#include`-ing these macro values, so the toggle is lexically scoped to the
  region between the two includes.

## How the pieces fit

- The compile-time object type and the run-time flag are independent: the profiler object
  exists in instrumented code either way, but it reports only when the enabled flag it was
  constructed with is true. The flag is what lets one binary profile selected regions at
  run time while the rest of the program stays silent.
- The receiver side is separate: profilers report to an `IProfileReceiver`, and the
  default receiver records through the informative log channel (see its own contract).

## Guarantees and assumptions

- The header assumes the configuration header has been included first, since
  `qor_pp_profiling_enabled` comes from there.
- Both profiler implementations are included unconditionally; which one is used is decided
  solely by the configuration macro, never by the region toggles.