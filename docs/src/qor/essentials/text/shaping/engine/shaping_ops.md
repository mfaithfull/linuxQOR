# engine/shaping_ops contract

The shaping-operations subsystem, extracted verbatim from qor_textshaping.h
(plan Step C) and decomposed into a declarations-only header plus its TU (plan
Step D). It contains `kbts__ExecuteOp`, the driver that dispatches on the
current operation kind and applies the shaping transformation: dotted-circle
pre-normalisation for invalid Indic clusters, full NFD decomposition and
selective recomposition, and Hangul syllable composition (L/V/T jamo assembly,
tone-mark reordering, LVT synthesis). Every symbol is internal (kbts__, not part
of the exported interface — plan Step F).

- `kbts__ExecuteOp`: the operation driver — switches on `Scratchpad->OpKind` and
  runs the corresponding shaping pass. The PRE_NORMALIZE_DOTTED_CIRCLES pass
  inserts dotted-circle glyphs (U+25CC) before glyphs whose codepoint pairs match
  the IndicShapingInvalidClusters.txt list (encoded as a packed 64-bit switch).
  The NORMALIZE pass decomposes glyphs via `kbts__GetUnicodeDecomposition`,
  recomposes canonical combinations (including Hebrew alphabetic presentation
  forms and Arabic matra/syllabic handling), and applies RTL mirroring for
  `KBTS_UNICODE_FLAG_MIRRORED` glyphs. The NORMALIZE_HANGUL pass assembles
  Hangul syllables from L/V/T jamo using `kbts__HangulSyllableInfo`, reorders
  tone marks (U+302E–U+302F) to the front, and synthesises LV/LVT precomposed
  codepoints.
- Local `KBTS_C2(A, B)` macro: generates `case` labels for the packed
  codepoint-pair switch in PRE_NORMALIZE_DOTTED_CIRCLES, undefined after the
  switch.
- `KBTS_SANITY_CHECK` and `#if 0` blocks: preserved verbatim from the original;
  they gate optional sanity assertions and dead code.

The header (shaping_ops.h) is declarations-only: it declares `kbts__ExecuteOp`
plainly and keeps nothing else (no typedefs, no macros, no data); its
external-linkage definition lives in shaping_ops.cpp, with the `static` marker
dropped per the Step D de-staticising convention. The block carries no data
tables and no allocation sites.

The TU depends on the glyph, glyph-storage, script, shaper, direction,
joining-type, blob-table and error types from definitions.h, the public
`kbts_CodepointToGlyph`/`kbts_CodepointToGlyphId` declarations from api.h, the
macros (KBTS__FOR, KBTS__ZERO, KBTS__MIN, KBTS__POINTER_OFFSET/AFTER,
KBTS_ASSERT, KBTS_INSTRUMENT_*, the KBTS__USE_GLYPH_FEATURE_MASK /
KBTS__JOINING_FEATURE_MASK masks) from core/macros.h, the op-kind type and enum
and KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS from engine/pipeline.h (also kept for
core/types.h's transitive feature-set symbols — the utf.cpp case), the
decomposition and mirror accessors and the
KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE* macros from ucd/tables.h, the
KBTS_INDIC_SYLLABIC_CLASS_MATRA enum from segment/classification.h, the
scratchpad and shape-config types, `kbts__sequential_lookup` and its accessors,
the bucketed-glyph types, the unaligned read wrappers,
KBTS_MAX_OUTPUT_GLYPHS_PER_INPUT_GLYPH and
`kbts__ShaperClearsMarkAdvancesInPostGposFixup` from core/types.h, the cmap
14/UVS and metrics/head/variations record types, `kbts__gsub_gpos`, the lookup
records and KBTS__GLYPH_CLASS_MARK from font/ttf_tables.h,
`kbts__unpacked_lookup`, `kbts__UnpackLookup` and
`kbts__ItemVariationStoreDelta` from font/ttf_unpack.h,
`kbts__GetLookupList`/`kbts__GetLookup` from font/ttf_access.h, the
delta-set-index-map helpers from font/ttf_byteswap_tables.h (its declarations
pull in the byteswap context and the unpacked value record transitively — the
ttf_classdef.cpp case), `kbts__GlyphIsValid` from engine/lookup_filter.h,
`kbts__BlobTableDataType` from font/blob.h, `kbts__ShaperRtl` from
engine/script_shaper.h, KBTS__FOR_GLYPH and KBTS__DLLIST_SORT from
engine/glyph_list.h, `kbts__gsub_frame` from engine/glyph_storage.h, the
bucketing helpers from engine/bucketed_glyphs.h, the glyph-storage mutation
helpers from engine/glyph_storage_ops.h, `kbts__SetCursiveFlags` and
`kbts__DoSingleAdjustment` from engine/gpos_adjust.h,
`kbts__HangulSyllableInfo`, `kbts__hangul_syllable_info` and the MCM
sequence-state enum from engine/shaper_support.h, the lookup-application and
substitution helpers (`kbts__NextGlyphUid`, `kbts__CurrentBakedFeatureStageIndex`,
`kbts__BeginLookupApplication`, `kbts__EndLookupApplication`,
`kbts__DoSubstitution`) from engine/gsub_substitution.h, and
`kbts__LoadParents`, `kbts__ReadU24BeUnaligned`, `kbts__DllistReverseSublist`
and `kbts__FreeGlyphBucket` from engine/driver_support.h. It is included at its
extraction point in qor_textshaping.h and must keep compiling. Its definition is
consumed by engine/shape_direct.h later in the aggregate.