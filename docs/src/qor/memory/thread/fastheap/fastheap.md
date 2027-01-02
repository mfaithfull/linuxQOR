# fastheap.h contract

The per-thread general-purpose heap of the thread-memory layer. It serves raw byte-range
allocation through size-class buckets whose pages bump-allocate blocks, and it is the
allocator the small-object heap defers larger requests to.

## Design

- Each request is routed to a bucket by size. Bucket page capacity grows geometrically with
  bucket index, and a request lands in the first class whose page capacity exceeds the
  request by a safety margin, so a freshly initialised page can always hold the block.
- The chosen bucket is initialised lazily: its first page is created on demand, so an
  unused size class costs nothing.
- A request too large for any size class raises `memoryexception` from `Allocate` rather
  than returning null; the heap does not silently fail an allocation it cannot route.
  Releasing a block the heap does not own raises `memoryexception`, because a wrong free
  is a programming error rather than a resource condition.
- The heap keeps a running account of allocated bytes, updated when a block is handed out
  and taken back when it is released; `TotalBytesAllocated` reports the account.
- `FastHeap` is declared with `ThreadSingletonInstancer` as its instancer, so references
  resolve to the calling thread's instance. `GetFastHeapHolder` hands out that thread's
  holder, and the `theThreadInstanceHolder` specialisation routes the instancer to it.

## Guarantees and assumptions

- The heap is per-thread state reached through the holder; it offers no concurrent use
  across threads and is not designed to be copied or shared.
- Blocks must be released with the size they were allocated with, because routing to the
  owning bucket depends on the size argument.
- The heap's components source their own storage from the thread heap; the fast heap is not
  the bottom of the memory hierarchy.