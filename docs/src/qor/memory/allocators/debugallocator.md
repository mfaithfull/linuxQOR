# DebugAllocator contract

The diagnostic allocator. It presents the same allocation surface the rest of the memory
layer expects, but prefixes every chunk it acquires with a small record so that each
allocation can be traced and validated on release. It is the default `allocator_of<T>` in
debug builds (when `NDEBUG` is undefined); release builds fall back to `ReleaseAllocator`.

## Layout and lifecycle

- Raw memory is acquired from `source_of<T>::type`; the allocator owns the layout of the
  chunk: a fixed record, followed by `count` elements of `T`. The record captures the
  element count, the total byte size acquired, and location information for the allocation
  request, used for diagnostics.
- `Allocate` constructs every element, either default-constructed or from the supplied
  arguments, and returns a pointer to the first element. The record sits behind the returned
  pointer and is invisible to the caller.
- `Free` destructs each element named by the record, then returns the whole chunk to the
  same source. Passing null is a no-op.
- `Reallocate` with preserve (the default) allocates a new chunk, copies elements for the
  smaller of the old and new counts, then frees the old chunk. Without preserve it frees and
  allocates fresh, discarding the elements.

## Guarantees and assumptions

- `Free` validates before releasing: if the size implied by the recorded element count
  exceeds what was acquired, it throws `memoryexception` rather than handing the source a
  corrupt size.
- The allocator assumes the source selected for `T` does not change between allocation and
  deallocation, and that `T` has a usable destructor, since `Free` destructs every element.
- It is a stateless utility: the constructor is deleted and everything is static, so callers
  reach it through the `allocator_of` trait rather than by naming it directly.
- The location information recorded is a diagnostic hint about where an allocation was
  requested, not a promise of call-stack provenance; consumers should treat it as
  best-effort debugging context.