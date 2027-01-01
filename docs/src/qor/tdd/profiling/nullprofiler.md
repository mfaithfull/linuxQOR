# NullProfiler contract

`NullProfiler` is the stand-in profiler used when the build configuration disables
profiling. It has the same constructor shape as the active profiler — receiver pointer and
enabled flag — and does nothing with either.

## Contract

- Construction is constexpr and the class holds no members: a null profiler never reads
  the clock, never contacts a receiver, never allocates and stores nothing, so
  instrumented code that declares one costs nothing at run time and the compiler is free
  to elide the object entirely.
- It exists so that instrumented code can name one profiler type unconditionally: the
  configuration umbrella resolves the profiler macro to this type when profiling is off,
  and every call site compiles unchanged.
- The class is final and holds no members; it is not a base for anything and implements no
  interface — it is a shape-compatible empty type, not a null-object implementing
  `IProfileReceiver`.

## Guarantees and assumptions

- Swapping between the null and active profilers is purely a compile-time decision made by
  the profiling umbrella macro; no run-time switch exists.
- The type assumes nothing about its receiver argument, because it never uses it.