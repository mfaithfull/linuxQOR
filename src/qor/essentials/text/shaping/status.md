# qor_textshaping status

Status: Step D of the port plan in progress (plan: src/qor/essentials/text/shaping/plan.md).

The ported copy qor_textshaping.h has been transformed to QOR conventions: the
KBTS_* platform macros are replaced by qor_pp_* equivalents and standard C++
types (stdint fixed-width types, size_t/ptrdiff_t, bool, [[fallthrough]],
std::alignment_of, std::memset/memcpy/memmove); the KB_TEXT_SHAPE_*
declare-anywhere configuration is gone; the implementation now compiles inside
the header, pulled into the module by qor_textshaping_impl.cpp. The reference
target (unmodified kb_text_shape.h/.c) still builds and the golden tool still
runs against it.

## Step D (in progress): every extracted header gets a .cpp file

The copy is decomposed into one TU per extracted header (plan Step D). Done so
far, all verified against a green build:

- Include guards added to api.h (QOR_PP_H_TEXT_SHAPING_API) and definitions.h
  (QOR_PP_H_TEXT_SHAPING_DEFINITIONS); every TU includes both.
- engine/pipeline.h: kbts__ScriptProperties changed from a sizeless definition
  to extern; the sized definition stays in pipeline.cpp.
- qor_textshaping.h: guard renamed KB_TEXT_SHAPE_INCLUDED ->
  QOR_PP_H_TEXT_SHAPING; the dead #undef KBTS_X_FEATURES removed.
- qor_textshaping_impl.cpp: empty namespace block removed; stale "until Step D"
  comment reworded.
- codec/utf.cpp: dropped the unused ucd/tables.h and segment/classification.h
  includes and normalised the src/qor/... path to ../core/types.h. engine/
  pipeline.h is kept because core/types.h depends on it transitively.
- Drift driver wired up: golden_ported.cpp compiles the ported implementation
  and emits the reference golden output. CMake holds the converted .cpp list in
  QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift
  executable. golden_ported.cpp replaces qor_textshaping_impl.cpp's
  aggregate-pulling role, so it compiles only the converted sources; compiling
  both would multiply-define the public API functions still in the headers.
  Verified: golden_ported output matches qor_textshaping_golden over the Latin
  corpus (sample-font-roboto-regular.ttf / "Roboto").
- Golden corpus committed under test/data/goldens/: the five Latin sample fonts shaped
  over four representative text runs (roboto, ligatures, kerning, sentence), giving 20
  golden files produced by the reference tool. The drift driver reproduces all 20 exactly.
  test/data/goldens/README.md records the corpus, the file format and the regeneration
  sweep.
- docs/src/qor/essentials/text/shaping/api.md and definitions.md written as contract docs
  (the plan's missing api.h / definitions.h docs).
- plan.md Step D clarified: headers are transformed in the aggregate `#include` order of
  qor_textshaping.h, not subsystem by subsystem, so each new `.cpp` needs no includes
  beyond the aggregate's prerequisite list.

Remaining:

- The subsystem headers still without a .cpp (pipeline/types/utf are converted):
  core (macros, language_ids, hash, allocator), ucd (tables), segment (4),
  font (15), engine (31). Convert them in the aggregate `#include` order of
  qor_textshaping.h (~Ln 1871 onward), so each new `.cpp` needs no includes beyond the
  aggregate's prerequisite list.

## Step C decomposition (in progress)

Contiguous subsystem blocks are extracted in place from qor_textshaping.h
(34,185 -> 4,961 lines so far), each replaced by an #include at the extraction
point, and each fragment carries the QOR license, the reproduced zlib LICENSE
notice (D3), a // doc: link, and its own QOR_PP_H_TEXT_SHAPING_* guard. A block
that belongs to an already-extracted subsystem is appended into that subsystem's
fragment (its #include stays put) rather than starting a new file. The build
stays green after every cut.

Extracted fragments (current include lines in qor_textshaping.h):

- src/configuration/configuration.h - line 1867 (pre-existing, Step B).
- core/macros.h - line 4839: platform/compiler macro layer (qor_pp_* shims,
  KBTS_* type macros), guard QOR_PP_H_TEXT_SHAPING_CORE_MACROS.
- engine/pipeline.h - line 4841: internal shaping-pipeline definitions (Arabic
  reph and Indic syllabic position enums, the OpenType feature-ID space and
  feature-set bitmap, operation kinds and the nine per-shaper op lists, the
  script-to-shaper property table, and the feature-tag-to-feature-ID mapping),
  guard QOR_PP_H_TEXT_SHAPING_ENGINE_PIPELINE.
- ucd/tables.h - line 4843: the UCD lookup tables (grapheme breaks, Indic/
  Myanmar/Khmer syllabic, USE), guard QOR_PP_H_TEXT_SHAPING_UCD_TABLES.
- segment/classification.h - line 4845: grapheme/Indic-syllabic/USE break
  classes and transition tables, guard QOR_PP_H_TEXT_SHAPING_SEGMENT_CLASSIFICATION.
- core/types.h - line 4847: foundational type system (font coverage test API,
  glyph config, arena types, glyph list, bucketed glyph, Indic script
  properties, shape scratchpad, context types, shape config, and inline
  accessors/helpers), guard QOR_PP_H_TEXT_SHAPING_CORE_TYPES.
- font/ttf_tables.h - line 4849: the OpenType/TTF on-disk table structure
  definitions (sfnt/cmap/GSUB/GPOS/GDEF/GPOS-adjust/name/variations/maxp) plus
  the glyph-class and lookup-flag constants; packed records, guard
  QOR_PP_H_TEXT_SHAPING_FONT_TTF_TABLES.
- font/ttf_unpack.h - line 4851: the table-pointer typedefs, unpacked record
  types and the unpack/resolve helpers that normalise those records, guard
  QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK.
- font/ttf_access.h - line 4853: the table accessors (script/langsys/feature/
  lookup/substitution-rule/mark/anchor) and anchor resolution, guard
  QOR_PP_H_TEXT_SHAPING_FONT_TTF_ACCESS.
- font/ttf_byteswap.h - line 4859: the bounds-checked byteswap context, bounds
  tracking, marked-region guard and context-aware byteswap helpers, guard
  QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP.
- font/ttf_byteswap_tables.h - line 4861: the coverage helpers and the byteswap
  functions for the common GSUB/GPOS/GDEF table structures, guard
  QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES.
- font/ttf_classdef.h - line 4863: class-definition table handling (dump,
  byteswap, glyph-class resolution), coverage lookup and sequence-context
  subtable byteswap, guard QOR_PP_H_TEXT_SHAPING_FONT_TTF_CLASSDEF.
- engine/lookup_filter.h - line 4865: glyph/lookup filtering (skip flags, lookup
  filter, glyph validity) and lookup matrix indexing, guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_LOOKUP_FILTER.
- font/ttf_byteswap_subtables.h - line 4867: the GSUB/GPOS lookup-subtable and
  chained sequence-context byteswap functions plus the KBTS_DUMP coverage dump,
  guard QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_SUBTABLES.
- font/blob.h - line 4869: font-blob table access (BlobTableData /
  BlobTableHeaderCheckedManualSize + cast macros) and glyph-class lookup, guard
  QOR_PP_H_TEXT_SHAPING_FONT_BLOB.
- engine/script_shaper.h - line 4871: script/shaper classification helpers
  (weak-script test, RTL-shaper test, the appended script-complexity helpers
  kbts__ShaperIsComplex and the public kbts_ScriptIsComplex, and the appended
  public kbts_ScriptDirection), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SCRIPT_SHAPER.
- font/glyph_lookup.h - line 4873: codepoint-to-glyph mapping (cmap formats
  0/2/4/6/12-13 and glyph-record construction), guard
  QOR_PP_H_TEXT_SHAPING_FONT_GLYPH_LOOKUP.
- engine/iteration.h - line 4875: feature/lookup iteration over the GSUB/GPOS
  shaping tables, guard QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION.
- engine/glyph_list.h - line 4877: glyph linked-list operations (sort,
  iterate, swap, unbucket, lookup-list index), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_LIST.
- engine/glyph_storage.h - line 4879: per-shaper op lists, GSUB frame, bump
  allocator and sequential-lookup counts, guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE.
- core/allocator.h - line 4881: allocator + arena subsystem, guard
  QOR_PP_H_TEXT_SHAPING_CORE_ALLOCATOR.
- engine/shape_scratchpad.h - line 4883: shape-scratchpad sizing, placement
  and creation, guard QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_SCRATCHPAD.
- engine/bucketed_glyphs.h - line 4885: bucketed-glyph filing, sorting and
  re-bucketing, guard QOR_PP_H_TEXT_SHAPING_ENGINE_BUCKETED_GLYPHS.
- engine/glyph_storage_ops.h - line 4887: glyph storage management (insert
  around anchor, free, link-preserving copy), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE_OPS.
- engine/sequence_lookup.h - line 4889: sequence-lookup matching (sequence
  context rule matching for GSUB/GPOS formats 5/6 == 7/8), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP.
- engine/gpos_adjust.h - line 4891: GPOS adjustment application (single/pair
  position adjustments, cursive and mark attachments, nested sequence
  lookups), guard QOR_PP_H_TEXT_SHAPING_ENGINE_GPOS_ADJUST.
- engine/shaper_support.h - line 4893: shaper-support primitives (sequence-state
  enum, Hangul syllable classification, Indic syllabic-class consonant test, and
  the feature-match flag/mask tables), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPER_SUPPORT.
- engine/gsub_substitution.h - line 4895: GSUB substitution application
  (single/multiple/alternate/ligature/reverse-chain and sequence
  substitutions, frame stack advancement), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_GSUB_SUBSTITUTION.
- engine/driver_support.h - line 4897: driver-support helpers (glyph-list
  push/pop around the storage sentinel, gsub-frame init, would-substitute
  probe, DLLIST sublist reversal, unaligned U24 big-endian read, glyph-bucket
  free and parent loading), guard QOR_PP_H_TEXT_SHAPING_ENGINE_DRIVER_SUPPORT.
- engine/shaping_ops.h - line 4899: shaping operations driver (dotted-circle
  pre-normalisation, full NFD decomposition and selective recomposition,
  Hangul syllable composition), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPING_OPS.
- engine/cluster.h - line 4902: cluster shaping driver (single-glyph GSUB
  substitution helper, attach state, per-shaper begin/end-of-cluster logic for
  Indic/Use/Khmer/Myanmar), guard QOR_PP_H_TEXT_SHAPING_ENGINE_CLUSTER.
- engine/op_reader.h - line 4904: op-list reader (kbts__ReadOp pulls the next
  shaping op off the scratchpad's op list, folding the GSUB-features-with-user
  stage op and counting feature-stage reads), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_OP_READER.
- core/hash.h - line 4906: byte-hash and compare helpers (murmur
  kbts__murmur_state/MurmurBegin/Absorb/Finalize for the shape-config identity
  UID and config cache, plus FNV kbts__HashBytes and kbts__BytesEqual for config
  compression and cache lookup), guard QOR_PP_H_TEXT_SHAPING_CORE_HASH.
- engine/shape_config.h - line 4908: shape-config identity, placement, public
  lifecycle API and compression (public kbts_ShapeConfigUid and the
  SizeOf/Place/Create/DestroyShapeConfig* wrappers, the kbts__PlaceShapeConfig
  engine that reserves the config from the bump allocator, bakes feature-stage
  sequential lookups and the id-sequential-lookup matrix and murmur-hashes the
  config identity, plus the kbts_CompressShapeConfig / BufferSizes
  matrix-dedup compression for the cache), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_CONFIG.
- engine/shape_context.h - line 4910: shape-context lifecycle API (public
  kbts_SizeOfShapeContext, kbts_PlaceShapeContext2/kbts_PlaceShapeContext,
  kbts_PlaceShapeContextFixedMemory2/kbts_PlaceShapeContextFixedMemory,
  kbts_CreateShapeContext2/kbts_CreateShapeContext and
  kbts_DestroyShapeContext — arena wiring, DLLIST sentinel init,
  huge-shape-config teardown and self-allocator free), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_CONTEXT.
- engine/variation.h - line 4912: font-variation and metrics subsystem
  (fixed16 conversion helpers, public kbts_GetVariationInfo/
  NormalizeVariationVector/GetVariationAxisInfo/GetVariationInstance, the
  OpenType string-id mapping, the NaN test and the MVAR-backed kbts_FontMetric),
  guard QOR_PP_H_TEXT_SHAPING_ENGINE_VARIATION.
- engine/context_font.h - line 4914: context-font management (kbts__ShapePushFont
  mints a context-font handle and pushes the font slot, kbts__GetContextFont
  resolves a handle, kbts__ShapeSetFontVariations/kbts_ShapeSetFontVariations
  apply variations, kbts__InitializeContextFont binds a font and allocates its
  variation vector, and the public ShapePushFont2/ShapePushFont/ShapePopFont/
  ShapePushFontFromFile2/ShapePushFontFromFile/ShapePushFontFromMemory2/
  ShapePushFontFromMemory family, and the appended kbts__InternContextFontInfo
  interns a context font's variation info), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_CONTEXT_FONT.
- engine/glyph_storage_lifecycle.h - line 4916: glyph-storage lifecycle and
  glyph iteration API (lazy DLLIST sentinel init, kbts_InitializeGlyphStorage /
  InitializeGlyphStorageFixedMemory arena wiring, kbts_ActiveGlyphIterator and
  the appended kbts_GlyphIteratorIsValid/kbts_GlyphIteratorNext walk methods,
  kbts_ClearActiveGlyphs free-list splice, kbts_FreeAllGlyphs arena free and
  kbts_PushGlyph template build + insert), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE_LIFECYCLE.
- engine/glyph_config.h - line 4918: glyph-config placement (kbts__GlyphConfigHash
  murmur config identity, kbts__PlaceGlyphConfig bump-allocator reservation and
  per-glyph filter-flag/lookup-bit baking over GSUB/GPOS, and the public
  kbts_SizeOfGlyphConfig/PlaceGlyphConfig/CreateGlyphConfig/DestroyGlyphConfig
  lifecycle), guard QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_CONFIG.
- engine/shape_api.h - line 4920: public shaping entry points (kbts_ShapeError
  reads the context error and kbts_ShapeBegin begins a shaping frame: clears the
  scratch arena and font Interned flags, clears active glyphs, resets break/run
  and feature-override state and restarts the break engine), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_API.
- engine/input_codepoints.h - line 4922: input-codepoint subsystem (flat-index
  to block mapping over exponentially-sized input blocks, on-demand block
  allocation, codepoint iteration, internal-to-public codepoint conversion and
  the public ShapeCurrentCodepointsIterator/ShapeCodepointIterator*/
  ShapeGetShapeCodepoint* access), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_INPUT_CODEPOINTS.
- engine/segmentation.h - line 4924: text segmentation (kbts__UpdateBreaks drives
  the break engine, records break flags/script/direction onto input codepoints,
  tracks line breaks and matches + interns a font per grapheme run, and the
  public ShapeBeginManualRuns/ShapeNextManualRun/ShapeEndManualRuns/
  ShapeManualBreak manual-segmentation API), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SEGMENTATION.
- engine/shape_input.h - line 4926: shape-input API (kbts_ShapeCodepointWithUserId
  hoists de-duplicated feature overrides and global variations then appends the
  codepoint with break/manual-run flags and feeds the break engine, the
  ShapeCodepoint/ShapeUtf32*/ShapeUtf8* add-input wrappers, and the
  ShapePushFeature/ShapePopFeature feature-override management), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_INPUT.
- engine/shape_direct.h - line 4928: shaping driver (kbts__ShapeDirect run
  driver with the per-cluster loop for complex shapers and the Tibetan
  approximate-count path, kbts_DestroyShapeScratchpad start-of-allocation block
  teardown, and the public kbts_ShapeDirect2/kbts_ShapeDirect entry points),
  guard QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_DIRECT.
- engine/shape_run.h - line 4930: run and paragraph-boundary management
  (kbts__BeginParagraph picks the paragraph font and resets run state, public
  kbts_ShapeEnd finalises breaks and re-begins the paragraph); the run driver
  (kbts__ShapeRun/kbts_ShapeRun/kbts_ShapeRun2) will be appended here as later
  cuts land, guard QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_RUN.
- engine/shape_variation.h - line 4932: public variation API (kbts_ShapeSetFontVariationVector/
  kbts_ShapeSetFontVariation apply variations to pushed context fonts, and
  kbts_ShapePushGlobalVariation/kbts_ShapePopGlobalVariation manage the context's
  scratch global-variations stack), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPE_VARIATION.
- engine/config_cache.h - line 4934: shape-config and glyph-config cache
  (kbts__UidEquals, the kbts__fifo_bin FIFO-bin allocator kbts__FifoBinPush, the
  wrap-around timestamp test kbts__U32WrappingNewer, and the find-or-create
  engines kbts__FindOrCreateShapeConfig and kbts__FindOrCreateGlyphConfig, the
  latter appended in a later cut), guard
  QOR_PP_H_TEXT_SHAPING_ENGINE_CONFIG_CACHE.
- engine/run_driver.h - line 4936: context-level run shaping driver (kbts__ShapeRun
  walks the input codepoints, groups them into runs by font/script/direction and
  line breaks, finds or creates each run's shape/glyph config, pushes its glyphs
  and drives per-run shaping via kbts__ShapeDirect; public kbts_ShapeRun and
  kbts_ShapeRun2 wrappers), guard QOR_PP_H_TEXT_SHAPING_ENGINE_RUN_DRIVER.
- font/load.h - line 4938: font-file identification and loading (kbts_FontCount
  magic/collection count, kbts__SelectCmapSubtable/kbts__SelectCmapSubtableFromBlob
  preferred-cmap selection, kbts_LoadFont sfnt/TTC parse into the load state with
  glyph-lookup-matrix and blob sizing, kbts_FontIsValid load-result predicate),
  guard QOR_PP_H_TEXT_SHAPING_FONT_LOAD.
- font/matrix.h - line 4940: glyph-lookup matrix marking (kbts__MarkMatrixCoverage
  and kbts__MarkMatrixClassDef mark coverage/class-definition glyphs into the
  lookup matrices, consumed by kbts_PlaceBlob), guard
  QOR_PP_H_TEXT_SHAPING_FONT_MATRIX.
- font/blob_place.h - line 4942: blob placement (kbts_PlaceBlob builds the kbts
  font blob from load state: stamp header and tables into output memory, byteswap
  head/cmap/GDEF/hhea/vhea/hmtx/vmtx/maxp/OS2/name/fvar/avar/HVAR/VVAR/MVAR/GSUB/
  GPOS in place, select the cmap subtable and mark the glyph-lookup matrices),
  guard QOR_PP_H_TEXT_SHAPING_FONT_BLOB_PLACE.
- font/info.h - line 4944: font inspection API (kbts_GetFontInfo2 versioned
  metrics/name-string/weight-width-style fill from the blob tables, kbts_GetFontInfo
  legacy wrapper), guard QOR_PP_H_TEXT_SHAPING_FONT_INFO.
- font/lifecycle.h - line 4946: font-object lifecycle (kbts_FontFromMemory load and
  place from memory, kbts_FontFromFile stdio file read (D6) delegating to
  FontFromMemory, kbts_FreeFont blob release), guard
  QOR_PP_H_TEXT_SHAPING_FONT_LIFECYCLE.
- segment/break_engine.h - line 4948: break engine (kbts__DoBreak,
  kbts__DoLineBreak, kbts__BreakStateStartParagraph and kbts__FlushDirection
  bookkeeping plus the kbts__BreakAddCodepoint core driver over the
  classification tables; public kbts_BreakEnd/kbts_BreakAddCodepoint/kbts_Break
  surface), guard QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENGINE.
- segment/text_properties.h - line 4950: text-property guessing
  (kbts_GuessTextProperties/Utf32/Utf8 run the break engine over text and take
  the first script/direction breaks), guard
  QOR_PP_H_TEXT_SHAPING_SEGMENT_TEXT_PROPERTIES.
- segment/break_entry.h - line 4952: break entry points (kbts_BreakBegin state
  initialisation; kbts_BreakEntireString/Utf32/Utf8 one-shot string breaking with
  break de-duplication), guard QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENTRY.
- codec/utf.h - line 4954: text-encoding codecs (kbts_DecodeUtf8,
  kbts_EncodeUtf8, and the appended kbts_DecodeUtf16), guard
  QOR_PP_H_TEXT_SHAPING_CODEC_UTF.
- core/language_ids.h - line 4956: language metadata (kbts_WindowsIdsForLanguage
  maps a kbts_language onto its Windows language-id list), guard
  QOR_PP_H_TEXT_SHAPING_CORE_LANGUAGE_IDS.
- font/name_lookup.h - line 4958: font name-string lookup (kbts_LookupFontString
  reads a name-table string for a Windows language id and converts it to UTF-8
  via the codecs), guard QOR_PP_H_TEXT_SHAPING_FONT_NAME_LOOKUP.

Each fragment is not self-contained: it relies on the aggregate's earlier
content (configuration.h, the standard includes, and the kbts_* type macros),
so extraction points are ordered accordingly. Subsystem folders follow the
rule of 7 (core/, ucd/, segment/, font/, engine/, codec/); each has a
purpose.md. The pre-existing multi-blank-line runs in qor_textshaping.h are left as-is; the
port does not reformat them.

## Non-QOR allocation sites (D4)

Kept in the first pass, to be revisited once the complexity is visible:

- KBTS_MALLOC / KBTS_FREE: stdlib malloc/free, marked in the header. These are
  the only heap-allocation calls in the copy.
- kbts__DefaultAllocator: the module's default kbts_allocator_function, marked
  in the header. Every context, arena and config created without a
  caller-supplied allocator routes through it, so all KBTS allocation
  ultimately lands here.

## Known build noise

The vendored code under the project's /W4 Debug policy emits advisory warnings:
C4366 (unaligned field address, inherent to the original's unaligned TTF
reads), C4505/C4100 (unused static helpers and parameters in the original),
and one C4996 (fopen deprecation) from the stdio font load, which stays
stdio-based until decomposition (D6) and now reports against font/lifecycle.h
after the Step C font cut.