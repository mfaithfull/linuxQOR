# pool.h contract

The pool instancer: a bounded, reusable set of instances per type. It hands out instances from
a free list, constructs new ones only while the pool's limit allows, and takes released
instances back into the free list instead of returning them to the factory.

## What it guarantees

- Per-type pools. Each type has its own holder, formed on first use and living for the rest of
  the process, so pool state is never shared between types and never has to be created or
  destroyed by a caller.
- Bounded supply. The limit is the `pool_size_of<T>` trait, so capacity is a compile-time
  property declared alongside the type, and it can be adjusted at run time for a pool whose
  natural size turns out to be wrong.
- Reuse before allocation. A request prefers a released instance over a fresh construction, so
  steady-state use of a pooled type stops allocating.
- Serialised state. Pool state is guarded by a recursive mutex, so requests, releases and
  draining are safe from several threads, and a caller that re-enters the pool from within its
  own use of it does not deadlock against itself.
- Teardown returns the pool's spare instances to their factory, so a pooled type's unclaimed
  instances are not left dangling when the holder goes away.

## What is not yet a guarantee

- The pool-empty case is unsettled. What a caller should receive when the limit has been
  reached and nothing is free is not defined, and the intended answer is a pluggable policy
  rather than a fixed one. Callers must not assume waiting, failure, or a borrowed in-use
  instance in that situation.
- Instance accounting around array requests is likewise unfinished, so the count of instances a
  pool believes it holds is not something to depend on.

## Assumptions

- Assumes the type's factory can construct and dispose `T`, and that a released instance is
  given back to the pool of the same type it came from.
- Assumes the reference type can deflate an instance on release and inflate one on reuse; that
  is what makes a previously used instance safe to hand out again.
- Assumes instances put back are still usable and correctly formed. The pool performs no
  validation and keeps no record of who holds what.
- Because the pool is per process, capacity is a global property of the type, not a per-caller
  one.