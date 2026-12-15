# ICurrentProcess contract

The base interface for the platform-specific representation of the containing
process. It is the process-wide counterpart of `ICurrentThread`: where the
thread interface describes one thread, this describes the process as a whole.

## The contract

- The interface describes affinity (a per-CPU boolean mask) and priority
  (an ordered ladder from idle to realtime).
- Every operation has a default body that reports "not supported" rather than
  failing: getters return an empty optional, setters return false. A platform
  that cannot honour an operation simply does not override it, and the caller
  reads the optional or the false as "unsupported" instead of handling a
  failure.
- The interface is instantiated as a process-wide singleton: its instancer
  trait declares a single instance shared by the whole process, in contrast
  to the per-thread instancer used for `ICurrentThread`.
- A stable GUID identifies the interface for the injection system, so a
  platform implementation registers itself against the interface rather than
  against a concrete type.

## What implementers assume

- Implementers override only the operations their platform supports and keep
  the defaults for the rest; overriding is the only way to change behaviour.
- The priority ladder is ordered by enum value; a platform maps its native
  priority range onto the ladder and reports the closest supported level.
- Setters return whether the request was honoured. A false result is a normal
  outcome, not an error condition.

## Relationship to the seam

The interface header is what implementers include. The linkage announcement
(`ImplementsICurrentProcess()`) is declared in `currentprocess.h`; see there
for the implementer/consumer split and the reason the two headers must not be
mixed in one translation unit.