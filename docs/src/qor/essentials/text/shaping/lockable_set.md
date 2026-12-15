# lockable_set contract

A set-like vector in namespace `qor::qb`, vendored from HarfBuzz, whose
every mutating operation is wrapped in a caller-supplied lock protocol:
`lock_t` must provide `lock()` and `unlock()`.

## Contract

- The caller supplies the lock; every public operation locks before
  touching the vector and unlocks before returning, so the vector itself
  carries no internal synchronisation.
- Item requirements: `item_t` must be copy-assignable and provide
  `fini()` for teardown of displaced items — `remove` and
  `replace_or_insert` rely on this.
- `replace_or_insert` returns the stored item, or null when the item
  already exists and replacement was not requested, or when the storage
  is in an error state.
- `fini` drains items under the lock but destroys displaced items
  outside the critical section, so user destroy callbacks never run
  while the lock is held.
- The set assumes the underlying vector provides the search operations
  it calls; callers should verify each operation instantiates against
  the vector's actual interface before relying on it.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.