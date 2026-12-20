# font/matrix contract

Glyph-lookup matrix marking, extracted verbatim from qor_textshaping.h (plan
Step C). The two helpers record which glyphs a coverage table or class
definition covers into the font's glyph-lookup matrices; both are consumed only
by `kbts_PlaceBlob` (font/blob_place.h) while it walks the GSUB/GPOS tables.

- `kbts__MarkMatrixCoverage`: file-internal — mark every glyph id in a coverage
  table (format 1 glyph array or format 2 range records) into the lookup matrix
  or the lookup-subtable matrix, chosen by the `SubtableMatrix` flag, via
  `kbts__GlyphLookupMatrixIndex` / `kbts__GlyphLookupSubtableMatrixIndex`. Glyph
  ids beyond the font's glyph count are skipped.
- `kbts__MarkMatrixClassDef`: file-internal — mark every glyph id in a
  class-definition table (format 1 or format 2) whose class is flagged in the
  `ClassesIncluded` bitmap (or whose class index lies outside the bitmap) into
  the lookup-subtable matrix, clamped to the glyph count.

The block depends on content above the extraction point: the glyph-lookup matrix
indexing helpers from engine/lookup_filter.h; the unaligned reader from
core/types.h; the coverage and class-definition record types from
font/ttf_tables.h; and the pointer/loop macros and fixed-width type macros from
core/macros.h. It is included at its extraction point in qor_textshaping.h and
must keep compiling.

## Step D conversion (declarations-only)

The 2 function bodies moved out of this header into `font/matrix.cpp` (added to
QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift driver).
Both helpers are internal (`kbts__`, not in api.h), so per the
declaration-ownership rule they are declared plainly here — de-staticised (the
`static` marker drops off) — as external-linkage definitions in the .cpp. The
header therefore declares only the two helpers and keeps nothing else — no
typedefs, no macros, no data. The block carries no static data tables and no
allocation sites: it marks caller-supplied lookup matrices in place, it does not
heap-allocate. The in-body note ("We do not record a font error here, because
some test fonts have a Maxp.GlyphCount fixed to 100.") travels verbatim with
kbts__MarkMatrixCoverage's definition. Both signatures are single-line, so no
continuation re-alignment is needed. The .cpp takes the aggregate prerequisites
in ../ form: definitions.h (the kbts_u32/kbts_u16/kbts_u64/kbts_un type macros
and the forward typedefs engine/lookup_filter.h's declarations reference —
kbts_glyph, kbts_glyph_storage, kbts_shape_scratchpad), api.h, core/macros.h
(KBTS__FOR, KBTS__POINTER_AFTER), engine/pipeline.h (kept for
engine/lookup_filter.h's declarations — kbts__feature_id/kbts_shaper/kbts_shaping_table
— and for core/types.h's transitive feature-set symbols — the utf.cpp case),
core/types.h (kbts__ReadU16Unaligned), font/ttf_tables.h (kbts__coverage,
kbts__range_record, kbts__class_definition_1, kbts__class_definition_2,
kbts__class_range_record), font/ttf_unpack.h (kbts__unpacked_lookup, pulled in
for engine/lookup_filter.h's kbts__GlyphPassesLookupFilter/kbts__SkipGlyph
declarations — the ttf_classdef.cpp case), engine/lookup_filter.h
(kbts__matrix_index, kbts__GlyphLookupMatrixIndex,
kbts__GlyphLookupSubtableMatrixIndex) and font/matrix.h; ucd/tables.h,
segment/classification.h, font/ttf_access.h, font/ttf_byteswap.h,
font/ttf_byteswap_tables.h, font/ttf_classdef.h, font/ttf_byteswap_subtables.h,
font/blob.h, engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
engine/glyph_list.h, engine/glyph_storage.h, core/allocator.h,
engine/shape_scratchpad.h, engine/bucketed_glyphs.h, engine/glyph_storage_ops.h,
engine/sequence_lookup.h, engine/gpos_adjust.h, engine/shaper_support.h,
engine/gsub_substitution.h, engine/driver_support.h, engine/shaping_ops.h,
engine/cluster.h, engine/op_reader.h, core/hash.h, engine/shape_config.h,
engine/shape_context.h, engine/variation.h, engine/context_font.h,
engine/glyph_storage_lifecycle.h, engine/glyph_config.h, engine/shape_api.h,
engine/input_codepoints.h, engine/segmentation.h, engine/shape_input.h,
engine/shape_direct.h, engine/shape_run.h, engine/shape_variation.h,
engine/config_cache.h, engine/run_driver.h and font/load.h are not needed (the
declarations and bodies reference no UCD/classification/accessor/byteswap/
classdef/subtable/blob/script-shaper/glyph-lookup/iteration/glyph-list/
glyph-storage/allocator/scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/
shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/
shape-context/variation/context-font/glyph-storage-lifecycle/glyph-config/
shape-api/input-codepoints/segmentation/shape-input/shape-direct/shape-run/
shape-variation/config-cache/run-driver/font-load symbols — the script_shaper.cpp
precedent). Verified: both targets compile (matrix.cpp is clean in both; no new
warnings), the aggregate still compiles, the bodies were diffed verbatim against
the unmodified reference (region Ln 30135-30250, 116 lines; the only differences
are the two de-staticisings and the two pre-existing trailing-whitespace
normalisations on the `SubtableMatrix ?` ternary lines — carried from the
ported header), and all 20 goldens match (reference and ported, read-only).