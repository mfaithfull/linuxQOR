# ucdtable.h contract

`ucdtable.h` is generated Unicode Character Database property data in
HarfBuzz's hb-ucd packtab encoding: byte streams (`ucd_u8`, `ucd_u16`,
`ucd_i16`), a script index map, decomposition maps, and the accessor
expressions that read them.

## What it guarantees

- Each accessor (`ucd_gc`, `ucd_ccc`, `ucd_sc`, `ucd_bmg`, `ucd_dm`)
  is total over all `uint32_t` inputs: outside the codepoint range the
  tables cover, it returns a sentinel — `UNASSIGNED` for category,
  `NOT_REORDERED` for combining class, the `UNKNOWN` script index for
  script, 0 for mirroring, 0 for "no decomposition".
- The accessor expressions and the table layout are generated
  together: the packtab bit expressions in the accessors encode the
  shape of the byte streams, so regenerating the data for a different
  Unicode version must regenerate the accessors too. Hand-editing one
  without the other breaks every lookup.
- The decomposition maps are shared by compose and decompose: compose
  binary-searches the two-codepoint maps by (base, mark) pair, while
  decompose indexes them by the value `ucd_dm` returns for a
  precomposed codepoint. The two uses must stay consistent when the
  tables are regenerated; the index chain from `ucd_dm` into the
  concatenated maps is a generator guarantee, not something the
  accessors re-check.
- The composition/decomposition pair encoding keeps the mark field
  offset by the start of the combining diacritical marks block, so a
  stored mark decodes back to its real codepoint.

## Provenance and regeneration

- The data is derived from HarfBuzz's hb-ucd custom encoding, which
  the file notes at its encoding helpers. There is no generator in the
  tree and no in-file note of the Unicode version; regeneration
  requires the upstream hb-ucd tooling for the target Unicode version,
  producing the same packtab layout.
- The file carries only the QOR header; the original HarfBuzz
  attribution is not recorded (see findings).
- The arrays are namespace-scope statics in a header, so each
  translation unit that includes them gets its own copy; only the
  translation units that perform lookups need them.