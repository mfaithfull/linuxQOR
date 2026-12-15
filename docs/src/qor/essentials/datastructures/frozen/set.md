# frozen set contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `qor::frozen::set` is a compile-time sorted
array set: keys live in a fixed `bits::carray` sorted constexpr at
construction, lookups are binary searches.

- Construction sorts the supplied keys; iteration order is sorted key
  order. `count` answers presence (0 or 1); `find`, `contains`,
  `equal_range`, `lower_bound` and `upper_bound` follow the ordered
  container contract.
- The `N = 0` specialisation is an empty set: every lookup misses.
- `make_set` factories build the set from arrays and `std::array`s.
- A deduction guide under `qor_pp_has_deduction_guides` derives the
  size from the number of arguments, mirroring upstream Frozen.

Key uniqueness is the caller's responsibility. Upstream Frozen semantics
apply otherwise.