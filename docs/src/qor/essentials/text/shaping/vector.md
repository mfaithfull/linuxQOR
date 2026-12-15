# vector contract (vector.hh)

An owning growable array in namespace `qor::qb`, vendored from HarfBuzz.
`vector_t<Type, sorted>` manages a heap buffer through the subset's
malloc/realloc family, tracks an error state by making `allocated`
negative, and exposes array and sorted-array views plus push, pop,
remove, sort and search operations. `hb_sorted_vector_t` is the sorted
alias.

## Contract

- Ownership: the vector frees its buffer only when it owns it
  (`allocated` neither zero nor negative). `steal()` transfers ownership
  of the backing storage to the caller and leaves the vector empty;
  `recycle_buffer()` adopts a previously detached buffer.
- Error state is sticky: after an allocation failure `in_error()` is
  true and operations become no-ops until `reset()` or `reset_error()`
  clears it. A failed shrink is tolerated — storage may remain larger
  than requested.
- Ordinary growth never shrinks storage; `alloc_exact` may reduce it.
- `operator[]` clamps to a null element on out-of-range indices rather
  than trapping.
- Sorted variants expose binary search only when `sorted` is true;
  removal from an unordered vector is unordered (the tail item is moved
  into the removed slot).
- Items declaring `realloc_move` may be relocated by realloc; other
  item types are moved item-by-item into fresh storage on growth.
- `fini()` destroys non-trivially-destructible items and frees owned
  storage.

## Usage notes

Partial vendoring: depends on helper families and on the
`hb_array_t`/`hb_sorted_array_t` type aliases that this tree does not
define, so the header is not standalone-compilable. The `.hh` extension
deviates from the tree's `.h` convention.