# range.h contract

`range_t` is an inclusive codepoint range with a comparator suitable
for binary search over a sorted array of ranges.

## Contract

- The range is inclusive on both ends.
- Arrays of `range_t` searched with `cmp` must be sorted by start and
  must not overlap; the comparator locates the range containing a
  codepoint, or the nearest position otherwise.
- The comparator has the C-style binary-search callback shape: a
  `codepoint_t*` key against a `range_t*` item.