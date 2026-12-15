# frozen unordered_set contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `qor::frozen::unordered_set` is the set
counterpart of `unordered_map`: a fixed array of `N` keys with a
constexpr minimal perfect hash built by `bits::make_pmh_tables`.

- Storage sizing and table construction follow the unordered map
  contract; the default hasher is `elsa<Key>`.
- Lookup hashes the key, reads the candidate index from the tables and
  confirms it with the key-equality predicate; a hash false positive is
  rejected. A three-argument `find` accepts an explicit hasher and
  equality for callers that need a different pair than the stored one.
- Iteration order is the stored array order, not hash order.
- A deduction guide under `qor_pp_has_deduction_guides` derives the
  size from the number of arguments, mirroring upstream Frozen.

Duplicate keys are rejected at construction by the table builder's
uniqueness check. Upstream Frozen semantics apply otherwise.