# FastSource contract

A memory source that routes raw acquisition to `FastHeap`, the per-thread special heap from
the thread-memory subtree. Types that declare `FastSource` through `qor_pp_declare_source_of`
get allocation served by a heap local to the current thread rather than by the global heap,
which is the fast path of the source layer.

## Behavior

- `Source` acquires `byteCount` bytes from a `FastHeap` instance reached through the QOR
  reference mechanism (`new_ref<FastHeap>`). Because the heap is a thread singleton obtained
  by reference, its lifetime is managed by the reference system, not by this source, and no
  static initialization order is involved.
- `Free` forwards the pointer and the byte count to the heap. Unlike `DefaultSource`, the
  size argument is part of the contract: the caller must pass the same count it requested
  from `Source`, since the heap relies on it to place the chunk back.

## Guarantees and assumptions

- It is stateless and non-instantiable — the constructor and copy operations are deleted — so
  it is used only through its static operations via the `source_of` trait.
- Memory acquired here lives on the acquiring thread's heap; releasing it from a context
  whose thread is not the acquiring thread is outside this source's contract.