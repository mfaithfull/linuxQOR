# FunctionProfiler contract

`FunctionProfiler` is the active profiler: an RAII scope timer that reports how long the
scope it lives in took.

## Behaviour

- Construction starts a high-resolution clock. Destruction, if profiling was enabled for
  this instance and a receiver was supplied, reports the elapsed time in microseconds to
  the receiver along with a null function context.
- The receiver pointer is borrowed, not owned: the profiler does not outlive the caller's
  responsibility for the receiver, and it reports nothing at all when the receiver is
  null.
- The enabled flag is consulted only at destruction; the start time is captured at
  construction either way, so a disabled instance performs no reporting and no further
  clock reads. The class is final with no virtual behaviour of its own.

## Role in the call tree

- One profiler covers one scope. Nesting comes from scopes containing other scopes — the
  interception function context owns one profiler per instrumented function — so the
  aggregate timing of a call tree emerges from many short, independent reports rather
  than from any tree structure the profiler itself maintains.
- Because the reported context is null, the profiler contributes no call-tree identity of
  its own; identity and hierarchy belong to the function-context machinery around it.

## Guarantees and assumptions

- Timing uses the high-resolution clock and is reported as microseconds; the clock's epoch
  and resolution are implementation-defined, so only durations are meaningful, never
  absolute times.
- The class assumes the receiver interface (`IProfileReceiver`) and its duration type are
  exactly the ones it includes; it performs no type erasure.