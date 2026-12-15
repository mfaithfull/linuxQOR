# object_header contract

The header embedded at the front of every shaping object: a
`reference_count_t`, a writability flag, and a pointer to the object's
`user_data_array_t`. Objects such as `face_t`, `blob_t`, `buffer_t` and
`font_funcs_t` embed it as their first member so that reference
counting and per-object user data are handled uniformly.

## Contract

- The header is a layout commitment: every shaping object begins with
  the same refcount / writable / user-data triple.
- All members are private and the header exposes no accessors, so in
  its current form nothing outside an object can read the refcount,
  change the writability flag, or attach user data through it. The
  refcounting and user-data machinery is laid out but not yet reachable
  from the embedding objects; any lifecycle code built on it must be
  added before the header can carry its intended contract.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.