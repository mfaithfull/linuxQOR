# ProfileReceiver contract

`ProfileReceiver` is the default `IProfileReceiver` implementation: it records each
reported duration as an informative log entry, making the profiling facility a logging
channel consumer rather than a standalone timer system.

## Behaviour

- The class is a flyer over `IProfileReceiver`: constructing it pushes it onto the flyer
  stack and destroying it pops it, so a live instance is reachable as the current receiver
  for the duration of its lifetime.
- `Profile(duration, context)` formats the duration as microseconds and issues it through
  the informative log channel, passing the supplied function context through so the entry
  carries call-tree identity when one exists.
- GUID and reference traits are declared for the type, giving it the standard identity and
  reference handling the flyer machinery expects; the interception layer obtains instances
  through the reference mechanism rather than direct construction in general use.

## Guarantees and assumptions

- Push and pop are strictly paired with construction and destruction; an instance that is
  leaked never pops, which is why the class is destroyed through normal lifetime.
- Logging is best-effort: the receiver assumes the informative log channel is available
  and does not verify delivery.
- The class depends on the flyer, log and reference subsystems; those carry their own
  contracts, and this header records only the receiver's role as the default sink.