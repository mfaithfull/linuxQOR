# qor_textshaping status

Status: Step D of the port plan complete (plan: src/qor/essentials/text/shaping/plan.md).

The ported copy qor_textshaping.h has been transformed to QOR conventions: the
KBTS_* platform macros are replaced by qor_pp_* equivalents and standard C++
types (stdint fixed-width types, size_t/ptrdiff_t, bool, [[fallthrough]],
std::alignment_of, std::memset/memcpy/memmove); the KB_TEXT_SHAPE_*
declare-anywhere configuration is gone; per plan Step D the implementation now
lives in one .cpp per extracted header, and the aggregate qor_textshaping.h is
declarations-only. The reference
target (unmodified kb_text_shape.h/.c) still builds and the golden tool still
runs against it.

## Step D (complete): every extracted header gets a .cpp file

The copy is decomposed into one TU per extracted header (plan Step D). Done so
far, all verified against a green build:

- Processing records elided.

Remaining:

- None. Every extracted subsystem header now has a .cpp beside it, or is a
  bodyless no-op needing none (font/ttf_tables.h). The aggregate
  qor_textshaping.h is declarations-only and is compiled nowhere (it is
  exercised by the drift driver). Step D is complete.

Step D conversion conventions (settled across pipeline/types/utf/macros/tables):

- A header counts as converted only once it is declarations-only; a .cpp beside it
  with bodies still in the header is partial.
- A header that carries no bodies (no functions, no data) needs no .cpp — it is
  already declarations-only. This is the plan's bodyless exception, named for
  definitions.h/api.h; font/ttf_tables.h is the first extracted subsystem header
  it applies to. Do not add an empty TU.
- Moved bodies are plain external-linkage definitions in X.cpp — qor_pp_forceinline
  and static drop off — and X.h declares them plainly.
- #ifndef override guards around a moved body stay around both the declaration in
  X.h and the definition in X.cpp.
- X.cpp takes every prerequisite include (including X.h itself) in the normalized
  ../ form, per the utf.cpp convention; the license/zlib block style matches the
  paired header. Dropping an include is a per-header judgment documented in its
  entry: only subsystems the header's dependencies provably do not reach are
  dropped, and a prerequisite pulled in only by an intermediate header's
  declarations still counts as needed (the ttf_classdef.cpp / font/ttf_unpack.h
  case for ttf_byteswap_tables.h's kbts__unpacked_value_record — the utf.cpp
  transitive pull).
- After adding a source to QOR_TEXTSHAPING_CONVERTED_SOURCES, run cmake cmakebuild
  to reconfigure before cmake --build; otherwise the new TU is not compiled and the
  link fails with unresolved externals for the moved symbols.
- Per-header verification: build qor_textshaping and qor_textshaping_golden_ported,
  then compare the drift driver's output against the committed goldens read-only —
  never rewrite them while converting (the README sweep regenerates the baselines;
  the reference is untouched per D7, so they should not change).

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
  at its definition in core/allocator.cpp. Every context, arena, config and
  scratchpad created without a caller-supplied allocator routes through it, so
  all KBTS allocation ultimately lands here. The scratchpad fallback is marked
  at kbts_PlaceShapeScratchpad in engine/shape_scratchpad.cpp, the
  bucketed-glyph-block batch allocation is marked at kbts__NewBucketedGlyphBlock
  in engine/bucketed_glyphs.cpp (it allocates through the scratchpad's allocator),
  and the glyph push from the storage arena is marked at kbts__InsertGlyph in
  engine/glyph_storage_ops.cpp (it pushes a glyph from Storage->Arena when the
  free list is empty; the arena's allocator defaults to kbts__DefaultAllocator),
  and the shape-config creation fallback is marked at kbts_CreateShapeConfig2 in
  engine/shape_config.cpp (a config created without a caller-supplied allocator
  routes through the default allocator), and the shape-context creation fallback is
  marked at kbts_CreateShapeContext2 in engine/shape_context.cpp (a context created
  without a caller-supplied allocator is allocated through the default allocator),
  with the context's arena wiring marked at kbts_PlaceShapeContext2 in
  engine/shape_context.cpp (the five arenas and GlyphStorage.Arena are wired to the
  default allocator when no allocator is given), and the context-font arena
  allocations marked in engine/context_font.cpp — kbts__ShapePushFont (new
  context-font blocks via FontArena), kbts__InitializeContextFont (the variation
  vector via FontArena), kbts_ShapePushFontFromFile2 (the kbts_font via FontArena),
  kbts_ShapePushFontFromMemory2 (the kbts_font via FontArena and the scratch/output
  blob buffers via the Scratch/Font arenas) and kbts__InternContextFontInfo (the
   interned record and the variation vector via ScratchArena); each of these arenas
   is one of the five wired at kbts_PlaceShapeContext2, so its allocator defaults to
   kbts__DefaultAllocator, and the glyph-config creation fallback is marked at
    kbts_CreateGlyphConfig in engine/glyph_config.cpp (a glyph config created
    without a caller-supplied allocator is allocated through the default allocator),
     and the input-codepoint block allocation is marked at kbts__InputCodepoint in
     engine/input_codepoints.cpp (new input-codepoint blocks are pushed from the
     context's PermanentArena when a block is first touched; the arena is one of the
     five wired at kbts_PlaceShapeContext2, so its allocator defaults to
     kbts__DefaultAllocator), and the shape-input hoist allocations are marked at
     kbts_ShapeCodepointWithUserId in engine/shape_input.cpp (the hoisted feature
     overrides and the hoisted global variations are pushed from the context's
     ScratchArena when their dirty flags are set; the arena is one of the five wired
     at kbts_PlaceShapeContext2, so its allocator defaults to kbts__DefaultAllocator),
     and the config-cache arena allocations are marked in engine/config_cache.cpp —
     the existing-shape-config and existing-glyph-config blocks pushed via
     ConfigArena (kbts__PushType in kbts__FindOrCreateShapeConfig /
     kbts__FindOrCreateGlyphConfig), the large scratch configs and their
     compressed-config/scratch buffers via ScratchArena (kbts_CreateShapeConfig2 /
     kbts__PushSize in kbts__FindOrCreateShapeConfig), the config-cache and
     glyph-config cache bin bases via PermanentArena (kbts__PushSize in
     kbts__FindOrCreateShapeConfig / kbts__FindOrCreateGlyphConfig) and the
     huge-config creation and its compressed-config memory via PermanentArena's
     allocator (kbts_CreateShapeConfig2 / kbts__AllocatorAllocate in
      kbts__FindOrCreateShapeConfig); each of these arenas is one of the five wired
      at kbts_PlaceShapeContext2, so its allocator defaults to kbts__DefaultAllocator),
       and the run-driver scratch-arena allocations are marked in
       engine/run_driver.cpp — the scratchpad memory pushed via ScratchArena
       (kbts__PushSize in kbts__ShapeRun) and the normalized variation vector pushed
       via ScratchArena (kbts__PushArray in kbts__ShapeRun); the arena is one of the
       five wired at kbts_PlaceShapeContext2, so its allocator defaults to
       kbts__DefaultAllocator), and the font-lifecycle default-allocator fallbacks are
       marked in font/lifecycle.cpp — kbts_FontFromMemory (the load state's scratch and
       output blob buffers allocated through the given allocator, which defaults to
       kbts__DefaultAllocator) and kbts_FontFromFile (the file image allocated through
       the given allocator, which defaults to kbts__DefaultAllocator).

## Known build noise

The vendored code under the project's /W4 Debug policy emits advisory warnings:
C4366 (unaligned field address, inherent to the original's unaligned TTF
reads), C4505/C4100 (unused static helpers and parameters in the original),
and one C4996 (fopen deprecation) from the stdio font load, which stays
stdio-based until decomposition (D6) and now reports against font/lifecycle.cpp
after the Step D lifecycle cut.