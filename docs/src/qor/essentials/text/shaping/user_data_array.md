# user_data_array contract

A mutex-guarded associative store of per-object user data in namespace
`qor::qb`: items are `(key, data, destroy)` triples held in a
`lockable_set_t` over a recursive mutex.

## Contract

- `set` replaces or inserts an entry for a key. Replacing with null data
  and null destroy removes the entry and destroys the previous data. A
  null key is rejected and reported as failure.
- `get` copies the data pointer out under the lock; the caller owns the
  data until the entry is removed or the array is finalised.
- Destroy callbacks run at most once per entry, on removal or on
  `fini`; the entry is cleared before the callback runs, so a callback
  cannot observe or re-insert its own key.
- Thread safety comes from the recursive mutex inside `lockable_set_t`;
  callers may re-enter from a destroy callback.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.