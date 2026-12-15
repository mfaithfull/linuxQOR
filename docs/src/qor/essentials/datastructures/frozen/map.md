# frozen map contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `qor::frozen::map` is a compile-time sorted
array map: the entries live in a `bits::carray` of fixed size `N`,
sorted constexpr at construction, and all lookups are binary searches.

- Construction sorts the supplied items with the value comparator; the
  constructor takes the array by value and applies `bits::remove_cv_t`
  before sorting, so the stored type is the cv-stripped pair array.
- `at` throws (or aborts, per `bits/exceptions.h`) when the key is
  absent; `find`, `contains`, `count`, `equal_range`, `lower_bound` and
  `upper_bound` follow the ordered-container contract over the sorted
  array. Iteration order is sorted key order, not insertion order.
- The `N = 0` specialisation is an empty map: every lookup misses and
  every range is empty.
- `make_map` factories build the map from arrays and `std::array`s,
  including an empty-map form for consistency.

Uniqueness of keys is the caller's responsibility; the container does
not detect duplicates. Upstream Frozen semantics apply otherwise.