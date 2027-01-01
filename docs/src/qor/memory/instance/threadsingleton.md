# threadsingleton.h contract

The thread singleton instancer: hands out one instance per thread per type. Each thread that
asks for a type keeps receiving the same instance until it is released or its references run
out, at which point the next request constructs a new one for that thread.

## What it guarantees

- Per-thread instance. The holder is reached through a per-thread accessor rather than a
  process-wide static, so identity is the requesting thread: two threads asking for the same
  type get two distinct instances, and neither can see the other's.
- One instance at a time within a thread. The first request constructs the instance through the
  type's factory; later requests receive it; release returns it to the factory and clears the
  holder so the next request builds a fresh one.
- Only the first request's arguments matter. Once a thread's instance exists, later requests
  return it and their arguments are not applied, so construction parameters are a start-up-time
  decision.
- The holder disposes its reference on the way out, so a thread's instance is returned to its
  factory when that thread's holder goes away.

## Design decisions

- Because the holder is already per thread, requests need no cross-thread synchronisation of
  their own. That is a deliberate consequence of the design and also its limit: the instance is
  not shared, and a caller must not assume it is.
- The holder's state is public in this header because the thread layer that owns the holders
  needs to reach it directly. Callers of the instancer never touch it.
- The accessor for a type's holder is declared here and supplied by whoever owns the type, so
  this header defines the shape of a thread singleton without deciding where its storage lives.

## Assumptions

- Assumes a definition of the per-thread holder accessor exists for each type that selects this
  instancer, and that the thread layer provides storage with thread-local lifetime for it.
- Assumes the type's factory can construct and dispose it.
- Assumes releases arrive through the same route as acquisition, which the reference layer
  provides through the internal deleter.