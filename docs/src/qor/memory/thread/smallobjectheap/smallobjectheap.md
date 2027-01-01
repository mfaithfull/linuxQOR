# smallobjectheap.h contract

The per-thread heap of fixed-size object units: the fast path for small allocations in the
thread-memory layer. Requests beyond the small-object range — larger than a page can hold
— are deferred to `FastHeap`.

## Design

- Unit sizes form a geometric series of size classes, and a bucket exists per class.
  Buckets are created on first use of their class and destroyed when they empty and hold
  no cached pages, so an idle size class releases its memory.
- Each allocation is accounted at its bucket's unit size rather than the requested size,
  so the running total reflects the memory the heap actually manages. The high-water mark
  of the total is tracked alongside it; `TotalAllocation` and `PeakAllocation` report the
  account.
- `SetCacheLimit` sets, for every existing bucket, how many emptied pages it may retain
  for reuse instead of releasing them.
- Releasing a block the heap cannot free raises `memoryexception`.
- `SmallObjectHeap` is declared with `ThreadSingletonInstancer` as its instancer, so
  references resolve to the calling thread's instance. `GetCurrentSmallObjectHeap` hands
  out that thread's holder, and the `theThreadInstanceHolder` specialisation routes the
  instancer to it.

## Guarantees and assumptions

- The caller must free a block with the size it was allocated with: routing depends on the
  size argument, and a mismatched free targets the wrong bucket.
- Allocation and release are operations on the calling thread's instance; no concurrent
  use across threads is offered.
- The destructor releases every bucket the heap still holds, so heap teardown returns the
  thread's small-object memory.