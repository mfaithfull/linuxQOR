# common contract

The primitive vocabulary shared by the shaping subset, in namespace
`qor::qb`, vendored from HarfBuzz: fixed-width typedefs (`bool_t`,
`tag_t`, `position_t`, `codepoint_t`, `mask_t`), the `_var_int_t` union
used to alias the private bytes of glyph info and position records, the
`direction_t` enumeration with its classification macros,
`destroy_func_t` for user-data teardown, `glyph_extents_t`, and the
opaque `language_t` tag.

## Contract

- `direction_t` uses HarfBuzz's bit encoding: LTR is the base value,
  and the two low bits select the backward and vertical variants
  respectively. The `HB_DIRECTION_IS_*` macros and `HB_DIRECTION_REVERSE`
  depend on that encoding, so any reimplementation must preserve the
  values.
- `HB_DIRECTION_IS_VALID` accepts exactly the four defined directions;
  zero is invalid.
- `glyph_extents_t` is a bearing/width/height record in font units, not
  a box; the box view lives in geometry.
- `language_t` is a pointer to an implementation struct whose first
  element is an embedded `char s[1]`; callers treat it as an interned
  NUL-terminated string.
- `hb_direction_from_string` and `hb_direction_to_string` are declared
  here but not defined anywhere in the tree; a caller would fail to
  link until definitions are supplied.

## Usage

Consumed by the shaping subset and by `qor::unicode`, which includes
this header for `bool_t` and the direction vocabulary. Provenance:
HarfBuzz-derived, namespace changed to `qor::qb`.