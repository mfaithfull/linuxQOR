# IProfileReceiver contract

`IProfileReceiver` is the pure-virtual sink that profilers report to: one method receiving
an elapsed duration and an optional function context.

## Contract

- The duration is always expressed in microseconds; implementations do not need to convert
  and must not assume any other unit.
- The context argument may be null. The scope profiler passes null because it knows only
  its own scope; contexts carrying call-tree identity are supplied by the interception
  machinery when a profile is attributed to a known function. Implementations must tolerate
  null and must not dereference the context unconditionally.
- The interface is a struct with a virtual destructor implied by its virtual method;
  receivers are used polymorphically through base pointers or references and are never
  owned by profilers.
- The interface depends on the interception headers for the context type, which is the
  only coupling this header has outside the profiling subtree.

## Guarantees and assumptions

- Reporting is synchronous and fire-and-forget: the profiler calls `Profile` at scope exit
  and expects no acknowledgement, no back-pressure and no exceptions to propagate.
- The interface assumes implementations are thread-safe if they are reached from
  instrumented code running on more than one thread; the interface itself adds no
  synchronisation.