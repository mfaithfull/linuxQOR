# rcu_guarded contract

`qor::rcu_guarded<T>` is derived from libguarded (Barbara Geller, Ansel
Sermersheim; BSD 2-Clause, attribution kept after the QOR header). It
pairs a value `T` with handles that mediate read-only and write access,
deferring the actual RCU lock until the handle is first dereferenced.

## Access contract

- `lock_read()` and `lock_write()` hand out a `read_handle` or
  `write_handle` over the guarded object. Neither handle acquires the
  RCU lock at creation; the lock is taken lazily on the first
  `operator*`/`operator->` and released by the handle's destructor,
  which unlocks only if the handle was actually accessed.
- `read_handle` exposes `const T` and uses the `rcu_read_guard` type
  that `T` itself must provide; `write_handle` exposes `T` and uses
  `T::rcu_write_guard`. The guarded type therefore owns the RCU
  mechanism; `rcu_guarded` only sequences it per handle.
- A handle that is never dereferenced never locks and never unlocks,
  which makes short-circuited access free.

## What it assumes of callers

- `T` must define `rcu_read_guard` and `rcu_write_guard` types with
  `rcu_read_lock`, `rcu_read_unlock`, `rcu_write_lock` and
  `rcu_write_unlock` members, as `qor::rcu_list` does.
- Handles are copyable with the default operations; copying a handle
  duplicates the lock state, so a copied handle can unlock on its own
  destruction. Callers should treat a handle as move-only in practice.
- The guarded object is non-copyable and non-movable by construction
  (it is held by value), so its address is stable for the lifetime of
  the wrapper.