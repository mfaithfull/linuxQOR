# font/glyph_lookup contract

The codepoint-to-glyph mapping subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It resolves a Unicode codepoint to a glyph id
through the font's cmap table and builds a full glyph record. Both functions are
public (declared in api.h); the exported interface is decided in plan Step F.

- `kbts_CodepointToGlyphId`: walks the cmap table — formats 0, 2, 4, 6 and
  12/13 — to resolve a codepoint to a glyph id; returns the codepoint itself
  when the font is invalid or carries no cmap.
- `kbts_CodepointToGlyph`: builds a `kbts_glyph` for a codepoint: the Unicode
  properties (joining type, flags, syllabic class and position, combining
  class, USE class, parent info), the cmap glyph id, and the glyph classes
  from the font's GDEF table, falling back to a Unicode-flag-derived class
  for fonts without glyph classes.

Per plan Step D both definitions left the header as external-linkage definitions
in font/glyph_lookup.cpp. They are public, so per the declaration-ownership rule
their declarations live in api.h (the single source for public declarations) and
are not repeated in this subsystem header; the header therefore declares nothing
and keeps an empty namespace block — the first subsystem header to end up with no
declarations, because both of its functions are public and it has no internal
helpers, typedefs or macros. The block carries no static data tables and no
allocation sites. (Note: codec/utf.h and core/types.h still carry duplicated
public declarations from before this rule was applied — a known inconsistency to
revisit, not introduced here.)

The block depends on the cmap record types from font/ttf_tables.h, the
unaligned read helpers from core/types.h, `kbts__GlyphClasses` from font/blob.h,
the Unicode property lookups from ucd/tables.h, and the pointer/array macros from
core/macros.h; it is included at its extraction point in qor_textshaping.h and
must keep compiling.