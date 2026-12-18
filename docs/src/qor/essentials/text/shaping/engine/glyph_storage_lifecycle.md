# engine/glyph_storage_lifecycle contract

Glyph-storage lifecycle and glyph iteration, extracted verbatim from qor_textshaping.h
(plan Step C). It owns the setup, glyph iteration (entry and walk), clearing,
teardown and glyph insertion of a `kbts_glyph_storage`: the arena wiring, the
lazily-initialized doubly linked list sentinels, and the public push/init/free
and glyph-iterator API. The internal glyph manipulation helpers
(`kbts__InsertGlyphBefore` and friends) live in engine/glyph_storage_ops.h; this
fragment is the public lifecycle surface on top of them.

- `kbts__EnsureGlyphStorageInitialized`: file-internal — lazily initializes the
  two DLLIST sentinels (`GlyphSentinel` and `FreeGlyphSentinel`) when
  `GlyphSentinel.Next` is still null, so a zeroed storage becomes usable on
  first use.
- `kbts_InitializeGlyphStorage`: public — zeroes the storage and wires its arena
  to the caller-supplied `kbts_allocator_function` + data; returns 1 on success,
  0 when `Storage` is null.
- `kbts_InitializeGlyphStorageFixedMemory`: public — zeroes the storage and
  initializes its arena over caller-provided fixed memory via
  `kbts__InitializeFixedMemoryArena`; requires `MemorySize > 0`.
- `kbts_ActiveGlyphIterator`: public — ensures initialization, then returns a
  `kbts_glyph_iterator` positioned at the head of the active glyph list
  (`GlyphSentinel.Next`); returns a zeroed iterator when `Storage` is null or
  the storage is in an error state.
- `kbts_GlyphIteratorIsValid`: public — whether the iterator's current glyph is
  still a valid glyph in the storage (`kbts__GlyphIsValid`); appended in a later
  cut so the iterator's walk methods sit beside their factory.
- `kbts_GlyphIteratorNext`: public — advance the glyph iterator, returning the
  current glyph (1) while it is valid, else 0; appended alongside the above.
- `kbts_ClearActiveGlyphs`: public — moves every active glyph onto the free list
  (splicing the active list onto the tail of `FreeGlyphSentinel`) and then
  re-initializes `GlyphSentinel`; the splice is guarded by
  `kbts__GlyphIsValid(Storage, First)` so an empty/invalid list is skipped.
- `kbts_FreeAllGlyphs`: public — frees the storage's arena via `kbts__FreeArena`
  and re-initializes both sentinels.
- `kbts_PushGlyph`: public — ensures initialization, builds a glyph template
  (via `kbts_CodepointToGlyph` when a `Font` is supplied, otherwise a minimal
  template carrying just the codepoint and config while keeping the caller's
  UserId) and inserts it before `GlyphSentinel` via `kbts__InsertGlyphBefore`;
  returns the new glyph or null when the storage is in an error state.

The block depends on content above the extraction point: the DLLIST sentinel
initialization macro from font/ttf_byteswap_tables.h; the arena helpers
(`kbts__InitializeFixedMemoryArena`, `kbts__FreeArena`) from core/allocator.h;
the glyph-validity test (`kbts__GlyphIsValid`) from engine/lookup_filter.h; the
glyph insertion helper (`kbts__InsertGlyphBefore`) from
engine/glyph_storage_ops.h; the codepoint-to-glyph mapping
(`kbts_CodepointToGlyph`, declared in the aggregate public section and defined
in font/glyph_lookup.h); the zero macro from core/macros.h; the glyph-storage,
glyph, glyph-iterator, glyph-config, font and allocator types from core/types.h;
and `std::memset` from the standard includes. It is included at its extraction
point in qor_textshaping.h and must keep compiling.