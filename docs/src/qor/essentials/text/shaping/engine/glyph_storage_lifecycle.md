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
(`kbts_CodepointToGlyph`, public — declared in api.h, defined in
font/glyph_lookup.cpp); the zero macro from core/macros.h; the glyph-storage,
glyph, glyph-iterator, font and allocator types from definitions.h, and the
glyph-config type (forward-declared in definitions.h, fully defined in
core/types.h); and `std::memset` from the standard includes. It is included at
its extraction point in qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

The eight public functions (`kbts_InitializeGlyphStorage`,
`kbts_InitializeGlyphStorageFixedMemory`, `kbts_ActiveGlyphIterator`,
`kbts_ClearActiveGlyphs`, `kbts_FreeAllGlyphs`, `kbts_PushGlyph`,
`kbts_GlyphIteratorIsValid`, `kbts_GlyphIteratorNext`) are declared in api.h
(the single source for public declarations) and are not repeated here; the one
declaration the header keeps is the internal helper
`kbts__EnsureGlyphStorageInitialized`, de-staticised (`static` drops off) — an
external-linkage definition in engine/glyph_storage_lifecycle.cpp (added to
QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift driver).
The header declares nothing else — no typedefs, no macros, no data. The block
carries no static data tables and no allocation sites: glyph insertion routes
through `kbts__InsertGlyphBefore` (its allocation already marked in
engine/glyph_storage_ops.cpp), the arena wiring points at a caller-supplied
allocator or fixed memory, and `kbts_FreeAllGlyphs` frees rather than
allocates. The in-body notes (the "Free all previous glyphs." splice comment and
the two UserId comments in `kbts_PushGlyph`) travel verbatim with their
definitions. The .cpp takes the aggregate prerequisites in ../ form:
definitions.h (kbts_glyph, kbts_glyph_storage, kbts_glyph_iterator, kbts_font,
kbts_allocator_function, the kbts_glyph_config and kbts_shape_scratchpad forward
typedefs), api.h (the eight public declarations the definitions see, plus
kbts_CodepointToGlyph), core/macros.h (KBTS__ZERO), engine/pipeline.h (kept for
core/types.h's transitive feature-set symbols — the utf.cpp case; also
kbts__feature_id for engine/lookup_filter.h's declarations), core/types.h
(kbts__arena_block and kbts__arena_lifetime, which core/allocator.h's
declarations reference, and the full kbts_glyph_config), font/ttf_tables.h,
font/ttf_unpack.h, font/ttf_byteswap.h and font/ttf_byteswap_tables.h (the
KBTS__DLLIST_SENTINEL_INIT macro the bodies use; the byteswap_tables
declarations pull in ttf_tables, ttf_unpack and ttf_byteswap transitively — the
ttf_classdef.cpp case), engine/lookup_filter.h (kbts__GlyphIsValid; its
declarations reference kbts__unpacked_lookup from font/ttf_unpack.h and
kbts__feature_id from engine/pipeline.h), core/allocator.h
(kbts__InitializeFixedMemoryArena, kbts__FreeArena),
engine/glyph_storage_ops.h (kbts__InsertGlyphBefore) and
engine/glyph_storage_lifecycle.h; ucd/tables.h, segment/classification.h,
font/ttf_access.h, font/ttf_classdef.h, font/ttf_byteswap_subtables.h,
font/blob.h, engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
engine/glyph_list.h, engine/glyph_storage.h, engine/shape_scratchpad.h,
engine/bucketed_glyphs.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h,
engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h, core/hash.h,
engine/shape_config.h, engine/shape_context.h, engine/variation.h and
engine/context_font.h are not needed (the declarations and bodies reference no
UCD/classification/accessor/classdef/subtable/blob/script-shaper/glyph-lookup/
iteration/glyph-list/glyph-storage/scratchpad/bucketed/sequence-lookup/GPOS/
shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/
shape-context/variation/context-font symbols — the script_shaper.cpp precedent).