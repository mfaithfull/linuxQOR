# frozen bits pmh contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header), following the minimal perfect hash scheme
described on Steve Hanov's blog. Builds the two-table perfect hash that
the frozen unordered containers use for O(1) constexpr lookup.

## Construction contract

- Keys are bucketed by hashing each key with a random seed; a seed is
  rejected and redrawn whenever any bucket exceeds the bucket maximum
  (about twice the square root of the table size), so construction
  loops until a collision-free bucketing is found.
- Duplicate keys are rejected at this stage: the builder asserts that
  no two items compare equal, which is a compile-time failure in
  constant evaluation.
- Buckets are processed largest-first. A bucket of one item stores its
  item index directly; a bucket of several items redraws a seed until
  a second hashing places all its items into free slots of the second
  table. Unused slots carry the sentinel "one past the end" value, so
  lookup never needs the key-equality predicate to distinguish real
  entries.

## Lookup contract

`pmh_tables::lookup` always returns a valid index into the item array —
the perfect hash guarantees no misses — so callers must confirm the
result with the key-equality predicate before treating it as a hit.
The frozen unordered containers do exactly that in their `find`
implementations.

Upstream Frozen semantics apply otherwise.