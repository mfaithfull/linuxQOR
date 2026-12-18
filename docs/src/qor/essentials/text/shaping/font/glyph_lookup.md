# font/glyph_lookup contract

The codepoint-to-glyph mapping subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It resolves a Unicode codepoint to a glyph id
through the font's cmap table and builds a full glyph record. These are public
(non-static) functions of the ported header; the exported interface is decided
in plan Step F.

- `kbts_CodepointToGlyphId`: walks the cmap table — formats 0, 2, 4, 6 and
  12/13 — to resolve a codepoint to a glyph id; returns the codepoint itself
  when the font is invalid or carries no cmap.
- `kbts_CodepointToGlyph`: builds a `kbts_glyph` for a codepoint: the Unicode
  properties (joining type, flags, syllabic class and position, combining
  class, USE class, parent info), the cmap glyph id, and the glyph classes
  from the font's GDEF table, falling back to a Unicode-flag-derived class
  for fonts without glyph classes.

The block depends on the cmap record types from font/ttf_tables.h, the
unaligned read helpers from earlier content in qor_textshaping.h and
`kbts__GlyphClasses` from font/blob.h, and the Unicode property lookups from
ucd/tables.h; it is included at its extraction point in qor_textshaping.h and
must keep compiling.