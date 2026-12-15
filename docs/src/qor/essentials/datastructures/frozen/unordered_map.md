# frozen unordered_map contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `qor::frozen::unordered_map` is a
compile-time unordered map backed by a minimal perfect hash built by
`bits::make_pmh_tables` over a fixed array of `N` pairs.

- The storage size is the next power of two above `N`, doubled for
  small `N` (below 32) to keep the collision rate down; the tables are
  built constexpr at construction from the hash, the key-equality
  predicate and a default PRG.
- Lookup hashes the key, reads the index from the perfect-hash tables
  and confirms it with the key-equality predicate, so a false positive
  from the hash is rejected and reported as `end()`. `at` throws (or
  aborts) on a missing key.
- Iteration order is the stored array order, which is the construction
  order of the items, not hash order.
- The default hasher is `anna<Key>` (the integral `elsa`); note that
  the `make_unordered_map` factories default to `elsa<T>` instead — the
  two defaults differ, and callers relying on the factory's hash should
  pass it explicitly when it matters.

Duplicate keys are rejected at construction by the table builder's
uniqueness check. Upstream Frozen semantics apply otherwise.