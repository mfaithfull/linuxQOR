# algs contract

Small self-contained helper set vendored from HarfBuzz into namespace
`qor::qb`. It provides the primitive operations shared by the shaping
subset and the Unicode module: a NULL-safe `hb_memset`, unsigned range
membership tests `hb_in_range`/`hb_in_ranges` (variadic over several
ranges), `ARRAY_LENGTH` for static arrays, and a stride-based binary
search `hb_bsearch`/`hb_bsearch_impl` that accepts extra comparator
arguments.

## Contract

- `hb_in_range`/`hb_in_ranges` accept only unsigned types (static
  assertion) and rely on wrap-around subtraction, so the answer is
  correct for any `u`, inside or outside `[lo, hi]`.
- `hb_bsearch` requires `base` to be sorted according to `compar`
  (C convention: negative / zero / positive). Elements are addressed by
  byte stride rather than by `T*` arithmetic, so it works over packed
  records. A miss yields nullptr; the insertion position is not returned.
- `hb_memset` tolerates a NULL pointer with zero length, which plain
  `memset` does not.

## Usage

The Unicode module consumes `hb_in_range`/`hb_in_ranges` for codepoint
block membership tests; the shaping code is intended to consume the
binary search. This header is a live dependency of `qor::unicode` even
though the shaping module itself is not currently built.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.