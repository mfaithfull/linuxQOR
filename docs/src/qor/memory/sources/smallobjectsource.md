# SmallObjectSource contract

A memory source that routes raw acquisition to `SmallObjectHeap`, the per-thread special heap
for small allocations in the thread-memory subtree. Types that declare `SmallObjectSource`
through `qor_pp_declare_source_of` have their small chunks served by a thread-local heap
rather than by the global heap.

## Behavior

- `Source` acquires `byteCount` bytes from a `SmallObjectHeap` instance reached through the
  QOR reference mechanism (`new_ref<SmallObjectHeap>`). The heap is a thread singleton
  obtained by reference, so its lifetime is managed by the reference system and there is no
  static initialization order dependency.
- `Free` forwards the pointer and the byte count to the heap. The size argument is part of
  the contract: the caller must pass the count it requested from `Source`, since the heap
  relies on it to place the chunk back.

## Guarantees and assumptions

- It is stateless and non-instantiable — the constructor and copy operations are deleted — so
  it is used only through its static operations via the `source_of` trait.
- The choice of this source is a sizing decision: it suits types whose chunks are small
  enough for the small-object heap's discipline. Types with larger or awkwardly sized chunks
  should use a different source.
- Memory acquired here lives on the acquiring thread's heap; releasing it from a context
  whose thread is not the acquiring thread is outside this source's contract.