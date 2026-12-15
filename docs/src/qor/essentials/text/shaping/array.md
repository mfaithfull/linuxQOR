# array contract (array.hh)

Non-owning view types over raw element storage, vendored from HarfBuzz
into namespace `qor::qb`. `array_t<Type>` pairs a pointer with a length
and implements the subset's iterator protocol (random access, forward
and backward stepping, bounds-clamped item access). `sorted_array_t`
adds binary search over data known to be sorted by the comparator used
to build it. `hb_bytes_t` and `hb_ubytes_t` are byte views with
memcmp-based equality and fast hashing.

## Contract

- `array_t` never owns or frees its storage. `fini()` is only valid when
  the array came from the subset's allocator family, and the caller
  promises to free it.
- Iteration clamps at the bounds: out-of-range access yields a shared
  null "crap" element rather than undefined behaviour, so algorithms can
  run off the end of a short array without checking.
- `sub_array` and `truncate` never extend past the original range;
  `reverse` swaps within `[start, end)` and clamps the range to the
  array.
- `qsort` mutates in place and returns a `sorted_array_t` view; the
  comparator follows the C qsort convention (negative / zero /
  positive). The default `qsort` requires the element type to expose a
  static `cmp`.
- `sorted_array_t::bsearch` requires the data to actually be sorted by
  the comparator that produced it; a miss reports the insertion
  position according to the requested not-found policy.

## Usage notes

This is a partial vendoring: it relies on iterator, hashing, sorting
and null-object helpers (`hb_iter_with_fallback_t`, `Null`, `Crap`,
`hb_hash`, `hb_qsort`, the serialization and sanitization contexts)
that are not present in this tree, so the header cannot compile
standalone. The `.hh` extension deviates from the tree's `.h`
convention.