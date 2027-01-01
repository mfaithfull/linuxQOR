# ReleaseAllocator contract

The production allocator. It presents the same allocation surface as the other allocators in
this subtree — `Allocate`, `Free`, `Reallocate` — while keeping per-chunk overhead to the
minimum needed to release memory safely. It is the default `allocator_of<T>` in release
builds (when `NDEBUG` is defined); debug builds use `DebugAllocator`, which carries the same
shape plus diagnostic record fields.

## Layout and lifecycle

- Raw memory is acquired from `source_of<T>::type`; the allocator owns the layout of the
  chunk: a small record holding the element count and total size acquired, followed by
  `count` elements of `T`.
- `Allocate` constructs every element, either default-constructed or from the supplied
  arguments, and returns a pointer to the first element. The record sits behind the returned
  pointer.
- `Free` destructs each element named by the record, then returns the whole chunk to the
  same source. Passing null is a no-op.
- `Reallocate` with preserve (the default) allocates a new chunk, copies elements for the
  smaller of the old and new counts, then frees the old chunk. Without preserve it frees and
  allocates fresh.

## Guarantees and assumptions

- `Free` sanity-checks the recorded size before releasing and throws `memoryexception` when
  the chunk implied by the record would be larger than what was acquired, so a corrupt or
  foreign pointer surfaces as an exception instead of silent heap corruption.
- The allocator assumes the source selected for `T` is stable between allocation and
  deallocation, and that `T` is destructible, since `Free` destructs every recorded element.
- It is a stateless utility: the constructor is deleted and all operations are static, so
  callers use it through the `allocator_of` trait.