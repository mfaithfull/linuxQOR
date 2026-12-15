# face contract

The font face, in namespace `qor::qb`, vendored from HarfBuzz. `face_t`
identifies one face within a font collection and provides access to its
tables and metrics.

## Contract

- `reference_table` invokes the caller-supplied callback to obtain a
  blob for a table tag. It returns the empty blob when no callback is
  installed or the callback returns null, so callers never need to
  null-check the result.
- `get_upem` and `get_num_glyphs` cache their values; when unset they
  load lazily from the tables (the loaders are declared here, defined
  elsewhere). `get_num_glyphs` treats the sentinel `UINT_MAX` as "not
  loaded yet".
- The face carries per-shaper data (`hb_shaper_object_dataset_t`) and a
  cache of shape plans as an atomic-head linked list, so concurrent
  shapers can publish reusable plans.
- `hb_ot_face_t table` is the declared storage for the face's OpenType
  tables; the type is not defined in this tree — the header that would
  define it is empty.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`. Depends on
types not vendored here (`hb_blob_t`, `hb_tag_t`,
`hb_get_table_tags_func_t`, `hb_shape_plan_t`).