# rcu_list contract

`qor::rcu_list<T, M, Alloc>` is derived from libguarded (Barbara Geller,
Ansel Sermersheim; BSD 2-Clause, attribution kept after the QOR header).
It is a singly-linked list maintained with a read-copy-update scheme:
any number of threads may traverse it concurrently, only one thread at a
time may modify it (serialised by the mutex `M`), and in-flight writes
never block readers.

## Concurrency guarantees

- Readers traverse the atomic `next` chain. During a mutation a reader
  sees either the old state or the new state, never a torn view; the
  list head and tail are published with atomic stores after the new
  node's links are in place.
- Erased nodes are not freed at erase time. They are unlinked under the
  write mutex and parked on a zombie chain; the memory is reclaimed only
  when a subsequent reader that registered a read guard finds that every
  zombie older than itself has drained. Iterators held by a reader that
  takes a `read_handle` (via `rcu_guarded`) are therefore never
  invalidated by concurrent erases.
- Plain iterators obtained from `begin()`/`end()` do not register a read
  guard, so the no-invalidation guarantee applies to handle-holding
  readers, not to unregistered traversal.

## Implementation notes

- Node and zombie storage is managed through the rebound allocator with
  `allocator_traits` destroy/deallocate and the `allocate_unique`
  helper from `detail/uptrtrait.h`; this is deliberate low-level memory
  machinery for a lock-free structure and is the exception to the
  usual `new_ref` rule for this folder.
- Write operations (`push_front`, `push_back`, `emplace_front`,
  `emplace_back`, `erase`) hold `M` for their whole body; readers take
  no lock.
- `rcu_write_lock`/`rcu_write_unlock` are aliases of the read-guard
  operations: the write guard exists so that `rcu_guarded` handles can
  name a symmetric interface, while reclamation is driven by reader
  registration only.

## What it assumes of callers

- `T` must be move-constructible and destructible; values are stored
  by value inside nodes.
- The list is non-copyable and non-movable.