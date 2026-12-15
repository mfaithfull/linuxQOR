# mutex contract

`mutex_t` is an alias for `std::recursive_mutex` in namespace `qor::qb`,
vendored from HarfBuzz.

## Contract

Shaping locks are recursive so that teardown paths — for example
draining a lockable set, which unlocks mid-loop to run user destroy
callbacks and relocks — can re-enter a guarded region without
deadlocking. Callers must not assume mutual exclusion against themselves:
the same thread may hold and re-acquire the lock freely.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.