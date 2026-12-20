# font/blob_place contract

Blob placement, extracted verbatim from qor_textshaping.h (plan Step C). It is
the tail of the font-load path: given the load state produced by `kbts_LoadFont`
(font/load.h), it builds the `kbts` font blob the shaper works against.

- `kbts_PlaceBlob`: public — place the loaded font into caller scratch/output
  memory. It bump-allocates the `kbts_blob_header` plus every recorded table
  into the output memory (copying the table bytes from the source image), stamps
  the header (magic, version, lookup counts), then byteswaps the copied tables
  in place under the bounds-checked byteswap context: head, cmap (including the
  cmap-14 UVS records), GDEF, hhea/vhea, hmtx/vmtx, maxp, OS/2, name, fvar,
  avar, HVAR/VVAR and MVAR, and the GSUB/GPOS lookup tables. As it walks the
  substitution rules it selects the preferred cmap subtable
  (`kbts__SelectCmapSubtable`, font/load.h) and marks the glyph-lookup and
  glyph-lookup-subtable matrices (`kbts__MarkMatrixCoverage` /
  `kbts__MarkMatrixClassDef`, font/matrix.h), recording the GPOS lookup-index
  offset and the matrix offsets on the header. On failure it clears the blob and
  reports the load-error code.

The block depends on content above the extraction point: the bump allocator from
engine/glyph_storage.h; the byteswap context, bounds tracking and in-place
byteswap helpers from font/ttf_byteswap.h and font/ttf_byteswap_tables.h; the
blob table accessors from font/blob.h; the on-disk table and substitution-record
types from font/ttf_tables.h; `kbts__SelectCmapSubtable` from font/load.h and
the matrix-marking helpers from font/matrix.h; the pointer/loop macros and
fixed-width type macros from core/macros.h; `std::memset`/`std::memcpy` from
<cstring>; and the `kbts_font`, `kbts_load_font_state`, `kbts_load_font_error`
types and blob constants from the public declarations. It is included at its
extraction point in qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

The `kbts_PlaceBlob` body (1512 lines) moved out of this header into
`font/blob_place.cpp` (added to QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the
library and the drift driver). `kbts_PlaceBlob` is public (declared in api.h:99),
so per the declaration-ownership rule its declaration lives in api.h and is not
repeated here; the header therefore declares nothing and keeps an empty namespace
block — the sixth subsystem header to end up with no declarations (font/glyph_lookup.h,
engine/shape_scratchpad.h, engine/shape_context.h, engine/shape_api.h and
engine/shape_variation.h were the first five). There is no de-staticising: the
function was already plain in the port (KBTS_EXPORT gone in Step B). The block
carries no static data tables and no allocation sites: the bump allocator places
over the caller-supplied OutputMemory/ScratchMemory, it does not heap-allocate
(the glyph_storage.cpp precedent), and the `InvalidFont`/`InvalidTable` labels are
error paths. The in-body notes ("Stamp packed font data.", "Byteswap it.", "We
don't need to track our own header.", the two "We do not swap..." comments, the
"@Cleanup: Merge this with the other GDEF pass." marker, "We need a valid MAXP
table.", the two Harfbuzz-test OS/2 and name comments, "@Robustness: Is this
enough?", the "done byteswapping / Bake our own data." comments and the "CAREFUL:
Here, we remap LookupType only." warning) travel verbatim with the definition. The
signature is single-line, so no continuation re-alignment is needed. The .cpp takes
the aggregate prerequisites in ../ form: definitions.h (the kbts types, blob
constants, KBTS_FOURCC, KBTS_SHAPER_COUNT, kbts_shaping_table and the
KBTS_SHAPING_TABLE_GSUB/GPOS ids), api.h (the public kbts_PlaceBlob declaration
the definition sees), core/macros.h (KBTS__FOR, KBTS__POINTER_OFFSET/AFTER/
DIFF32, KBTS__IDIV_ROUND_UP, KBTS__ARRAY_LENGTH, KBTS__MAX, KBTS__ZERO,
KBTS_DUMPF), engine/pipeline.h (kept for core/types.h's transitive feature-set
symbols — the utf.cpp case; also kbts__op_list for engine/glyph_storage.h's extern
declaration), core/types.h (the unaligned readers and kbts__OverwriteU16Unaligned,
kbts_shape_config for engine/glyph_storage.h's declarations), font/ttf_tables.h
(the on-disk record types and kbts__sequence_lookup_record), font/ttf_unpack.h
(kbts__unpacked_lookup, kbts__UnpackLookup, kbts__unpacked_chained_sequence_rule,
kbts__UnpackChainedSequenceRule; also pulled in transitively by font/ttf_access.h's
declarations — the ttf_classdef.cpp case), font/ttf_access.h (the rule-set/rule/
ligature/lookup accessors), font/ttf_byteswap.h (the byteswap context, bounds
tracking, the in-place/array byteswap helpers, kbts__MarkOkToReadContext,
kbts__SpanIsInBounds and kbts__UnpackChainedSequenceRuleChecked),
font/ttf_byteswap_tables.h (kbts__ByteSwapCoverage, kbts__ByteSwapItemVariationStore,
kbts__ByteSwapDeltaSetIndexMap, kbts__ByteSwapGsubGposCommon, kbts__ByteSwapLookup;
the byteswap_tables declarations pull in the byteswap context and the unpacked value
record transitively — the ttf_classdef.cpp case), font/ttf_classdef.h
(kbts__ByteSwapClassDefinition; its declarations reference kbts__cover_glyph_result
and kbts__unpacked_value_record — pulled in transitively), engine/lookup_filter.h
(kbts__matrix_index, kbts__GlyphLookupSubtableMatrixIndex; its declarations reference
kbts__unpacked_lookup and kbts__feature_id), font/ttf_byteswap_subtables.h
(kbts__ByteSwapGsubLookupSubtable, kbts__ByteSwapGposLookupSubtable), font/blob.h
(the kbts__BlobTableHeaderChecked/ManualSize macros), engine/glyph_storage.h (the
bump allocator and its push macros; its declarations reference kbts__op_list/
KBTS_SHAPER_COUNT/kbts_glyph/kbts_uptr, kbts__sequence_lookup_record and
kbts_shape_config), font/load.h (kbts__SelectCmapSubtable), font/matrix.h
(kbts__MarkMatrixCoverage, kbts__MarkMatrixClassDef) and font/blob_place.h;
ucd/tables.h, segment/classification.h, engine/script_shaper.h, font/glyph_lookup.h,
engine/iteration.h, engine/glyph_list.h, core/allocator.h, engine/shape_scratchpad.h,
engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h,
core/hash.h, engine/shape_config.h, engine/shape_context.h, engine/variation.h,
engine/context_font.h, engine/glyph_storage_lifecycle.h, engine/glyph_config.h,
engine/shape_api.h, engine/input_codepoints.h, engine/segmentation.h,
engine/shape_input.h, engine/shape_direct.h, engine/shape_run.h,
engine/shape_variation.h, engine/config_cache.h and engine/run_driver.h are not
needed (the declarations and bodies reference no UCD/classification/script-shaper/
glyph-lookup/iteration/glyph-list/allocator/scratchpad/bucketed/storage-ops/
sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/
shape-config/shape-context/variation/context-font/glyph-storage-lifecycle/
glyph-config/shape-api/input-codepoints/segmentation/shape-input/shape-direct/
shape-run/shape-variation/config-cache/run-driver symbols — the script_shaper.cpp
precedent; the public function is reached through api.h). Verified: both targets
compile (blob_place.cpp is clean in both; no new warnings), the aggregate still
compiles, the bodies were diffed verbatim against the unmodified reference (region
Ln 30252-31763, 1512 lines; the only differences are the KBTS_EXPORT removal, the
six KBTS_MEMSET/KBTS_MEMCPY -> std::memset/std::memcpy Step B substitutions and
four pre-existing trailing-whitespace normalisations — all intended or pre-existing),
and all 20 goldens match (reference and ported, read-only).