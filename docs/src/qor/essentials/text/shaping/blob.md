# blob contract

A byte buffer with a memory-mode label, in namespace `qor::qb`.
`blob_t` (vendored from HarfBuzz) carries an object header, a data
pointer and length, an `hb_memory_mode_t` (duplicate, read-only,
writable, read-only-may-make-writable), and user data with an optional
destroy callback. `as_bytes` and `as<Type>` expose the contents as byte
and typed views; `blob_ptr_t` is a null-tolerant smart-pointer view over
a blob.

## Contract

- A blob never frees memory it does not own; the mode records whether
  the bytes may be mutated and whether they may be made writable in
  place. The writability transitions are declared here and implemented
  by whoever owns the blob's memory.
- The destroy callback runs at most once: on replacement of the user
  data or on destruction. `replace_buffer` destroys the previous user
  data only when the buffer pointer actually changes.
- `blob_ptr_t` never dereferences a null blob; `get_length` on a null
  blob is undefined.

## QOR addition: blob recycling

Encoders that produce a sized output per render can hand the output blob
back through a recycle slot so the buffer and blob handle are reused
across renders instead of churned through malloc/free. A blob is
identified as recyclable by the address of `recycle_data_destroy`. The
protocol is:

- `recycle_acquire` obtains a buffer of at least the requested size,
  growing a recycled buffer with a ramp or allocating fresh storage; when
  realloc fails it returns the old buffer via `out_replaced_buf` for the
  caller to free after `recycle_finalize`.
- `recycle_finalize` commits the buffer to a blob — updating the recycled
  blob when one was passed, otherwise creating a new blob whose destroy
  closure marks it recyclable.
- `recycle_abort` discards an uncommitted buffer without touching the
  recycled blob's own storage.
- `recycle_stash` parks a blob as the next round's recycled output,
  destroying any previously stashed blob; null and the empty singleton
  blob are treated as "drop".

Callers must free a replaced buffer after `recycle_finalize` and must
not keep using a stashed blob after it has been recycled again.

Provenance: the blob core is HarfBuzz-derived (namespace changed to
`qor::qb`); the recycling helpers are QOR-authored and depend on
allocation and blob-lifecycle helpers (`hb_malloc` family,
`hb_blob_create`, `hb_blob_get_empty`, `hb_blob_destroy`,
`hb_nonnull_ptr_t`) that are not present in this tree.