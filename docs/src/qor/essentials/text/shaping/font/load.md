# font/load contract

Font-file identification and loading, extracted verbatim from qor_textshaping.h
(plan Step C). It covers getting a font from raw bytes: identifying the file
format, selecting the cmap subtable that represents the font's text, parsing the
image into a load state, and testing the load result. Blob construction and the
create/release surface live in font/blob_place.h and font/lifecycle.h.

- `kbts_FontCount`: public — identify the font file by its magic (`ttcf`
  collection, `OTTO`, sfnt 1.0, or an already-built `kbts` blob) and return the
  number of fonts it holds.
- `kbts__SelectCmapSubtable`: file-internal — walk a cmap table's encoding
  records and pick the preferred subtable: format precedence
  (`kbts__CmapFormatPrecedence`), platform-3 tie-break, and format-14 capture.
- `kbts__SelectCmapSubtableFromBlob`: file-internal — resolve the cmap table from
  a blob header and delegate to `kbts__SelectCmapSubtable`.
- `kbts_LoadFont`: public — parse the font image: follow the TTC directory for a
  collection index, walk the sfnt table directory into the load state's table
  slots, count the GSUB/GPOS lookups and subtables, read the maxp glyph count,
  size the glyph-lookup matrices and the bump-allocated blob (scratch/output
  sizes), and attach an already-built `kbts` blob directly (selecting its cmap
  subtable). Reports NEED_TO_CREATE_BLOB or INVALID_FONT.
- `kbts_FontIsValid`: public — the load-result predicate: a font is valid when it
  carries no error and has a blob.

The block depends on content above the extraction point: the on-disk table types
(TTC header, table directory/record, cmap, GSUB/GPOS, maxp) from
font/ttf_tables.h; the blob table accessor `kbts__BlobTableHeaderChecked` from
font/blob.h; the cmap subtable resolver `kbts__GetCmapSubtable` from
font/ttf_access.h; the matrix-indexing helpers from engine/lookup_filter.h; the
bump allocator from engine/glyph_storage.h; the unaligned readers and
`kbts__CmapFormatPrecedence` from core/types.h; the byteswap helpers and pointer
/ loop macros from core/macros.h (with `KBTS_FOURCC` from the aggregate's public
section); `std::alignment_of` from <type_traits>; and the `kbts_font`,
`kbts_load_font_state`, `kbts_load_font_error` types from the public
declarations. It is included at its extraction point in qor_textshaping.h and
must keep compiling.

## Step D conversion (declarations-only)

The 5 function bodies moved out of this header into `font/load.cpp` (added to
QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift driver).
`kbts__SelectCmapSubtable` and `kbts__SelectCmapSubtableFromBlob` are internal
(`kbts__`, not in api.h), so per the declaration-ownership rule they are declared
plainly here — de-staticised (the `static` marker drops off) — as
external-linkage definitions in the .cpp. The three public functions
(`kbts_FontCount`, `kbts_LoadFont`, `kbts_FontIsValid`) are declared in api.h
(api.h:94, 98 and 97), so their declarations are not repeated here and the
definitions in load.cpp see them through api.h. The header therefore declares
only the two internal helpers and keeps nothing else — no typedefs, no macros,
no data. The block carries no static data tables (`kbts__CmapFormatPrecedence`
lives in core/types.h, already converted) and no allocation sites: the bump
allocator places over caller-supplied memory, it does not heap-allocate (the
glyph_storage.cpp precedent), and the `OutOfMemory`/`InvalidFont` labels are
error paths. The in-body notes ("Apparently, this is a valid way of specifying an
empty table." and "Add the align just to make sure we can accept any pointer.")
travel verbatim with their definitions. The .cpp takes the aggregate
prerequisites in ../ form: definitions.h, api.h (the three public declarations
the definitions see), core/macros.h (KBTS__FOR, KBTS__ZERO, KBTS__ARRAY_LENGTH,
KBTS__POINTER_OFFSET, KBTS__POINTER_AFTER, KBTS__ZERO_TYPE, KBTS__IDIV_ROUND_UP,
KBTS__U32BE, kbts__ByteSwap16/32), engine/pipeline.h (kept for core/types.h's
transitive feature-set symbols — the utf.cpp case), core/types.h (the unaligned
readers, kbts__ReadU16Be and kbts__CmapFormatPrecedence), font/ttf_tables.h (the
TTC/cmap/table-directory/GSUB/GPOS/maxp records), font/ttf_unpack.h
(kbts__cmap_subtable_pointer, also pulled in transitively by font/ttf_access.h's
kbts__GetCmapSubtable — the ttf_classdef.cpp case), font/ttf_access.h
(kbts__GetCmapSubtable), engine/lookup_filter.h (kbts__GlyphLookupMatrixIndex,
kbts__GlyphLookupSubtableMatrixIndex, kbts__matrix_index), engine/glyph_storage.h
(the bump allocator and its push macros) and font/load.h; ucd/tables.h,
segment/classification.h, font/ttf_byteswap.h, font/ttf_byteswap_tables.h,
font/ttf_classdef.h, font/ttf_byteswap_subtables.h, engine/script_shaper.h,
font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h, core/allocator.h,
engine/shape_scratchpad.h, engine/bucketed_glyphs.h, engine/glyph_storage_ops.h,
engine/sequence_lookup.h, engine/gpos_adjust.h, engine/shaper_support.h,
engine/gsub_substitution.h, engine/driver_support.h, engine/shaping_ops.h,
engine/cluster.h, engine/op_reader.h, core/hash.h, engine/shape_config.h,
engine/shape_context.h, engine/variation.h, engine/context_font.h,
engine/glyph_storage_lifecycle.h, engine/glyph_config.h, engine/shape_api.h,
engine/input_codepoints.h, engine/segmentation.h, engine/shape_input.h,
engine/shape_direct.h, engine/shape_run.h, engine/shape_variation.h,
engine/config_cache.h and engine/run_driver.h are not needed (the declarations
and bodies reference no UCD/classification/byteswap/classdef/subtable/script-
shaper/glyph-lookup/iteration/glyph-list/allocator/scratchpad/bucketed/
storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/
op-reader/hash/shape-config/shape-context/variation/context-font/glyph-storage-
lifecycle/glyph-config/shape-api/input-codepoints/segmentation/shape-input/
shape-direct/shape-run/shape-variation/config-cache/run-driver symbols — the
script_shaper.cpp precedent; the public functions are reached through api.h).
Verified: both targets compile (load.cpp is clean in both; no new warnings), the
aggregate still compiles, the bodies were diffed verbatim against the unmodified
reference (region Ln 29730-30133; the only differences are the two
de-staticisings, the three KBTS_EXPORT removals on kbts_FontCount/kbts_LoadFont/
kbts_FontIsValid — pre-existing from Step B — and the KBTS_ALIGNOF ->
std::alignment_of Step B substitution), and all 20 goldens match (reference and
ported, read-only).