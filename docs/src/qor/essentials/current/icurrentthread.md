# ICurrentThread contract

The base interface for the platform-specific representation of the current
thread of execution, together with `ThreadMemorySource`, the interface through
which a platform can supply thread-scoped memory.

## The contract

- The interface describes thread priority (an ordered ladder from idle to
  realtime), thread name, CPU affinity (a per-CPU boolean mask) and a
  thread-local memory source.
- Every operation has a default body that reports "not supported" or a benign
  default: getters return an empty optional, setters return false, and the
  priority getter defaults to normal. A platform overrides only what it
  supports; the defaults mean an unimplemented operation never fails hard.
- The interface is instantiated as a per-thread singleton: its instancer trait
  declares one instance per thread, so each thread gets its own platform
  implementation and it lives for the duration of that thread.
- A stable GUID identifies the interface for the injection system.

## ThreadMemorySource

- A thread memory source allocates memory scoped to the thread
  (`Source`) and releases it (`Free`). The free operation ignores the caller's
  size argument, because the source knows how much it handed out; the
  parameter exists only to keep the interface uniform.
- The default implementation reports no memory source, so a platform without
  thread-scoped allocation simply leaves the getter unoverridden and callers
  read the empty optional.

## What implementers assume

- Callers treat a false setter result or an empty optional getter as
  "unsupported on this platform", not as an error to retry.
- The priority ladder is ordered by enum value; a platform maps its native
  range onto the ladder.
- Note the asymmetry with `ICurrentProcess`: the thread ladder carries
  distinct lowest and highest rungs and starts at a different value from the
  process ladder, so the two enums are not interchangeable. Callers that move
  a priority between the thread and process contexts must map explicitly.

## Relationship to the seam

Implementers register a concrete type against this interface through the
injection system and export `ImplementsICurrentThread()` (declared in
`currentthread.h`). `CurrentThread` is the consumer-facing handle that
forwards to the per-thread implementation; see there for the lifetime rules.