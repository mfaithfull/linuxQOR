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
- core/macros.h -> core/macros.cpp: the first header converted under that clarified
  aggregate-order process. The seven qor_pp_forceinline helpers (kbts__ByteSwap16,
  kbts__ByteSwap32, kbts__PopCount32, kbts__Round32, kbts__Floor32,
  kbts__MsbPositionOrZero32, kbts__LsbPositionOrBitWidth32) left the header as
  external-linkage definitions in core/macros.cpp (de-staticised like the earlier
  conversions); the header keeps the macros and declares the helpers, with the
  original #ifndef override guards preserved around both the declarations and the
  definitions. Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and
  the drift driver). Verified: both targets compile, the aggregate still compiles, and
  all 20 goldens match.
- ucd/tables.h -> ucd/tables.cpp: the paged UCD tables and their accessors moved out of
  the header. The 28 static data tables and 21 qor_pp_forceinline accessors left the
  header as external-linkage definitions in ucd/tables.cpp (de-staticised like the
  earlier conversions); the header keeps the two KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE*
  macros (read by engine/shaping_ops.h) and declares the tables extern (sized) and the
  accessors plainly. Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library
  and the drift driver). Verified: both targets compile, the aggregate still compiles,
  and all 20 goldens match.
- segment/classification.h -> segment/classification.cpp: the five break/syllabic
  transition tables moved out of the header. The 5 static data tables
  (kbts_GraphemeBreakTransition, kbts_IndicSyllabicTransition,
  kbts_MyanmarSyllabicTransition, kbts_KhmerSyllabicTransition, kbts_UseTransition)
  left the header as external-linkage definitions in segment/classification.cpp
  (de-staticised like the earlier conversions); the header keeps the classification
  enums, the syllabic-state-count macros and the USE state enum and declares the
  tables extern (sized). The four `// @Incomplete: Decrement every state by 1.` notes
  travel with their table definitions into the .cpp. Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  Verified: both targets compile, the table data was diffed verbatim against the
  unmodified reference, and all 20 goldens match.
- core/types.h -> core/types.cpp: completed the partial conversion; the header
  is now declarations-only. The remaining 22 qor_pp_forceinline bodies left the
  header as external-linkage definitions in types.cpp (de-staticised like the
  earlier conversions): the seven Indic-script-property accessors, the two
  existing-config-block validity helpers, the three shape_config offset
  accessors, the three matrix helpers, the five unaligned read/write helpers,
  kbts__ReadU32UnalignedEndOfBuffer and kbts__ReadU16Be. The 3 static data
  tables (kbts__IndicScriptProperties, kbts__CmapFormatPrecedence,
  kbts__ShapeConfigCacheBinSizes) became sized extern declarations in the header
  and sized definitions in types.cpp (CmapFormatPrecedence stays sized because
  font/load.h feeds it to KBTS__ARRAY_LENGTH). The #ifndef override guards around
  the unaligned wrapper macros stay in the header. types.cpp was already in
  QOR_TEXTSHAPING_CONVERTED_SOURCES, so no CMake change. Verified: both targets
  compile, the aggregate still compiles, and all 20 goldens match.
- font/ttf_tables.h: bodyless no-op. It holds only enums, packed struct
  typedefs and the three kbts__item_variation_store_* pointer-offset macros —
  no function bodies, no data tables, no allocation sites — so there is nothing
  to move and no .cpp is needed. This is the plan's bodyless exception (the one
  it names for definitions.h/api.h); an empty TU would recreate the empty
  namespace block removed from qor_textshaping_impl.cpp. The header is already
  declarations-only and compiles as part of the aggregate; the previous green
  build and 20/20 goldens still stand (nothing under src/ changed). The contract
  doc records the no-.cpp decision.
- font/ttf_unpack.h -> font/ttf_unpack.cpp: the 10 static unpack/resolve helpers
  (kbts__UnpackValueRecord, kbts__FloatToFixed2_14, kbts__Fixed2_14ToFloat,
  kbts__ItemVariationStoreDelta, kbts__ResolveDevice, kbts__ResolveValueRecord,
  kbts__UnpackReverseChainSubstitution, kbts__UnpackChainedSequenceRule,
  kbts__UnpackChainedSequenceContext3, kbts__UnpackLookup) left the header as
  external-linkage definitions in font/ttf_unpack.cpp (de-staticised); the header
  keeps the pointer/unpacked typedefs and declares the helpers plainly. The block
  carries no static data tables and no allocation sites. The .cpp takes the
  aggregate prerequisites in ../ form: definitions.h, api.h, core/macros.h,
  engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
  utf.cpp case), core/types.h, font/ttf_tables.h, font/ttf_unpack.h;
  ucd/tables.h and segment/classification.h are not needed. Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  Verified: both targets compile (the kbts__FloatToFixed2_14 C4505 noise is gone —
  it is external now), the aggregate still compiles, and all 20 goldens match.
- font/ttf_access.h -> font/ttf_access.cpp: the 24 static table-accessor helpers
  (kbts__GetScript, kbts__GetDefaultLangsys, kbts__GetLangsys, kbts__GetFeature,
  kbts__GetLookupList, kbts__GetLookup, kbts__GetSequenceRuleSet,
  kbts__GetSequenceRule, kbts__GetClassSequenceRuleSet, kbts__GetClassSequenceRule,
  kbts__GetChainedSequenceRuleSet, kbts__GetChainedSequenceRule,
  kbts__GetChainedClassSequenceRuleSet, kbts__GetChainedClassSequenceRule,
  kbts__GetCmapSubtable, kbts__GetSequence, kbts__GetAlternateSet,
  kbts__GetLigatureSet, kbts__GetLigature, kbts__GetMarkRecord,
  kbts__GetLigatureAttach, kbts__GetLigatureAttachAnchor, kbts__ResolveAnchorXy,
  kbts__GetMarkInfo) left the header as external-linkage definitions in
  font/ttf_access.cpp (de-staticised); the header keeps the kbts__mark_info
  typedef and declares the helpers plainly. The out-of-bounds class-definition
  note travels with the kbts__GetClassSequenceRuleSet definition into the .cpp.
  The block carries no static data tables and no allocation sites. The .cpp takes
  the aggregate prerequisites in ../ form: definitions.h, api.h, core/macros.h,
  engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
  utf.cpp case), core/types.h, font/ttf_tables.h, font/ttf_unpack.h,
  font/ttf_access.h; ucd/tables.h and segment/classification.h are not needed.
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (font/ttf_access.md) records the declarations-only
  change. Verified: both targets compile, the aggregate still compiles, and all
  20 goldens match.
- font/ttf_byteswap.h -> font/ttf_byteswap.cpp: the 11 static bounds/marking/byteswap
  helpers (kbts__BeginBounds, kbts__EndBounds, kbts__AddressIsMarked,
  kbts__SpanIsInBounds, kbts__UnpackChainedSequenceRuleChecked,
  kbts__CheckAndMarkRegion, kbts__MarkOkToReadContext, kbts__ByteSwapArray16Context,
  kbts__ByteSwapArray32Context, kbts__ByteSwap16InPlaceContext,
  kbts__ByteSwap32InPlaceContext) left the header as external-linkage definitions in
  font/ttf_byteswap.cpp (de-staticised); the header keeps the kbts__byteswap_context,
  kbts__bounds and kbts__check_and_mark_region_result_flags typedefs/enums and
  declares the helpers plainly. The two "@Incomplete: Make this table-local." notes
  travel with their definitions into the .cpp. The block carries no static data
  tables and no allocation sites. The .cpp takes the aggregate prerequisites in ../
  form: definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for
  core/types.h's transitive feature-set symbols — the utf.cpp case), core/types.h,
  font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h; ucd/tables.h and
  segment/classification.h are not needed. Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (font/ttf_byteswap.md) records the declarations-only change and
  corrects the dependency attribution (the unchecked byteswap helpers and
  kbts__MarkOkToRead live in core/types.h, not core/macros.h). Verified: both
  targets compile, the aggregate still compiles, and all 20 goldens match.
- font/ttf_byteswap_tables.h -> font/ttf_byteswap_tables.cpp: the 17 static/forceinline
  coverage/byteswap helpers (kbts__LookupBeginsWithCoverage, kbts__GsubLookupBeginsWithCoverage,
  kbts__GposLookupBeginsWithCoverage, kbts__ByteSwapFeature, kbts__ByteSwapGsubGposCommon,
  kbts__ByteSwapLookup, kbts__ByteSwapCoverage, kbts__ByteSwapDevice, kbts__ByteSwapAnchor,
  kbts__ByteSwapBaseArray, kbts__ByteSwapValueRecord, kbts__DeltaSetIndexMapBytesPerEntry,
  kbts__DeltaSetIndexMapBitsPerInnerIndex, kbts__ByteSwapDeltaSetIndexMap,
  kbts__ByteSwapItemVariationStore, kbts__ByteSwapMarkArray,
  kbts__ByteSwapChainedSequenceRuleSet) left the header as external-linkage definitions
  in font/ttf_byteswap_tables.cpp (de-staticised); the header keeps the
  kbts__cover_glyph_result typedef and the four KBTS__DLLIST_* macros (used by later
  headers) and declares the helpers plainly. The in-body notes travel with their
  definitions into the .cpp. The block carries no static data tables and no
  allocation sites. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case), core/types.h, font/ttf_tables.h,
  font/ttf_unpack.h, font/ttf_access.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h; ucd/tables.h and segment/classification.h are not needed.
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (font/ttf_byteswap_tables.md) records the
  declarations-only change.   Verified: both targets compile (the C4366 unaligned-address
  noise is now attributed to the new .cpp), the aggregate still compiles, the bodies
  were diffed verbatim against the unmodified reference, and all 20 goldens match.
- font/ttf_classdef.h -> font/ttf_classdef.cpp: the 5 class-definition/coverage/
  sequence-context helpers (kbts__DumpClassDefinition (KBTS_DUMP-gated),
  kbts__ByteSwapClassDefinition, kbts__GlyphClassFromTable, kbts__CoverGlyph,
  kbts__ByteSwapSequenceContextSubtable) left the header as external-linkage
  definitions in font/ttf_classdef.cpp (de-staticised); the header keeps the
  kbts__glyph_class_from_table_result typedef and declares the helpers plainly.
  The #ifdef KBTS_DUMP guard around kbts__DumpClassDefinition stays around both its
  declaration and its definition, matching its KBTS_DUMP-gated call site in
  kbts__ByteSwapSequenceContextSubtable. The block carries no static data tables
  and no allocation sites. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case), core/types.h,
  font/ttf_tables.h, font/ttf_unpack.h, font/ttf_access.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h, font/ttf_classdef.h; ucd/tables.h and
  segment/classification.h are not needed. font/ttf_unpack.h is kept even though
  ttf_classdef's own bodies do not use it: ttf_byteswap_tables.h's
  kbts__ByteSwapValueRecord declaration references kbts__unpacked_value_record, so
  the TU pulls it transitively — the utf.cpp case again (dropping it failed with
  C4430/C2146 against the ttf_byteswap_tables.h declaration). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (font/ttf_classdef.md) records the declarations-only change.
  Verified: both targets compile, the aggregate still compiles, the bodies were
  diffed verbatim against the unmodified reference, and all 20 goldens match.
- engine/lookup_filter.h -> engine/lookup_filter.cpp: the 9 static glyph-filtering/
  lookup-matrix helpers (kbts__SkipFlags, kbts__GlyphPassesLookupFilter,
  kbts__SkipGlyph, kbts__GlyphIsValid, kbts__GlyphLookupMatrixIndex,
  kbts__IdSequentialLookupMatrixIndex, kbts__GlyphLookupSubtableMatrixIndex,
  kbts__FlatLookupIndex, kbts__GlyphIncludedInLookupSubtable) left the header as
  external-linkage definitions in engine/lookup_filter.cpp (de-staticised); the
  header keeps the kbts__skip_flags typedef/enum, the four KBTS__SKIP_FLAGS_*
  macros (with the Harfbuzz-behaviour comment) and the kbts__matrix_index typedef,
  and declares the helpers plainly. The block carries no static data tables and no
  allocation sites. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case), core/types.h,
  font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h, font/ttf_classdef.h, engine/lookup_filter.h;
  ucd/tables.h and segment/classification.h are not needed, and font/ttf_access.h
  is dropped as unreachable (lookup_filter and the intermediate headers'
  declarations reference no accessors — the ttf_byteswap.cpp precedent). The
  font/ttf_byteswap.h and font/ttf_byteswap_tables.h includes are pulled in
  transitively: lookup_filter needs kbts__CoverGlyph (ttf_classdef.h) and
  kbts__cover_glyph_result (ttf_byteswap_tables.h), whose declarations need the
  byteswap context and kbts__unpacked_value_record. Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/lookup_filter.md) records the declarations-only change.
  Verified: both targets compile, the aggregate still compiles, the bodies were
  diffed verbatim against the unmodified reference, and all 20 goldens match.
- font/ttf_byteswap_subtables.h -> font/ttf_byteswap_subtables.cpp: the 4
  subtable-byteswap helpers (kbts__DumpCoverage (KBTS_DUMP-gated),
  kbts__ByteSwapChainedSequenceContextSubtable, kbts__ByteSwapGsubLookupSubtable,
  kbts__ByteSwapGposLookupSubtable) left the header as external-linkage definitions
  in font/ttf_byteswap_subtables.cpp (de-staticised); the header keeps nothing else
  (no typedefs, no macros) and declares the helpers plainly. The #ifdef KBTS_DUMP
  guard around kbts__DumpCoverage stays around both its declaration and its
  definition, matching its KBTS_DUMP-gated call site in
  kbts__ByteSwapChainedSequenceContextSubtable. The block carries no static data
  tables and no allocation sites. The .cpp takes the aggregate prerequisites in
  ../ form: definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for
  core/types.h's transitive feature-set symbols — the utf.cpp case), core/types.h,
  font/ttf_tables.h, font/ttf_unpack.h, font/ttf_access.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h, font/ttf_classdef.h, font/ttf_byteswap_subtables.h;
  ucd/tables.h, segment/classification.h and engine/lookup_filter.h are not needed
  (the header's declarations and bodies reference no lookup-filter symbols — the
  lookup_filter.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
  by the library and the drift driver). The contract doc records the
  declarations-only change. Verified: both targets compile, the aggregate still
  compiles, the bodies were diffed verbatim against the unmodified reference, and
  all 20 goldens match.
- font/blob.h -> font/blob.cpp: the 3 blob-access helpers (kbts__BlobTableData,
  kbts__BlobTableHeaderCheckedManualSize, kbts__GlyphClasses) left the header as
  external-linkage definitions in font/blob.cpp (de-staticised); the header keeps
  the two cast macros (kbts__BlobTableDataType, kbts__BlobTableHeaderChecked) and
  declares the helpers plainly. The block carries no static data tables and no
  allocation sites. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case), core/types.h (the
  kbts__ReadU16Unaligned wrapper), font/ttf_tables.h (the glyph-class enum and
  kbts__gdef), font/ttf_unpack.h, font/ttf_byteswap.h, font/ttf_byteswap_tables.h,
  font/ttf_classdef.h (kbts__GlyphClassFromTable; its declarations pull
  ttf_byteswap_tables.h and ttf_unpack.h transitively), font/blob.h;
  ucd/tables.h, segment/classification.h, font/ttf_access.h, engine/lookup_filter.h
  and font/ttf_byteswap_subtables.h are not needed (the blob declarations and
  bodies reference no access/lookup-filter/subtable symbols — the lookup_filter.cpp
  precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and
  the drift driver). The contract doc (font/blob.md) records the declarations-only
  change. Verified: both targets compile, the aggregate still compiles, the bodies
  were diffed verbatim against the unmodified reference, and all 20 goldens match.
- engine/script_shaper.h -> engine/script_shaper.cpp: the 3 internal helpers
  (kbts__ScriptIsWeak, kbts__ShaperRtl, kbts__ShaperIsComplex) left the header as
  external-linkage definitions in engine/script_shaper.cpp (de-staticised); the
  header declares only those three. The two public functions (kbts_ScriptIsComplex,
  kbts_ScriptDirection) are declared in api.h (the single source for public
  declarations) and are no longer declared in this header; their definitions live
  in script_shaper.cpp and see them through api.h. The "// @Incomplete?" marker
  travels verbatim with kbts__ShaperIsComplex's definition. The block carries no
  static data tables and no allocation sites. The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h, api.h, engine/pipeline.h (the
  kbts__script_properties type and the extern kbts__ScriptProperties table),
  engine/script_shaper.h; core/macros.h, core/types.h, ucd/tables.h,
  segment/classification.h and every font header are not needed (the bodies are
  pure enum comparisons plus the ScriptProperties lookup — the lookup_filter.cpp
  precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and
  the drift driver). The contract doc (engine/script_shaper.md) records the
  declarations-only change and corrects the public-declaration statement (both
  public functions are declared in api.h). Verified: both targets compile, the
  aggregate still compiles, the bodies were diffed verbatim against the unmodified
  reference, and all 20 goldens match.
- font/glyph_lookup.h -> font/glyph_lookup.cpp: the 2 codepoint-to-glyph helpers
  (kbts_CodepointToGlyphId, kbts_CodepointToGlyph) left the header as
  external-linkage definitions in font/glyph_lookup.cpp. Both are public
  (declared in api.h:125-126), so per the declaration-ownership rule their
  declarations live in api.h and are not repeated in the subsystem header; the
  header therefore declares nothing and keeps an empty namespace block — the first
  subsystem header to end up with no declarations, because both of its functions
  are public and it has no internal helpers, typedefs or macros. The block carries
  no static data tables and no allocation sites; the in-body notes (the Microsoft
  SubHeaderKeys comment, the "@Cleanup: garbage compatibility-with-broken-fonts"
  note) travel verbatim with their definitions. The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h, api.h, core/macros.h,
  engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
  utf.cpp case), ucd/tables.h (the 8 Unicode-property accessors), core/types.h
  (the unaligned read wrappers), font/ttf_tables.h (the cmap record types and the
  glyph-class enum), font/blob.h (kbts__GlyphClasses), font/glyph_lookup.h;
  segment/classification.h, font/ttf_unpack.h, font/ttf_access.h,
  font/ttf_byteswap.h, font/ttf_byteswap_tables.h, font/ttf_classdef.h,
  engine/lookup_filter.h, font/ttf_byteswap_subtables.h and engine/script_shaper.h
  are not needed (the bodies reference no byteswap/access/classdef/lookup-filter/
  script-shaper symbols — the lookup_filter.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (font/glyph_lookup.md) records the declarations-only change and
  the empty-header outcome, and notes the pre-existing duplicated public
  declarations still in codec/utf.h and core/types.h. Verified: both targets
  compile (the empty header is harmless), the aggregate still compiles, the bodies
  were diffed verbatim against the unmodified reference, and all 20 goldens match.
- engine/iteration.h -> engine/iteration.cpp: the 5 feature/lookup iteration
  helpers (kbts__IterateFeatures, kbts__IsValidFeatureIteration, kbts__NextFeature,
  kbts__IterateLookups, kbts__NextLookup) left the header as external-linkage
  definitions in engine/iteration.cpp (de-staticised); the header keeps the
  kbts__iterate_features and kbts__iterate_lookups typedefs and declares the
  helpers plainly. The block carries no static data tables and no allocation
  sites; the `// @Incomplete` feature-variation markers travel verbatim with
  their definitions. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h, engine/pipeline.h (the kbts__feature_set
  type and the kbts__FeatureTagToId declaration), core/types.h (kbts_shape_config,
  kbts__ReadU16Unaligned, kbts__ContainsFeature), font/ttf_tables.h (the
  shaping-table record structs), font/ttf_unpack.h (the kbts__feature_pointer
  typedef used by kbts__NextFeature and pulled in transitively by
  font/ttf_access.h's kbts__GetFeature declaration — the ttf_classdef.cpp case),
  font/ttf_access.h (kbts__GetFeature, kbts__GetLookup), font/blob.h (the
  kbts__BlobTableDataType macro), engine/iteration.h; ucd/tables.h,
  segment/classification.h, font/ttf_byteswap.h, font/ttf_byteswap_tables.h,
  font/ttf_classdef.h, engine/lookup_filter.h, font/ttf_byteswap_subtables.h,
  engine/script_shaper.h and font/glyph_lookup.h are not needed (the declarations
  and bodies reference no Unicode-property, byteswap/classdef/lookup-filter/
  subtable/script-shaper/glyph-lookup symbols — the lookup_filter.cpp precedent).
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (engine/iteration.md) records the declarations-only
  change. Verified: both targets compile, the aggregate still compiles, and all
  20 goldens match.
- engine/glyph_list.h -> engine/glyph_list.cpp: the 3 glyph-list helpers
  (kbts__UnbucketGlyph, kbts__IdLookupListIndex, KBTS__DLLIST_SWAP) left the
  header as external-linkage definitions in engine/glyph_list.cpp
  (de-staticised); the header keeps the two macros verbatim (KBTS__DLLIST_SORT,
  KBTS__FOR_GLYPH) and declares the helpers plainly. The block carries no static
  data tables and no allocation sites. With kbts__IdLookupListIndex external, its
  unreferenced-static C4505 noise is gone; the unused-Scratchpad C4100 now
  attributes to the .cpp. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h (kbts_glyph, the kbts_shape_scratchpad forward typedef), api.h,
  core/macros.h (KBTS__MIN, KBTS__DELETED_SORT_KEY), engine/pipeline.h (kept for
  core/types.h's transitive feature-set symbols — the utf.cpp case),
  core/types.h (the full kbts__bucketed_glyph struct for the
  Glyph->Bucketed->SortKey dereference), engine/glyph_list.h; ucd/tables.h,
  segment/classification.h and every font header are not needed (the declarations
  and bodies reference no Unicode-property, record, unpack, access, byteswap,
  classdef, lookup-filter, subtable, blob, script-shaper, glyph-lookup or
  iteration symbols — the script_shaper.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/glyph_list.md) records the declarations-only change
  and corrects the type attributions. Verified: both targets compile, the
  aggregate still compiles, the bodies and macros were diffed verbatim against
  the unmodified reference, and all 20 goldens match.
- engine/glyph_storage.h -> engine/glyph_storage.cpp: the 1 static data table
  (kbts__ShaperOpLists, the per-shaper op-list table) left the header as a sized
  extern declaration and a sized definition in engine/glyph_storage.cpp (the
  `/* SHAPER, */` initializer comments travel with the definition), and the 4
  helpers (kbts__PointerBumpAllocator, kbts__PointerPush static;
  kbts__GsubSequentialLookupCount, kbts__SequentialLookupCount
  qor_pp_forceinline) left the header as external-linkage definitions
  (de-staticised/de-inlined). The header keeps the kbts__gsub_frame and
  kbts__pointer_bump_allocator typedefs and the two push macros verbatim. The
  block carries no allocation sites — the bump allocator places over
  caller-supplied memory, it does not heap-allocate. The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h (KBTS_SHAPER_COUNT, kbts_glyph,
  kbts_uptr), api.h, core/macros.h (KBTS__BUCKETED_GLYPHS_PER_BLOCK — pulled in
  transitively by core/types.h's kbts__bucketed_glyph_block, the utf.cpp case),
  engine/pipeline.h (the kbts__op_list type, the extern kbts__OpList_* tables
  whose addresses the initializer takes, and kbts__feature_set for
  core/types.h), core/types.h (kbts_shape_config and
  kbts__shape_config_FeatureStageFirstLookupIndices), font/ttf_tables.h
  (kbts__sequence_lookup_record, the kbts__gsub_frame member),
  engine/glyph_storage.h; ucd/tables.h, segment/classification.h,
  font/ttf_unpack.h, font/ttf_access.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h, font/ttf_classdef.h, engine/lookup_filter.h,
  font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
  font/glyph_lookup.h, engine/iteration.h and engine/glyph_list.h are not
  needed (the declarations and bodies reference no unpack/access/byteswap/
  classdef/lookup-filter/subtable/blob/script-shaper/glyph-lookup/iteration/
  glyph-list symbols — the script_shaper.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/glyph_storage.md) records the declarations-only
  change. Verified: both targets compile (no new warnings), the aggregate still
  compiles, the table and bodies were diffed verbatim against the unmodified
  reference, and all 20 goldens match.
- core/allocator.h -> core/allocator.cpp: the 15 static allocator/arena helpers
  (kbts__NullAllocator, kbts__DefaultAllocator, kbts__AllocatorAllocate,
  kbts__AllocatorFree, kbts__EnsureArenaInitialized, kbts__ArenaPushBlock,
  kbts__ArenaBlockIsValid, kbts__ClearArena, kbts__PushSize, kbts__BeginLifetime,
  kbts__EndLifetime, kbts__MoveArena, kbts__FreeArena, kbts__ArenaAllocator,
  kbts__InitializeFixedMemoryArena) left the header as external-linkage
  definitions in core/allocator.cpp (de-staticised); the header keeps the five
  macros verbatim (kbts__AllocatorAllocateType, kbts__AllocatorAllocateArray,
  KBTS_ARENA_MIN_BLOCK_SIZE, kbts__PushType, kbts__PushArray) and declares the
  helpers plainly. The D4 marker travels with kbts__DefaultAllocator's definition
  into the .cpp — the block's one allocation site, where the default allocator
  routes KBTS allocations through KBTS_MALLOC / KBTS_FREE. The block carries no
  static data tables. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h (the KBTS__* macros, KBTS_MALLOC/KBTS_FREE,
  KBTS_ASSERT), engine/pipeline.h (kept for core/types.h's transitive feature-set
  symbols — the utf.cpp case), core/types.h (kbts__arena_block,
  kbts__arena_lifetime), font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h
  and font/ttf_byteswap_tables.h (the KBTS__DLLIST_SENTINEL_INIT /
  KBTS__DLLIST_REMOVE / KBTS__DLLIST_INSERT_BEFORE macros the arena bodies use to
  splice the block/free-list sentinels; the byteswap_tables declarations pull in
  ttf_tables, ttf_unpack and ttf_byteswap transitively — the ttf_classdef.cpp
  case); ucd/tables.h, segment/classification.h, font/ttf_access.h,
  font/ttf_classdef.h, engine/lookup_filter.h, font/ttf_byteswap_subtables.h,
  font/blob.h, engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
  engine/glyph_list.h and engine/glyph_storage.h are not needed (the declarations
  and bodies reference no UCD/classification/accessor/classdef/lookup-filter/
  subtable/blob/script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage
  symbols — the script_shaper.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (core/allocator.md) records the declarations-only change and
  the moved D4 marker. Verified: both targets compile (no new warnings), the
  aggregate still compiles, the bodies were diffed verbatim against the
  unmodified reference (modulo the Step B KBTS_ALIGNOF/KBTS_MEMSET substitutions,
  the de-staticising and the five header macros), and all 20 goldens match.
- engine/shape_scratchpad.h -> engine/shape_scratchpad.cpp: the 4 shape-scratchpad
  sizing/placement/creation helpers (kbts_SizeOfShapeScratchpad,
  kbts_PlaceShapeScratchpad, kbts_PlaceShapeScratchpadFixedMemory,
  kbts_CreateShapeScratchpad) left the header as external-linkage definitions in
  engine/shape_scratchpad.cpp. All four are public (KBTS_EXPORT in the original,
  declared in api.h), so per the declaration-ownership rule their declarations live
  in api.h and are not repeated here; the header therefore declares nothing and
  keeps an empty namespace block — the second subsystem header to end up with no
  declarations (font/glyph_lookup.h was the first). The block carries no static data
  tables; the `// @Duplication with SizeOfShapeScratchpad().` note travels verbatim
  with kbts_PlaceShapeScratchpad's definition, and the D4 marker travels with its
  kbts__DefaultAllocator fallback (the block's one allocation site, where a
  scratchpad placed without a caller-supplied allocator routes through the default
  allocator). The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case), core/types.h,
  font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h (the KBTS__DLLIST_SENTINEL_INIT macro the bodies use to
  initialise the bucket/free-bucket sentinels; the byteswap_tables declarations pull
  in ttf_tables, ttf_unpack and ttf_byteswap transitively — the allocator.cpp case),
  font/blob.h, engine/glyph_storage.h, core/allocator.h and
  engine/shape_scratchpad.h; ucd/tables.h, segment/classification.h,
  font/ttf_access.h, font/ttf_classdef.h, engine/lookup_filter.h,
  font/ttf_byteswap_subtables.h, engine/script_shaper.h, font/glyph_lookup.h,
  engine/iteration.h and engine/glyph_list.h are not needed (the bodies reference no
  UCD/classification/accessor/classdef/lookup-filter/subtable/script-shaper/
  glyph-lookup/iteration/glyph-list symbols — the script_shaper.cpp precedent).
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (engine/shape_scratchpad.md) records the
  declarations-only change and the moved D4 marker. Verified: both targets compile
  (the two C4366 unaligned-address warnings are now attributed to the new .cpp), the
  aggregate still compiles, the bodies were diffed verbatim against the unmodified
  reference (modulo the Step B KBTS_MEMSET substitution and the KBTS_EXPORT
  removal), and all 20 goldens match.
- engine/bucketed_glyphs.h -> engine/bucketed_glyphs.cpp: the 8 bucketed-glyph
  filing/sorting/re-bucketing helpers (kbts__NewBucketedGlyphBlock,
  kbts__InsertGlyphIntoBucket, kbts__BucketGlyphBlocks, kbts__BucketGlyph,
  kbts__GsubMutate, kbts__BucketedGlyphIsValid, kbts__FreeBucketedGlyphBlock,
  kbts__SortGlyphBucket) left the header as external-linkage definitions in
  engine/bucketed_glyphs.cpp (de-staticised: the six `static` helpers and the
  qor_pp_noinline/qor_pp_forceinline markers on kbts__BucketGlyphBlocks and
  kbts__GsubMutate drop off); all eight are internal (kbts__, none in api.h), so
  the header declares them plainly. The block carries no static data tables; the
  `// @Speed: Use merge sort?` and `// Out-of-bounds glyphs traverse every lookup,
  I guess.` notes travel verbatim with their definitions. The D4 marker travels
  with kbts__NewBucketedGlyphBlock's kbts__AllocatorAllocate call (the block's one
  allocation site, where new bucketed-glyph blocks are allocated through the
  scratchpad's allocator, which defaults to kbts__DefaultAllocator). The .cpp takes
  the aggregate prerequisites in ../ form: definitions.h, api.h, core/macros.h,
  engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
  utf.cpp case), core/types.h, font/ttf_tables.h, font/ttf_unpack.h,
  font/ttf_byteswap.h, font/ttf_byteswap_tables.h (the KBTS__DLLIST_INSERT_BEFORE /
  KBTS__DLLIST_REMOVE macros the bodies use to splice the block sentinels; the
  byteswap_tables declarations pull in ttf_tables, ttf_unpack and ttf_byteswap
  transitively — the allocator.cpp case), engine/lookup_filter.h
  (kbts__IdSequentialLookupMatrixIndex and kbts__matrix_index; its declarations
  also reference kbts__unpacked_lookup from ttf_unpack.h), font/blob.h
  (kbts__GlyphClasses), engine/glyph_list.h (kbts__UnbucketGlyph),
  engine/glyph_storage.h (kbts__SequentialLookupCount), core/allocator.h
  (kbts__AllocatorAllocate) and engine/bucketed_glyphs.h; ucd/tables.h,
  segment/classification.h, font/ttf_access.h, font/ttf_classdef.h,
  font/ttf_byteswap_subtables.h, engine/script_shaper.h, font/glyph_lookup.h and
  engine/iteration.h are not needed (the bodies reference no
  UCD/classification/accessor/classdef/subtable/script-shaper/glyph-lookup/
  iteration symbols — the script_shaper.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/bucketed_glyphs.md) records the declarations-only
  change and the moved D4 marker. Verified: both targets compile (the C4100
  'ScanBackwards' unreferenced-parameter noise is now attributed to the new .cpp),
  the aggregate still compiles, the bodies were diffed verbatim against the
  unmodified reference (modulo the de-staticising and the D4 marker — there are no
   Step B substitutions in these bodies), and all 20 goldens match.
- engine/glyph_storage_ops.h -> engine/glyph_storage_ops.cpp: the 5 glyph-storage
  management helpers (kbts__InsertGlyph, kbts__InsertGlyphBefore, kbts__InsertGlyphAfter,
  kbts__FreeGlyph, kbts__SetGlyphPreserveLinksAndUserId) left the header as
  external-linkage definitions in engine/glyph_storage_ops.cpp (de-staticised: the
  five `static` markers drop off); all five are internal (kbts__, none in api.h),
  so the header declares them plainly. The block carries no static data tables; the
  `// No matter what, clear bucketing information on new glyphs.` note travels
  verbatim with kbts__InsertGlyph's definition. The D4 marker travels with
  kbts__InsertGlyph's kbts__PushType call (the block's one allocation site, where a
  glyph is pushed from Storage->Arena when the free list is empty and the arena's
  allocator defaults to kbts__DefaultAllocator). The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h (kbts_glyph, kbts_glyph_storage), api.h,
  core/macros.h, engine/pipeline.h (kept for core/types.h's transitive feature-set
  symbols — the utf.cpp case), core/types.h (the full kbts_shape_scratchpad struct),
  font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h (the KBTS__DLLIST_REMOVE / KBTS__DLLIST_INSERT_BEFORE
  macros the bodies use; the byteswap_tables declarations pull in ttf_tables,
  ttf_unpack and ttf_byteswap transitively — the ttf_classdef.cpp case),
  engine/glyph_list.h (kbts__UnbucketGlyph), core/allocator.h (kbts__PushType) and
  engine/glyph_storage_ops.h; ucd/tables.h, segment/classification.h,
  font/ttf_access.h, font/ttf_classdef.h, engine/lookup_filter.h,
  font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
  font/glyph_lookup.h, engine/iteration.h, engine/glyph_storage.h,
  engine/shape_scratchpad.h and engine/bucketed_glyphs.h are not needed (the
  declarations and bodies reference no UCD/classification/accessor/classdef/
  lookup-filter/subtable/blob/script-shaper/glyph-lookup/iteration/glyph-storage/
  shape-scratchpad/bucketed-glyphs symbols — the script_shaper.cpp precedent).
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (engine/glyph_storage_ops.md) records the
  declarations-only change and the moved D4 marker. Verified: both targets compile
  (no new warnings), the aggregate still compiles, the bodies were diffed verbatim
  against the unmodified reference (modulo the de-staticising and the D4 marker —
  there are no Step B substitutions in these bodies), and all 20 goldens match.
- engine/sequence_lookup.h -> engine/sequence_lookup.cpp: the 4 sequence-lookup
  matching helpers (kbts__MatchIdOrClassSequenceSlowPath, kbts__MatchCoverageSequence,
  kbts__BranchlessCompareArray16, kbts__DoSequenceLookup) left the header as
  external-linkage definitions in engine/sequence_lookup.cpp (de-staticised: the
  three `static` markers drop off, and the qor_pp_noinline marker on
  kbts__MatchIdOrClassSequenceSlowPath drops off with them); all four are internal
  (kbts__, none in api.h), so the header declares them plainly and keeps the two
  result/match typedefs. The multi-line signature continuations were re-aligned to
  the de-prefixed signatures (first-parameter alignment, the reference's
  convention). The block carries no static data tables and no allocation sites
  (the rule arrays are stack locals); the in-body notes (`// @Speed: We are calling
  this twice...`, `// @Incomplete: Do this with all sequence types!`,
  `// @Hardcoded: Pre-alloc this using LookupInfo!`, the `// @Robustness:` pair and
  the dispatch-mechanism / coverage-rolling comments) travel verbatim with their
  definitions. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h (kbts_glyph, kbts_glyph_storage), api.h, core/macros.h (KBTS__ZERO,
  KBTS__FOR, KBTS__POINTER_OFFSET, KBTS__POINTER_AFTER,
  KBTS_INSTRUMENT_FUNCTION_BEGIN/END), engine/pipeline.h (kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case), core/types.h
  (kbts__ReadU16Unaligned), font/ttf_tables.h (the sequence/chained-context record
  types), font/ttf_unpack.h (kbts__unpacked_lookup and the chained-rule unpack
  declarations), font/ttf_access.h (the rule-set and rule accessors),
  font/ttf_byteswap.h, font/ttf_byteswap_tables.h (kbts__cover_glyph_result; pulled
  in transitively by ttf_classdef.h's declarations — the ttf_classdef.cpp case),
  font/ttf_classdef.h (kbts__GlyphClassFromTable, kbts__CoverGlyph) and
  engine/lookup_filter.h (kbts__GlyphIsValid, kbts__SkipGlyph,
  kbts__GlyphPassesLookupFilter, kbts__skip_flags; its kbts__SkipFlags declaration
  also references kbts__feature_id and kbts_shaper from engine/pipeline.h);
  ucd/tables.h, segment/classification.h, font/ttf_byteswap_subtables.h,
  font/blob.h, engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
  engine/glyph_list.h, engine/glyph_storage.h, core/allocator.h,
  engine/shape_scratchpad.h, engine/bucketed_glyphs.h and
  engine/glyph_storage_ops.h are not needed (the declarations and bodies reference
  no UCD/classification/subtable/blob/script-shaper/glyph-lookup/iteration/
  glyph-list/glyph-storage/allocator/scratchpad/bucketed/storage-ops symbols — the
  script_shaper.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
  by the library and the drift driver). The contract doc (engine/sequence_lookup.md)
  records the declarations-only change. Verified: both targets compile (no new
  warnings), the aggregate still compiles, the bodies were diffed verbatim against
  the unmodified reference (modulo the de-staticising, the dropped qor_pp_noinline
  marker and the continuation re-alignment), and all 20 goldens match.
- engine/gpos_adjust.h -> engine/gpos_adjust.cpp: the 7 GPOS-adjustment helpers
  (kbts__ApplyValueRecord, kbts__NextGlyph, kbts__AttachGlyph,
  kbts__SetLookupOnePastLastGlyph, kbts__GetCursiveFlags, kbts__SetCursiveFlags and
  kbts__DoSingleAdjustment) left the header as external-linkage definitions in
  engine/gpos_adjust.cpp (de-staticised: the five `static` markers and the two
  qor_pp_forceinline markers on kbts__GetCursiveFlags/kbts__SetCursiveFlags drop
  off); all seven are internal (kbts__, none in api.h), so the header declares them
  plainly and keeps the kbts__cursive_flags typedef/enum. The local
  KBTS__PAIR_SEARCH macro and the `enum{SkipUnicodeFlags = ...}` stay inside
  kbts__DoSingleAdjustment's definition. The multi-line signature continuations were
  re-aligned to the de-prefixed signature (first-parameter alignment, the
  reference's convention). The block carries no static data tables and no allocation
  sites; the in-body notes (the "@Speed: Fuck this." attachment fix-up, the
  cursive-positioning explanation, the ":MultipleSubstSadness" harfbuzz-issue links,
  the "@Speed: This is duplicating work" and the Harfbuzz-clears-advance note) travel
  verbatim with their definitions. The .cpp takes the aggregate prerequisites in ../
  form: definitions.h (kbts_glyph, kbts_glyph_storage, the kbts_shape_scratchpad /
  kbts_shape_config typedefs, KBTS_SHAPING_TABLE_GPOS, KBTS_BLOB_TABLE_ID_GDEF, the
  KBTS_GLYPH_FLAG_* and KBTS_UNICODE_FLAG_* enums), api.h, core/macros.h (KBTS__FOR,
  KBTS__POINTER_OFFSET/AFTER, KBTS__ZERO, KBTS_INSTRUMENT_*,
  KBTS_MAX_GPOS_LOOKUP_DEPTH), engine/pipeline.h (kept for core/types.h's transitive
  feature-set/op-list symbols — the utf.cpp case), core/types.h (kbts__ReadU16Unaligned
  /ReadU32Unaligned, kbts__ShaperClearsMarkAdvancesInPostGposFixup, the full
  kbts_shape_scratchpad and kbts_shape_config structs), font/ttf_tables.h (the GPOS
  record types and the glyph-class/lookup-flag constants), font/ttf_unpack.h
  (kbts__resolved_value_record, kbts__unpacked_lookup, kbts__ResolveValueRecord,
  kbts__UnpackLookup), font/ttf_access.h (kbts__ResolveAnchorXy, kbts__GetLookup,
  kbts__GetLigatureAttach, kbts__GetMarkInfo, kbts__GetLigatureAttachAnchor),
  font/ttf_byteswap.h and font/ttf_byteswap_tables.h (kbts__GposLookupBeginsWithCoverage
  and kbts__cover_glyph_result; the byteswap_tables declarations pull in the byteswap
  context and the unpacked value record transitively — the ttf_classdef.cpp case),
  font/ttf_classdef.h (kbts__CoverGlyph, kbts__GlyphClassFromTable),
  engine/lookup_filter.h (kbts__skip_flags, kbts__GlyphIsValid, kbts__SkipGlyph,
  kbts__GlyphPassesLookupFilter, the KBTS__SKIP_FLAGS_GPOS_* macros), font/blob.h
  (kbts__BlobTableDataType), engine/script_shaper.h (kbts__ShaperRtl) and
  engine/sequence_lookup.h (kbts__DoSequenceLookup, kbts__sequence_lookup_result);
  ucd/tables.h, segment/classification.h, font/ttf_byteswap_subtables.h,
  font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h, engine/glyph_storage.h,
  core/allocator.h, engine/shape_scratchpad.h (now an empty namespace block) and
  engine/bucketed_glyphs.h/glyph_storage_ops.h are not needed (the declarations and
  bodies reference no UCD/classification/subtable/glyph-lookup/iteration/glyph-list/
  glyph-storage/allocator/scratchpad/bucketed/storage-ops symbols — the
  script_shaper.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by
  the library and the drift driver). The contract doc (engine/gpos_adjust.md) records
  the declarations-only change and corrects the scratchpad attribution (the struct
  lives in core/types.h, not engine/shape_scratchpad.h). Verified: both targets compile
  (no new warnings), the aggregate still compiles, the bodies were diffed verbatim
  against the pre-conversion header (664 normalised lines, zero differences), and all
  20 goldens match.
- engine/shaper_support.h -> engine/shaper_support.cpp: the 2 shaper-support helpers
  (kbts__HangulSyllableInfo static; kbts__SyllabicClassIsConsonant
  qor_pp_forceinline) left the header as external-linkage definitions in
  engine/shaper_support.cpp (de-staticised/de-inlined: the `static` marker and the
  qor_pp_forceinline marker drop off); both are internal (kbts__, none in api.h), so
  the header declares them plainly and keeps the kbts__mcm_sequence_state
  typedef/enum, the kbts__hangul_syllable_type typedef/enum, the
  kbts__hangul_syllable_info struct typedef, the anonymous feature-match flag enum and
  the KBTS__FEATURE_MATCH_MASK* macros. The block carries no static data tables and no
  allocation sites. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h (KBTS__ZERO, KBTS__IN_SET64, KBTS__SET64,
  KBTS__FEATURE_FLAG0), engine/pipeline.h (KBTS__FEATURE_ID_rphf — the header's
  anonymous enum's KBTS__FEATURE_MATCH_FLAG_RPHF = KBTS__FEATURE_FLAG0(rphf) expands
  to it, a direct dependency of the header itself, the aggregate-order rule),
  segment/classification.h (kbts_indic_syllabic_class and the
  KBTS_INDIC_SYLLABIC_CLASS_* enums) and engine/shaper_support.h; ucd/tables.h,
  core/types.h, every font header, engine/lookup_filter.h,
  font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
  font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h, engine/glyph_storage.h,
  core/allocator.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
  engine/glyph_storage_ops.h, engine/sequence_lookup.h and engine/gpos_adjust.h are not
  needed (the bodies are pure codepoint-range comparisons and a set-membership test,
  referencing no UCD/config/font/accessor/byteswap/classdef/lookup-filter/subtable/
  blob/script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/allocator/
  scratchpad/bucketed/storage-ops/sequence-lookup/GPOS symbols — the
  script_shaper.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by
  the library and the drift driver). The contract doc (engine/shaper_support.md)
  records the declarations-only change. Verified: both targets compile (no new
  warnings), the aggregate still compiles, the bodies were diffed verbatim against the
  unmodified   reference (modulo the de-staticising/de-inlining), and all 20 goldens
  match.
- engine/gsub_substitution.h -> engine/gsub_substitution.cpp: the 5 GSUB
  substitution helpers (kbts__BeginLookupApplication, kbts__EndLookupApplication,
  kbts__CurrentBakedFeatureStageIndex, kbts__NextGlyphUid and kbts__DoSubstitution)
  left the header as external-linkage definitions in engine/gsub_substitution.cpp
  (de-staticised/de-inlined: the four `static` markers and the qor_pp_forceinline
  marker on kbts__NextGlyphUid drop off); all five are internal (kbts__, none in
  api.h), so the header declares them plainly and keeps the
  kbts__substitution_result_flags typedef/enum. The multi-line signature
  continuations were re-aligned to the de-staticised signature (first-parameter
  alignment, the reference's convention). The block carries no static data tables
  and no allocation sites; the in-body notes (the type-7 lookup comment, the
  Microsoft deltaGlyphID and next-glyph quotes, the ligature re-attachment
  explanation, the ":BoundsChecking" note, the "@Speed: Re-scan" and
  "@Incomplete: SequenceSkipFlags" markers and the Harfbuzz/Uniscribe sigh) travel
  verbatim with their definitions. The .cpp takes the aggregate prerequisites in
  ../ form: definitions.h (kbts_glyph, kbts_glyph_storage, kbts_font,
  KBTS_SHAPING_TABLE_GSUB, KBTS_SHAPE_ERROR_OUT_OF_MEMORY, KBTS_BLOB_TABLE_ID_GDEF,
  the KBTS_GLYPH_FLAG_* and KBTS_UNICODE_FLAG_* enums), api.h, core/macros.h
  (KBTS__ZERO, KBTS__FOR, KBTS__POINTER_OFFSET/AFTER, KBTS_INSTRUMENT_BLOCK_*,
  KBTS_LOOKUP_STACK_SIZE), engine/pipeline.h (kept for core/types.h's transitive
  feature-set symbols — the utf.cpp case), core/types.h (kbts_shape_scratchpad,
  kbts_shape_config, the unaligned read wrappers), font/ttf_tables.h (the GSUB
  record types, the glyph-class constant and kbts__gdef), font/ttf_unpack.h
  (kbts__unpacked_lookup, kbts__unpacked_reverse_chain_substitution,
  kbts__UnpackLookup, kbts__UnpackReverseChainSubstitution), font/ttf_access.h
  (kbts__GetLookup, kbts__GetSequence, kbts__GetAlternateSet,
  kbts__GetLigatureSet, kbts__GetLigature), font/ttf_byteswap.h and
  font/ttf_byteswap_tables.h (kbts__GsubLookupBeginsWithCoverage and
  kbts__cover_glyph_result; the byteswap_tables declarations pull in the byteswap
  context transitively — the ttf_classdef.cpp case), font/ttf_classdef.h
  (kbts__CoverGlyph), engine/lookup_filter.h (kbts__GlyphIncludedInLookupSubtable,
  kbts__GlyphPassesLookupFilter, kbts__GlyphIsValid, kbts__SkipGlyph,
  kbts__skip_flags and the KBTS__SKIP_FLAGS_GSUB_* macros), font/blob.h
  (kbts__BlobTableDataType), engine/glyph_storage.h (kbts__gsub_frame),
  engine/bucketed_glyphs.h (kbts__GsubMutate), engine/glyph_storage_ops.h
  (kbts__InsertGlyphAfter, kbts__FreeGlyph), engine/sequence_lookup.h
  (kbts__DoSequenceLookup, kbts__MatchCoverageSequence,
  kbts__sequence_lookup_result, kbts__sequence_match), engine/gpos_adjust.h
  (kbts__SetLookupOnePastLastGlyph) and engine/gsub_substitution.h;
  ucd/tables.h, segment/classification.h, font/ttf_byteswap_subtables.h,
  engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
  engine/glyph_list.h, core/allocator.h, engine/shape_scratchpad.h and
  engine/shaper_support.h are not needed (the declarations and bodies reference no
  UCD/classification/subtable/script-shaper/glyph-lookup/iteration/glyph-list/
  allocator/scratchpad/shaper-support symbols — the script_shaper.cpp precedent).
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (engine/gsub_substitution.md) records the
  declarations-only change. Verified: both targets compile (no new warnings —
  gsub_substitution.cpp is clean in both), the aggregate still compiles, the bodies
   were diffed verbatim against the unmodified reference (488 lines, zero
   differences, modulo the de-staticising/de-inlining and the continuation
   re-alignment), and all 20 goldens match.
- engine/driver_support.h -> engine/driver_support.cpp: the 8 driver-support
  helpers (kbts__PushGlyphList, kbts__PopGlyphList, kbts__GsubFrameInitialize,
  kbts__WouldSubstitute, kbts__DllistReverseSublist, kbts__ReadU24BeUnaligned,
  kbts__FreeGlyphBucket, kbts__LoadParents) left the header as external-linkage
  definitions in engine/driver_support.cpp (de-staticised: the eight `static`
  markers drop off); all eight are internal (kbts__, none in api.h), so the
  header declares them plainly and keeps nothing else — no typedefs, no macros,
  no data. The block carries no static data tables and no allocation sites (the
  probe's scratch glyph array is stack-local; KBTS_ASSERT is an assert). The
  multi-line signature continuations of kbts__WouldSubstitute were re-aligned to
  the de-staticised signature (first-parameter alignment, 26 spaces; the
  reference's continuations sat at 37). The in-body notes (the commented-out
  sentinel re-link in kbts__PopGlyphList, the "Glyphs is assumed to be in-order"
  comment) travel verbatim with their definitions. The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h (kbts_glyph, kbts_glyph_storage,
  kbts_glyph_parent, the kbts__feature/kbts__gsub_gpos/kbts__langsys forward
  typedefs, kbts_shaping_table, kbts_b32, KBTS_SHAPER_COUNT), api.h, core/macros.h
  (KBTS__ZERO, KBTS__FOR, KBTS_ASSERT, the type macros), engine/pipeline.h (kept
  for core/types.h's transitive feature-set symbols — the utf.cpp case; also
  iteration.h's kbts__feature_set value member and lookup_filter.h's
  kbts__feature_id/kbts_shaper), ucd/tables.h (the four accessors kbts__LoadParents
  uses: kbts__GetUnicodeDecomposition, kbts__GetDecompositionCodepoint,
  kbts__GetParentInfoDeltas, kbts__GetParentInfoCount), core/types.h
  (kbts__glyph_list, kbts__bucketed_glyph_block_header, kbts_shape_scratchpad,
  kbts_shape_config), font/ttf_tables.h (kbts__lookup_list, kbts__lookup,
  kbts__coverage, kbts__device, kbts__feature_list), font/ttf_unpack.h and
  font/ttf_byteswap.h (pulled in transitively by the declarations of
  engine/lookup_filter.h — kbts__unpacked_lookup — and font/ttf_byteswap_tables.h
  — the ttf_classdef.cpp case), font/ttf_byteswap_tables.h
  (KBTS__DLLIST_SENTINEL_INIT), engine/lookup_filter.h (kbts__skip_flags,
  kbts__GlyphIsValid), engine/iteration.h (kbts__iterate_lookups,
  kbts__IterateLookups, kbts__NextLookup), engine/glyph_storage.h (kbts__gsub_frame),
  engine/gsub_substitution.h (kbts__BeginLookupApplication, kbts__EndLookupApplication,
  kbts__DoSubstitution, kbts__substitution_result_flags,
  KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION) and
  engine/driver_support.h; segment/classification.h, font/ttf_access.h,
  font/ttf_classdef.h, font/ttf_byteswap_subtables.h, font/blob.h,
  engine/script_shaper.h, font/glyph_lookup.h, engine/glyph_list.h,
  core/allocator.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
  engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h and
  engine/shaper_support.h are not needed (the declarations and bodies reference no
  classification/accessor/classdef/subtable/blob/script-shaper/glyph-lookup/
  glyph-list/allocator/scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/
  shaper-support symbols — the script_shaper.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/driver_support.md) records the declarations-only change
  and corrects the dependency attribution (the lookup-iteration helpers live in
  engine/iteration.h and kbts__GlyphIsValid in engine/lookup_filter.h, not
  engine/sequence_lookup.h). Verified: both targets compile (driver_support.cpp is
  clean in both; no new warnings), the aggregate still compiles, the bodies were
  diffed against the unmodified reference (183 lines; the only difference is a
  pre-existing whitespace-only one — the reference's blank line after
  List->OnePastLast->Prev carries two trailing spaces while the pre-conversion
  header carried an empty line, copied verbatim from the header — plus the
  de-staticising, the KBTS_MEMSET->std::memset Step B substitution already in the
  header, and the continuation re-alignment), and all 20 goldens match.
- engine/shaping_ops.h -> engine/shaping_ops.cpp: the single shaping-operations
  driver (kbts__ExecuteOp, the op-kind dispatcher carrying the dotted-circle
  pre-normalisation, full NFD decomposition and selective recomposition, Hangul
  L/V/T composition, the GSUB/GPOS feature passes, GPOS metrics, POST_GPOS_FIXUP
  and the dead #if 0 STCH_POSTPASS block) left the header as an external-linkage
  definition in engine/shaping_ops.cpp (de-staticised: the `static` marker drops
  off); it is internal (kbts__, none in api.h), so the header declares it plainly
  and keeps nothing else — no typedefs, no macros, no data. The local KBTS_C2
  macro and the enum{SortKeyInterval} / enum{KBTS_REMAPPED_CCC_33} stay inside
  the definition; the KBTS_SANITY_CHECK and #if 0 blocks travel verbatim. The
  block carries no static data tables and no allocation sites. The .cpp takes the
  aggregate prerequisites in ../ form: definitions.h, api.h (the public
  kbts_CodepointToGlyph/kbts_CodepointToGlyphId declarations), core/macros.h
  (KBTS__FOR, KBTS__ZERO, KBTS__MIN, KBTS__POINTER_OFFSET/AFTER, KBTS_ASSERT,
  KBTS_INSTRUMENT_*, the KBTS__USE_GLYPH_FEATURE_MASK / KBTS__JOINING_FEATURE_MASK
  macros), engine/pipeline.h (kept for core/types.h's transitive feature-set
  symbols — the utf.cpp case; also kbts__op_kind, the KBTS__OP_KIND_* enum and
  KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS), ucd/tables.h (the decomposition and
  mirror accessors and the KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE* macros),
  segment/classification.h (KBTS_INDIC_SYLLABIC_CLASS_MATRA), core/types.h
  (kbts_shape_scratchpad/kbts_shape_config, kbts__sequential_lookup and its
  accessors, the bucketed-glyph types, the unaligned read wrappers,
  KBTS_MAX_OUTPUT_GLYPHS_PER_INPUT_GLYPH,
  kbts__ShaperClearsMarkAdvancesInPostGposFixup), font/ttf_tables.h (the cmap
  14/UVS record types, the metrics/head/variations records, kbts__gsub_gpos, the
  lookup records and KBTS__GLYPH_CLASS_MARK), font/ttf_unpack.h
  (kbts__unpacked_lookup, kbts__UnpackLookup, kbts__ItemVariationStoreDelta),
  font/ttf_access.h (kbts__GetLookupList, kbts__GetLookup), font/ttf_byteswap.h
  and font/ttf_byteswap_tables.h (kbts__DeltaSetIndexMapBytesPerEntry /
  kbts__DeltaSetIndexMapBitsPerInnerIndex; the byteswap_tables declarations pull
  in the byteswap context and the unpacked value record transitively — the
  ttf_classdef.cpp case), engine/lookup_filter.h (kbts__GlyphIsValid),
  font/blob.h (kbts__BlobTableDataType), engine/script_shaper.h
  (kbts__ShaperRtl), engine/glyph_list.h (KBTS__FOR_GLYPH, KBTS__DLLIST_SORT),
  engine/glyph_storage.h (kbts__gsub_frame), engine/bucketed_glyphs.h
  (kbts__BucketGlyph, kbts__SortGlyphBucket, kbts__BucketedGlyphIsValid),
  engine/glyph_storage_ops.h (kbts__InsertGlyphBefore/kbts__InsertGlyphAfter,
  kbts__FreeGlyph, kbts__SetGlyphPreserveLinksAndUserId), engine/gpos_adjust.h
  (kbts__SetCursiveFlags, kbts__DoSingleAdjustment), engine/shaper_support.h
  (kbts__HangulSyllableInfo, kbts__hangul_syllable_info, the MCM sequence-state
  enum), engine/gsub_substitution.h (kbts__NextGlyphUid,
  kbts__CurrentBakedFeatureStageIndex, kbts__BeginLookupApplication,
  kbts__EndLookupApplication, kbts__DoSubstitution), engine/driver_support.h
  (kbts__LoadParents, kbts__ReadU24BeUnaligned, kbts__DllistReverseSublist,
  kbts__FreeGlyphBucket) and engine/shaping_ops.h; font/ttf_classdef.h,
  font/ttf_byteswap_subtables.h, font/glyph_lookup.h, engine/iteration.h,
  core/allocator.h, engine/shape_scratchpad.h and engine/sequence_lookup.h are
  not needed (the declarations and bodies reference no classdef/subtable/
  glyph-lookup/iteration/allocator/scratchpad/sequence-lookup symbols — the
  script_shaper.cpp precedent; font/glyph_lookup.h and engine/shape_scratchpad.h
  are now empty namespace blocks). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES
  (shared by the library and the drift driver). The contract doc
  (engine/shaping_ops.md) records the declarations-only change. Verified: both
  targets compile (no new warnings — the C4366 unaligned-address noise is now
  attributed to the new .cpp), the aggregate still compiles, the bodies were
  diffed verbatim against the unmodified reference (1621 lines; the only
   differences are the de-staticising, the pre-existing KBTS_MEMCPY->std::memcpy
   Step B substitution and three pre-existing trailing-whitespace blank lines
   carried from the ported header), and all 20 goldens match.
- engine/cluster.h -> engine/cluster.cpp: the cluster shaping driver (kbts__Substitute1,
  kbts__attach_state, kbts__BeginCluster, kbts__EndCluster) left the header as
  external-linkage definitions in engine/cluster.cpp (de-staticised: the three `static`
  markers drop off); all are internal (kbts__, none in api.h), so the header declares
  them plainly and keeps the kbts__attach_state typedef (the shapers carry it by value,
  so the type must stay visible to consumers) and nothing else — no macros, no data. The
  block carries no static data tables — the syllabic transition tables it reads live in
  segment/classification.h — and no direct allocation sites: the `OutOfMemory` labels are
  error paths, and the dotted-circle insertions go through kbts__InsertGlyphBefore, whose
  allocation is already marked in engine/glyph_storage_ops.cpp. The two KBTS_SANITY_CHECK
  blocks (with their KBTS_ASSERT syllabic-position checks) travel verbatim. The multi-line
  signature continuations of kbts__Substitute1 and kbts__BeginCluster were re-aligned to
  the de-staticised signature (first-parameter alignment, 29 and 31 spaces); kbts__EndCluster's
  signature is single-line. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for core/types.h's transitive
  feature-set symbols — the utf.cpp case; also the reph/syllabic position enums),
  segment/classification.h (the syllabic classes/states and transition tables),
  core/types.h, font/ttf_tables.h, font/ttf_unpack.h, font/ttf_access.h, font/ttf_byteswap.h
  and font/ttf_byteswap_tables.h (the byteswap context and unpacked value record, pulled in
  transitively by the declarations of engine/lookup_filter.h and font/ttf_byteswap_tables.h
  — the ttf_classdef.cpp case), engine/lookup_filter.h, font/blob.h, engine/iteration.h,
  engine/glyph_list.h, engine/glyph_storage.h, engine/glyph_storage_ops.h,
  engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h and
  engine/cluster.h; ucd/tables.h, font/ttf_classdef.h, font/ttf_byteswap_subtables.h,
  engine/script_shaper.h, font/glyph_lookup.h, core/allocator.h, engine/shape_scratchpad.h,
  engine/bucketed_glyphs.h, engine/sequence_lookup.h, engine/gpos_adjust.h and
  engine/shaping_ops.h are not needed (the declarations and bodies reference no
  UCD/classdef/subtable/script-shaper/glyph-lookup/allocator/scratchpad/bucketed/
  sequence-lookup/GPOS/shaping-ops symbols — the script_shaper.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver). The
  contract doc (engine/cluster.md) records the declarations-only change. Verified: both
  targets compile (cluster.cpp is clean in both; no new warnings), the aggregate still
  compiles, the bodies were diffed against the unmodified reference (region Ln
  24043-25673; the only differences are the three de-staticisings, the two continuation
  re-alignments and the four pre-existing Step B substitutions — KBTS__FALLTHROUGH ->
  [[fallthrough]] x3 and KBTS_MEMSET -> std::memset x1), and all 20 goldens match.
- engine/op_reader.h -> engine/op_reader.cpp: the op-list reader (kbts__ReadOp) left
  the header as an external-linkage definition in engine/op_reader.cpp
  (de-staticised: the `static` marker drops off); it is internal (kbts__, none in
  api.h), so the header declares it plainly and keeps nothing else — no typedefs, no
  macros, no data. The block carries no static data tables and no allocation sites
  (the body is pure cursor arithmetic over the config's op list). The signature is
  single-line, so no continuation re-alignment is needed. The .cpp takes only the
  prerequisites its declarations and body reach, in aggregate order: definitions.h
  (kbts_b32 and the glyph/font/allocator/arena types core/types.h references),
  core/macros.h (KBTS_INSTRUMENT_FUNCTION_BEGIN/_END, KBTS__BUCKETED_GLYPHS_PER_BLOCK),
  engine/pipeline.h (the op kinds, op lists and feature-stage layout, the
  reph/syllabic position enums and the feature-set types core/types.h references) and
  core/types.h (the shape scratchpad and shape config types), plus
  engine/op_reader.h; api.h, ucd/tables.h, segment/classification.h and every font/
  and engine/ header after pipeline.h are not needed (the body references no
  public-API, UCD, classification, font, glyph-storage, bucketed, sequence or GPOS
  symbols — the script_shaper.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES
  (shared by the library and the drift driver). The contract doc (engine/op_reader.md)
  records the declarations-only change. Verified: both targets compile (op_reader.cpp
  is clean in both; no new warnings), the aggregate still compiles, the body was
  diffed verbatim against the unmodified reference (Ln 25675-25709; the only
  difference is the de-staticising), and all 20 goldens match.
- core/hash.h -> core/hash.cpp: the byte-hash and compare helpers (kbts__MurmurBegin,
  kbts__MurmurAbsorb, kbts__MurmurFinalize, kbts__HashBytes, kbts__BytesEqual) left the
  header as external-linkage definitions in core/hash.cpp (de-staticised: the five
  `static` markers drop off); all are internal (kbts__, none in api.h), so the header
  declares them plainly and keeps the kbts__murmur_state typedef (the shapers carry it
  by value) and nothing else — no macros, no data. The block carries no static data
  tables and no allocation sites (pure integer and byte arithmetic). The reference keeps
  the murmur trio and the FNV pair in two scattered regions (Ln 25717-25748 and Ln
  26377-26400); Step C consolidated them into this one fragment, and each body was
  diffed verbatim against its reference region (the only differences are the five
  de-staticisings). The .cpp takes only the prerequisites its declarations and body
  reach, in aggregate order: definitions.h (the kbts_u32/kbts_u8/kbts_b32/kbts_un type
  macros) and core/macros.h (the KBTS__FOR loop macro), plus core/hash.h; api.h,
  engine/pipeline.h, core/types.h, ucd/tables.h, segment/classification.h and every
  font/ and engine/ header are not needed (the bodies reference no pipeline, config,
  font, UCD or classification symbols — the script_shaper.cpp precedent). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver). The
  contract doc (core/hash.md) records the declarations-only change and corrects the
  macro attribution (the kbts_u* type macros live in definitions.h, not core/macros.h).
  Verified: both targets compile (hash.cpp is clean in both; no new warnings), the
  aggregate still compiles, and all 20 goldens match.
- engine/shape_config.h -> engine/shape_config.cpp: the 11 shape-config functions
  (kbts_ShapeConfigUid, the kbts__PlaceShapeConfig placement engine, the
  kbts_SizeOfShapeConfig2/kbts_SizeOfShapeConfig, kbts_PlaceShapeConfig2/
  kbts_PlaceShapeConfig, kbts_CreateShapeConfig2/kbts_CreateShapeConfig and
  kbts_DestroyShapeConfig lifecycle wrappers, and kbts_CompressShapeConfig /
  kbts_CompressShapeConfigBufferSizes) left the header as external-linkage
  definitions in engine/shape_config.cpp. Ten are public (declared in api.h:108-117),
  so per the declaration-ownership rule their declarations live in api.h and are not
  repeated here; kbts__PlaceShapeConfig is the one internal symbol and is
  de-staticised (`static` drops off) and declared plainly in the header. The header
  is therefore declarations-only — it declares kbts__PlaceShapeConfig and keeps
  nothing else (no typedefs, no macros, no data). The block carries no static data
  tables; the D4 marker travels with kbts_CreateShapeConfig2's kbts__DefaultAllocator
  fallback (the block's one allocation site, where a config created without a
  caller-supplied allocator routes through the default allocator). The .cpp takes the
  aggregate prerequisites in ../ form: definitions.h, api.h (the public declarations
  the definitions see, plus kbts_FontIsValid, kbts_GetVariationInfo,
  kbts_NormalizeVariationVector and kbts_CodepointToGlyph), core/macros.h,
  engine/pipeline.h (the script-properties table, feature-set/op-list/feature-stage
  types, op kinds and kbts__FeatureTagToId), segment/classification.h (pulled
  transitively by engine/cluster.h's kbts__attach_state, which carries a
  kbts_indic_syllabic_class member — the ttf_classdef.cpp case), core/types.h,
  font/ttf_tables.h, font/ttf_unpack.h (kbts__feature_pointer, pulled in
  transitively by font/ttf_access.h's kbts__GetFeature), font/ttf_access.h,
  font/ttf_byteswap.h and font/ttf_byteswap_tables.h (KBTS__DLLIST_SENTINEL_INIT;
  the byteswap_tables declarations pull in the byteswap context and the unpacked
  value record transitively — the ttf_classdef.cpp case), engine/lookup_filter.h,
  font/blob.h, engine/iteration.h, engine/glyph_storage.h, core/allocator.h,
  engine/cluster.h (kbts__Substitute1) and core/hash.h, plus engine/shape_config.h;
  ucd/tables.h, font/ttf_classdef.h, font/ttf_byteswap_subtables.h,
  engine/script_shaper.h, font/glyph_lookup.h, engine/glyph_list.h,
  engine/shape_scratchpad.h, engine/bucketed_glyphs.h, engine/glyph_storage_ops.h,
  engine/sequence_lookup.h, engine/gpos_adjust.h, engine/shaper_support.h,
  engine/gsub_substitution.h, engine/driver_support.h, engine/shaping_ops.h and
  engine/op_reader.h are not needed (the declarations and bodies reference no
  UCD/classdef/subtable/script-shaper/glyph-lookup/glyph-list/scratchpad/bucketed/
  storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/op-reader
  symbols — the script_shaper.cpp precedent; kbts_CodepointToGlyph is public and
  reached through api.h). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the
  library and the drift driver). The contract doc (engine/shape_config.md) records
  the declarations-only change and the moved D4 marker. Verified: both targets
  compile (the three C4366 unaligned-address warnings are now attributed to the new
  .cpp), the aggregate still compiles, the bodies were diffed verbatim against the
  pre-conversion header (841 lines; the only differences are the de-staticising of
  kbts__PlaceShapeConfig and the added D4 marker), and all 20 goldens match.
- engine/shape_context.h -> engine/shape_context.cpp: the 8 shape-context lifecycle
  helpers (kbts_SizeOfShapeContext, kbts_PlaceShapeContext2, kbts_PlaceShapeContext,
  kbts_PlaceShapeContextFixedMemory2, kbts_PlaceShapeContextFixedMemory,
  kbts_CreateShapeContext2, kbts_CreateShapeContext and kbts_DestroyShapeContext) left
  the header as external-linkage definitions in engine/shape_context.cpp. All eight are
  public (declared in api.h:40-47), so per the declaration-ownership rule their
  declarations live in api.h and are not repeated here; the header therefore declares
  nothing and keeps an empty namespace block — the third subsystem header to end up with
  no declarations (font/glyph_lookup.h and engine/shape_scratchpad.h were the first two).
  The block carries no static data tables; the two D4 markers travel with the block's two
  kbts__DefaultAllocator fallbacks — kbts_PlaceShapeContext2 (the five arenas and
  GlyphStorage.Arena are wired to the default allocator when no allocator is given) and
  kbts_CreateShapeContext2 (a context created without a caller-supplied allocator is
  allocated through the default allocator). The .cpp takes the aggregate prerequisites in
  ../ form: definitions.h, api.h, core/macros.h (KBTS__FOR, KBTS__POINTER_OFFSET,
  KBTS__POINTER_AFTER), engine/pipeline.h (kept for core/types.h's transitive
  feature-set/op-list symbols — the utf.cpp case), core/types.h (the kbts_shape_context
  struct and the huge/existing shape-config types), font/ttf_tables.h, font/ttf_unpack.h,
  font/ttf_byteswap.h and font/ttf_byteswap_tables.h (KBTS__DLLIST_SENTINEL_INIT; the
  byteswap_tables declarations pull in the byteswap context and the unpacked value record
  transitively — the ttf_classdef.cpp case), core/allocator.h (kbts__DefaultAllocator,
  kbts__InitializeFixedMemoryArena, kbts__ArenaAllocator, kbts__AllocatorAllocate,
  kbts__FreeArena, kbts__AllocatorFree) and engine/shape_context.h; ucd/tables.h,
  segment/classification.h, font/ttf_access.h, font/ttf_classdef.h,
  engine/lookup_filter.h, font/ttf_byteswap_subtables.h, font/blob.h,
  engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h,
  engine/glyph_storage.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
  engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
  engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h,
  engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h, core/hash.h and
  engine/shape_config.h are not needed (the declarations and bodies reference no
  UCD/classification/accessor/classdef/lookup-filter/subtable/blob/script-shaper/
  glyph-lookup/iteration/glyph-list/glyph-storage/scratchpad/bucketed/storage-ops/
  sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/
  shape-config symbols — the script_shaper.cpp precedent; kbts_DestroyShapeConfig is
  public and reached through api.h). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
  by the library and the drift driver). The contract doc (engine/shape_context.md)
  records the declarations-only change and the moved D4 markers. Verified: both targets
  compile (shape_context.cpp is clean in both; no new warnings), the aggregate still
  compiles, the bodies were diffed verbatim against the unmodified reference (96 content
  lines, zero differences, modulo the KBTS_EXPORT removal, the KBTS_MEMSET->std::memset
  Step B substitution, the two added D4 markers and trailing-whitespace normalisation),
  and all 20 goldens match.
- engine/variation.h -> engine/variation.cpp: the 9 font-variation/metrics functions
  (kbts__Fixed16_16ToFloat, kbts__Fixed16_16ToFloatFromMemory, kbts_GetVariationInfo,
  kbts_NormalizeVariationVector, kbts__StringIdFromOpenTypeStringId,
  kbts_GetVariationAxisInfo, kbts_GetVariationInstance, kbts__IsNan32 and
  kbts_FontMetric) left the header as external-linkage definitions in
  engine/variation.cpp (de-staticised: the three `static` markers on the fixed16 pair
  and the string-id mapper drop off; de-inlined: the qor_pp_forceinline marker on
  kbts__IsNan32 drops off). The five public functions carry no marker in the port
  (KBTS_EXPORT gone in Step B) and per the declaration-ownership rule their
  declarations live in api.h — kbts_GetVariationInfo and kbts_NormalizeVariationVector
  were already declared there, and kbts_GetVariationAxisInfo, kbts_GetVariationInstance
  and kbts_FontMetric were KBTS_EXPORT in the original but had no declaration anywhere
  in the port, so they are added to api.h: the definitions in variation.cpp see them,
  and engine/context_font.h's kbts_GetVariationAxisInfo call keeps a visible
  declaration now that variation.h no longer defines it. The header declares only the
  four internal helpers. The block carries no static data tables — the string-id
  mapping is a function-local table inside kbts__StringIdFromOpenTypeStringId and
  travels with its definition — and no allocation sites. The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h (the kbts types, KBTS_FOURCC, the
  FVAR/AVAR/MVAR blob-table IDs, the font-info string-ID constants, the
  variation-instance flags and the variation/info public types), api.h (the public
  declarations, plus kbts_GetFontInfo2 for kbts_FontMetric's fallback),
  core/macros.h (KBTS__FOR, KBTS__POINTER_OFFSET/AFTER, kbts__Round32/kbts__Floor32,
  KBTS__VARIATION_NORMALIZATION_COMPATIBILITY), engine/pipeline.h (kept for
  core/types.h's transitive feature-set symbols — the utf.cpp case), core/types.h
  (the unaligned read helpers, kbts_font and the item-variation-store forward
  declaration), font/ttf_tables.h (the variation table structures and the
  item-variation-store pointer-offset macros), font/ttf_unpack.h
  (kbts__ItemVariationStoreDelta, kbts__FloatToFixed2_14, kbts__Fixed2_14ToFloat),
  font/blob.h (kbts__BlobTableDataType) and engine/variation.h; ucd/tables.h,
  segment/classification.h, font/ttf_access.h, font/ttf_byteswap.h,
  font/ttf_byteswap_tables.h, font/ttf_classdef.h, engine/lookup_filter.h,
  font/ttf_byteswap_subtables.h, engine/script_shaper.h, font/glyph_lookup.h,
  engine/iteration.h, engine/glyph_list.h, engine/glyph_storage.h, core/allocator.h,
  engine/shape_scratchpad.h, engine/bucketed_glyphs.h, engine/glyph_storage_ops.h,
  engine/sequence_lookup.h, engine/gpos_adjust.h, engine/shaper_support.h,
  engine/gsub_substitution.h, engine/driver_support.h, engine/shaping_ops.h,
  engine/cluster.h, engine/op_reader.h, core/hash.h, engine/shape_config.h and
  engine/shape_context.h are not needed (the declarations and bodies reference no
  UCD/classification/accessor/byteswap/classdef/lookup-filter/subtable/script-shaper/
  glyph-lookup/iteration/glyph-list/glyph-storage/allocator/scratchpad/bucketed/
  storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/
  op-reader/hash/shape-config/shape-context symbols — the script_shaper.cpp
  precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and
  the drift driver). The contract doc (engine/variation.md) records the
  declarations-only change and the api.h additions (api.md's font-information bullet
  gains the FontMetric query), and corrects two attributions:
  KBTS_FOURCC lives in definitions.h, not core/macros.h (the hash.md precedent), and
  KBTS__VARIATION_NORMALIZATION_COMPATIBILITY is defined by both the original
  (kb_text_shape.h) and the port (core/macros.h), so the compatibility branch is
  active in both — the doc's earlier "the port does not define it" claim was wrong.
  Verified: both targets compile (variation.cpp is clean in both; no new warnings),
  the aggregate still compiles, the bodies were diffed verbatim against the
  unmodified reference (region Ln 26798-27162, 365 lines; the only differences are
  the three de-staticisings, the de-inlining, the five KBTS_EXPORT removals and the
  KBTS_MEMCPY->std::memcpy Step B substitution — all intended or pre-existing), and
  all 20 goldens match (reference and ported, read-only).
- engine/context_font.h -> engine/context_font.cpp: the 13 context-font management
  functions (kbts__ShapePushFont, kbts__GetContextFont, kbts__ShapeSetFontVariations,
  kbts_ShapeSetFontVariations, kbts__InitializeContextFont, kbts_ShapePushFont2,
  kbts_ShapePushFont, kbts_ShapePopFont, kbts_ShapePushFontFromFile2,
  kbts_ShapePushFontFromFile, kbts_ShapePushFontFromMemory2,
  kbts_ShapePushFontFromMemory and kbts__InternContextFontInfo) left the header as
  external-linkage definitions in engine/context_font.cpp (de-staticised: the five
  `static` markers drop off); the five internal helpers are declared plainly in the
  header, which keeps the kbts__shape_set_font_variations_flags typedef/enum. The
  eight public functions carry no marker in the port (KBTS_EXPORT gone in Step B):
  seven were already declared in api.h (the ShapePushFont*/ShapePopFont family,
  api.h:48-54), and kbts_ShapeSetFontVariations was KBTS_EXPORT in the original with
  no declaration anywhere in the port, so it is added to api.h between
  kbts_ShapeSetFontVariationVector and kbts_ShapeSetFontVariation (its
  CONTEXT:VARIATIONS position in the original) — the definitions in
  context_font.cpp see it through api.h. The block carries no static data tables;
  the five D4 markers travel with the block's arena allocations —
  kbts__ShapePushFont (new context-font blocks via the FontArena),
  kbts__InitializeContextFont (the variation vector via the FontArena),
  kbts_ShapePushFontFromFile2 (the kbts_font via the FontArena),
  kbts_ShapePushFontFromMemory2 (the kbts_font via the FontArena and the
  scratch/output blob buffers via the Scratch/Font arenas) and
  kbts__InternContextFontInfo (the interned record and the variation vector via the
  ScratchArena); every arena's allocator defaults to kbts__DefaultAllocator, already
  marked at kbts_PlaceShapeContext2 in engine/shape_context.cpp. The .cpp takes the
  aggregate prerequisites in ../ form: definitions.h, api.h (the public declarations
  the definitions see, plus kbts_GetVariationInfo, kbts_GetVariationAxisInfo,
  kbts_FontFromFile, kbts_LoadFont, kbts_PlaceBlob), core/macros.h (KBTS__FOR,
  KBTS__ZERO_TYPE, KBTS_ASSERT), engine/pipeline.h (kept for core/types.h's
  transitive feature-set/op-list symbols — the utf.cpp case), core/types.h (the
  context-font/block/header, context-font-info and interned-context-font-info types,
  KBTS__CONTEXT_FONTS_PER_BLOCK, KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY and the
  kbts_shape_context struct), font/ttf_tables.h, font/ttf_unpack.h and
  font/ttf_byteswap.h (pulled in for font/ttf_byteswap_tables.h's declarations —
  kbts__ByteSwapValueRecord references kbts__unpacked_value_record and the rest
  reference the byteswap context and the GSUB/GPOS records — the ttf_classdef.cpp
  case), font/ttf_byteswap_tables.h (KBTS__DLLIST_INSERT_BEFORE /
  KBTS__DLLIST_REMOVE), core/allocator.h (kbts__BeginLifetime, kbts__EndLifetime,
  kbts__PushType, kbts__PushArray, kbts__PushSize, kbts__ArenaAllocator),
  core/hash.h (the murmur helpers) and engine/context_font.h; ucd/tables.h,
  segment/classification.h, font/ttf_access.h, font/ttf_classdef.h,
  engine/lookup_filter.h, font/ttf_byteswap_subtables.h, font/blob.h,
  engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
  engine/glyph_list.h, engine/glyph_storage.h, engine/shape_scratchpad.h,
  engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
  engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
  engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h,
  engine/op_reader.h, engine/shape_config.h, engine/shape_context.h and
  engine/variation.h are not needed (the declarations and bodies reference no
  UCD/classification/accessor/classdef/lookup-filter/subtable/blob/script-shaper/
  glyph-lookup/iteration/glyph-list/glyph-storage/scratchpad/bucketed/storage-ops/
  sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/
  shape-config/shape-context/variation symbols — the script_shaper.cpp precedent;
  kbts_GetVariationInfo/kbts_GetVariationAxisInfo are public and reached through
  api.h). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the
  drift driver). The contract doc (engine/context_font.md) records the
   declarations-only change and the api.h addition (api.md's Context API bullet gains
   the ShapeSetFontVariations query). Verified: both targets compile (context_font.cpp
   reports one C4100 'ContextFontHandle_' unreferenced-parameter — pre-existing noise
   in the original's FromMemory2 pair, now attributed to the new .cpp, the
   glyph_list.cpp precedent), the aggregate still compiles, the thirteen bodies were
   diffed verbatim against the unmodified reference (372 lines across the scattered
   reference regions Ln 26742-27425 and Ln 28066-28144; the only differences are the
   five de-staticisings, the eight KBTS_EXPORT removals, the five added D4 markers
   and the three pre-existing Step B substitutions — KBTS_MEMSET->std::memset x2 and
   KBTS_MEMCPY->std::memcpy x1 — carried from the ported header), and all 20 goldens
   match (reference and ported, read-only).
- engine/glyph_storage_lifecycle.h -> engine/glyph_storage_lifecycle.cpp: the 9
  glyph-storage lifecycle/iteration functions (kbts__EnsureGlyphStorageInitialized
  static; kbts_InitializeGlyphStorage, kbts_InitializeGlyphStorageFixedMemory,
  kbts_ActiveGlyphIterator, kbts_ClearActiveGlyphs, kbts_FreeAllGlyphs,
  kbts_PushGlyph, kbts_GlyphIteratorIsValid and kbts_GlyphIteratorNext) left the
  header as external-linkage definitions in engine/glyph_storage_lifecycle.cpp
  (de-staticised: the `static` marker on kbts__EnsureGlyphStorageInitialized drops
  off). The eight are public (declared in api.h:124-128, 131 and 153-154), so per the
  declaration-ownership rule their declarations live in api.h and are not repeated
  here; the header declares only kbts__EnsureGlyphStorageInitialized and keeps
  nothing else — no typedefs, no macros, no data. The block carries no static data
  tables and no allocation sites: glyph insertion routes through
  kbts__InsertGlyphBefore (its allocation already marked in
  engine/glyph_storage_ops.cpp), the arena wiring points at a caller-supplied
  allocator or fixed memory, and kbts_FreeAllGlyphs frees rather than allocates.
  The in-body notes (the "Free all previous glyphs." splice comment and the two
  UserId comments in kbts_PushGlyph) travel verbatim with their definitions. The
  .cpp takes the aggregate prerequisites in ../ form: definitions.h (kbts_glyph,
  kbts_glyph_storage, kbts_glyph_iterator, kbts_font, kbts_allocator_function, the
  kbts_glyph_config and kbts_shape_scratchpad forward typedefs), api.h (the eight
  public declarations the definitions see, plus kbts_CodepointToGlyph),
  core/macros.h (KBTS__ZERO), engine/pipeline.h (kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case; also kbts__feature_id for
  engine/lookup_filter.h's declarations), core/types.h (kbts__arena_block and
  kbts__arena_lifetime, which core/allocator.h's declarations reference, and the
  full kbts_glyph_config), font/ttf_tables.h, font/ttf_unpack.h,
  font/ttf_byteswap.h and font/ttf_byteswap_tables.h (the KBTS__DLLIST_SENTINEL_INIT
  macro the bodies use; the byteswap_tables declarations pull in ttf_tables,
  ttf_unpack and ttf_byteswap transitively — the ttf_classdef.cpp case),
  engine/lookup_filter.h (kbts__GlyphIsValid; its declarations reference
  kbts__unpacked_lookup from font/ttf_unpack.h and kbts__feature_id from
  engine/pipeline.h), core/allocator.h (kbts__InitializeFixedMemoryArena,
  kbts__FreeArena), engine/glyph_storage_ops.h (kbts__InsertGlyphBefore) and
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
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (engine/glyph_storage_lifecycle.md) records the
  declarations-only change and corrects the type attribution (the glyph-storage/
  glyph/glyph-iterator/font/allocator types live in definitions.h, not
  core/types.h; kbts_CodepointToGlyph is declared in api.h and defined in
  font/glyph_lookup.cpp). Verified: both targets compile
  (glyph_storage_lifecycle.cpp is clean in both; no new warnings), the aggregate
  still compiles, the bodies were diffed verbatim against the unmodified reference
  (133 lines across the scattered reference regions Ln 27427-27537 and Ln
  29708-29728; the only differences are the de-staticising, the eight
  KBTS_EXPORT removals and the two pre-existing KBTS_MEMSET->std::memset Step B
  substitutions — all intended or pre-existing), and all 20 goldens match.
- engine/glyph_config.h -> engine/glyph_config.cpp: the 6 glyph-config functions
  (kbts__GlyphConfigHash and kbts__PlaceGlyphConfig static; kbts_SizeOfGlyphConfig,
  kbts_PlaceGlyphConfig, kbts_CreateGlyphConfig and kbts_DestroyGlyphConfig) left
  the header as external-linkage definitions in engine/glyph_config.cpp
  (de-staticised: the two `static` markers drop off). The four are public
  (declared in api.h:135-138), so per the declaration-ownership rule their
  declarations live in api.h and are not repeated here; the header declares only
  the two internal helpers and keeps nothing else — no typedefs, no macros, no
  data. The block carries no static data tables; the D4 marker travels with
  kbts_CreateGlyphConfig's kbts__DefaultAllocator fallback (the block's one
  allocation site, where a glyph config created without a caller-supplied
  allocator is allocated through the default allocator). The in-body notes (the
  "Note that different override orders will result in different hashes." comment,
  the "@Duplication" marker, the commented-out "@Robustness: Why did we check for
  unregistered features here?" block and the "Pad to alignment to accept any
  memory address." comment) travel verbatim with their definitions. The .cpp takes
  the aggregate prerequisites in ../ form: definitions.h (the feature-tag/glyph-flag/
  blob-table-id/shaping-table constants, kbts_feature_override, kbts_uid, the
  glyph/glyph-config/glyph-storage/font/allocator types and the
  kbts_shape_scratchpad forward typedef), api.h (the four public declarations the
  definitions see), core/macros.h (KBTS__FOR, KBTS__ZERO), engine/pipeline.h (the
  kbts__feature_set type and kbts__FeatureTagToId; kept for core/types.h's
  transitive feature-set symbols — the utf.cpp case), core/types.h (the full
  kbts_glyph_config and kbts_shape_config structs, kbts__enabled_lookup,
  KBTS_MAX_SIMULTANEOUS_FEATURES, kbts__AddFeature,
  kbts__shape_config_SequentialLookups and kbts__sequential_lookup, and
  kbts__arena_block/kbts__arena_lifetime which core/allocator.h's declarations
  reference), font/ttf_tables.h (kbts__gsub_gpos, kbts__lookup_list and the record
  types the font/ttf_access.h declarations reference), font/ttf_unpack.h (the
  pointer typedefs font/ttf_access.h's declarations reference —
  kbts__feature_pointer/kbts__script_pointer/kbts__langsys_pointer/
  kbts__cmap_subtable_pointer — the ttf_classdef.cpp case), font/ttf_access.h
  (kbts__GetLookupList), engine/lookup_filter.h
  (kbts__IdSequentialLookupMatrixIndex, kbts__matrix_index; its declarations
  reference kbts__unpacked_lookup from font/ttf_unpack.h and kbts__feature_id from
  engine/pipeline.h), font/blob.h (kbts__BlobTableDataType), engine/iteration.h
  (kbts__IterateFeatures, kbts__NextFeature, kbts__IterateLookups, kbts__NextLookup
  and the iterate typedefs; its declarations reference kbts__feature_set from
  engine/pipeline.h and the font/ttf_tables.h record types), engine/glyph_storage.h
  (the bump allocator and the sequential-lookup counts), core/allocator.h
  (kbts__DefaultAllocator, kbts__AllocatorAllocate, kbts__AllocatorFree),
  core/hash.h (kbts__murmur_state and the murmur helpers) and
  engine/glyph_config.h; ucd/tables.h, segment/classification.h,
  font/ttf_byteswap.h, font/ttf_byteswap_tables.h (the block uses no DLLIST
  macros), font/ttf_classdef.h, font/ttf_byteswap_subtables.h,
  engine/script_shaper.h, font/glyph_lookup.h, engine/glyph_list.h,
  engine/shape_scratchpad.h, engine/bucketed_glyphs.h, engine/glyph_storage_ops.h,
  engine/sequence_lookup.h, engine/gpos_adjust.h, engine/shaper_support.h,
  engine/gsub_substitution.h, engine/driver_support.h, engine/shaping_ops.h,
  engine/cluster.h, engine/op_reader.h, engine/shape_config.h,
  engine/shape_context.h, engine/variation.h, engine/context_font.h and
  engine/glyph_storage_lifecycle.h are not needed (the declarations and bodies
  reference no UCD/classification/byteswap/classdef/subtable/script-shaper/
  glyph-lookup/glyph-list/scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/
  shaper-support/gsub/driver/shaping-ops/cluster/op-reader/shape-config/
  shape-context/variation/context-font/glyph-storage-lifecycle symbols — the
  script_shaper.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
  by the library and the drift driver). The contract doc (engine/glyph_config.md)
  records the declarations-only change and the moved D4 marker. Verified: both
  targets compile (glyph_config.cpp is clean in both; no new warnings), the
  aggregate still compiles, the bodies were diffed verbatim against the unmodified
  reference (245 lines, Ln 27539-27783; the only differences are the two
  de-staticisings, the four KBTS_EXPORT removals, the added D4 marker and the
  pre-existing Step B substitutions — KBTS_MEMSET->std::memset x3,
  KBTS_MEMCPY->std::memcpy x1 and KBTS_ALIGNOF->std::alignment_of x3), and all 20
  goldens match.
- engine/shape_api.h -> engine/shape_api.cpp: the 2 public shaping entry points
  (kbts_ShapeError, kbts_ShapeBegin) left the header as external-linkage
  definitions in engine/shape_api.cpp. Both are public (declared in api.h:55 and
  api.h:66), so per the declaration-ownership rule their declarations live in api.h
  and are not repeated here; the header therefore declares nothing and keeps an
  empty namespace block — the fourth subsystem header to end up with no declarations
  (font/glyph_lookup.h, engine/shape_scratchpad.h and engine/shape_context.h were the
  first three). The block carries no static data tables and no allocation sites:
  kbts_ShapeBegin clears the scratch arena and resets context state in place, and the
  glyph clearing routes through kbts_ClearActiveGlyphs (whose allocation is already
  marked in engine/glyph_storage_lifecycle.cpp). The in-body note ("Scratch features
  persist across frames. Don't reset ScratchFeatureOverrideCount.") travels verbatim
  with kbts_ShapeBegin's definition. The .cpp takes the aggregate prerequisites in
  ../ form: definitions.h (the kbts types, kbts_shape_error and
  KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL), api.h (the two public declarations the
  definitions see, plus kbts_ClearActiveGlyphs at api.h:127 and kbts_BreakBegin at
  api.h:166), core/macros.h (KBTS__FOR), engine/pipeline.h (kept for core/types.h's
  transitive feature-set / op-list / op-kind symbols — the utf.cpp case), core/types.h
  (the full kbts_shape_context, the context-font block header/type,
  KBTS__CONTEXT_FONTS_PER_BLOCK and KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY) and
  core/allocator.h (kbts__ClearArena), plus engine/shape_api.h; ucd/tables.h,
  segment/classification.h, every font/ header and the engine/ headers between
  pipeline.h and shape_api.h (shape_scratchpad, bucketed_glyphs, glyph_storage_ops,
  sequence_lookup, gpos_adjust, shaper_support, gsub_substitution, driver_support,
  shaping_ops, cluster, op_reader, shape_config, shape_context, variation,
  context_font, glyph_storage_lifecycle, glyph_config) are not needed (the
  declarations and bodies reference no UCD/classification/font/glyph-storage/bucketed/
  sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/
  shape-config/shape-context/variation/context-font/glyph-storage-lifecycle/glyph-config
  symbols — the script_shaper.cpp precedent). The two helpers it calls that are not
  defined in this block — kbts_ClearActiveGlyphs (defined in
  engine/glyph_storage_lifecycle.cpp) and kbts_BreakBegin (defined in
  segment/break_entry.h) — are public and reached through api.h, so neither
  segment/break_entry.h nor engine/glyph_storage_lifecycle.h is included; both sit
  after shape_api.h in the aggregate order. This corrects the contract doc's earlier
  attribution of kbts_ClearActiveGlyphs to engine/glyph_storage.h and
  kbts_BreakBegin/KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL to segment/break_engine.h.
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (engine/shape_api.md) records the declarations-only
  change and the corrected attributions. Verified: both targets compile (shape_api.cpp
  is clean in both; no new warnings), the aggregate still compiles, the bodies were
  diffed verbatim against the unmodified reference (region Ln 27785-27831; the only
  difference is the two KBTS_EXPORT removals, pre-existing from Step B), and all 20
  goldens match (reference and ported, read-only).
- engine/input_codepoints.h -> engine/input_codepoints.cpp: the 12 input-codepoint
  functions (kbts__InputCodepointIndex, kbts__InputCodepoint,
  kbts__InputCodepointIterator, kbts_ShapeCurrentCodepointsIterator,
  kbts__NextInputCodepoint, kbts_ShapeCodepointIteratorIsValid,
  kbts__PublicShapeCodepointFromInternal, kbts__PublicShapeCodepointFromInternal2,
  kbts_ShapeCodepointIteratorNext, kbts_ShapeCodepointIteratorNext2,
  kbts_ShapeGetShapeCodepoint and kbts_ShapeGetShapeCodepoint2) left the header as
  external-linkage definitions in engine/input_codepoints.cpp (de-staticised: the six
  `static` markers drop off). The six internal helpers are declared plainly in the
  header, which keeps the kbts__input_codepoint_index typedef; the six public
  functions are declared in api.h (api.h:71-76), so per the declaration-ownership
  rule their declarations are not repeated here and the definitions see them through
  api.h. The block carries no static data tables; the D4 marker travels with
  kbts__InputCodepoint's kbts__PushArray call (the block's one allocation site, where
  new input-codepoint blocks are allocated through the context's PermanentArena, whose
  allocator defaults to kbts__DefaultAllocator — already marked at
  kbts_PlaceShapeContext2 in engine/shape_context.cpp). The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h, api.h (the six public declarations the
  definitions see), core/macros.h (KBTS__ZERO and kbts__MsbPositionOrZero32),
  engine/pipeline.h (kept for core/types.h's transitive feature-set / op-kind symbols —
  the utf.cpp case), core/types.h (the kbts__shape_codepoint and
  kbts__interned_context_font_info types, the full kbts_shape_context with its
  InputBlocks array and KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB), core/allocator.h
  (kbts__PushArray) and engine/input_codepoints.h; ucd/tables.h,
  segment/classification.h, every font/ header and the engine/ headers between
  pipeline.h and input_codepoints.h (lookup_filter, script_shaper, glyph_lookup,
  iteration, glyph_list, glyph_storage, shape_scratchpad, bucketed_glyphs,
  glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support, gsub_substitution,
  driver_support, shaping_ops, cluster, op_reader, hash, shape_config, shape_context,
  variation, context_font, glyph_storage_lifecycle, glyph_config and shape_api) are
  not needed (the declarations and bodies reference no UCD/classification/font/
  glyph-storage/bucketed/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/
  cluster/op-reader/hash/shape-config/shape-context/variation/context-font/
  glyph-storage-lifecycle/glyph-config/shape-api symbols — the script_shaper.cpp
  precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and
  the drift driver). The contract doc (engine/input_codepoints.md) records the
  declarations-only change and the moved D4 marker. Verified: both targets compile
  (input_codepoints.cpp is clean in both; no new warnings), the aggregate still
  compiles, the bodies were diffed verbatim against the unmodified reference (region
  Ln 27840-28064; the only differences are the six de-staticisings, the six
  KBTS_EXPORT removals and the two KBTS_MEMSET->std::memset Step B substitutions —
   all intended or pre-existing — plus the added D4 marker), and all 20 goldens match
   (reference and ported, read-only).
- engine/segmentation.h -> engine/segmentation.cpp: the 5 segmentation functions
  (kbts__UpdateBreaks static; kbts_ShapeBeginManualRuns, kbts_ShapeNextManualRun,
  kbts_ShapeEndManualRuns and kbts_ShapeManualBreak) left the header as
  external-linkage definitions in engine/segmentation.cpp (de-staticised: the
  `static` marker on kbts__UpdateBreaks drops off). The four public functions are
  declared in api.h (api.h:67-70), so per the declaration-ownership rule their
  declarations are not repeated here; the header declares only kbts__UpdateBreaks
  plainly and keeps nothing else — no typedefs, no macros, no data. The block
  carries no static data tables and no allocation sites: kbts__UpdateBreaks routes
  through kbts__InputCodepoint (its allocation already marked in
  engine/input_codepoints.cpp) and kbts__InternContextFontInfo (its allocation
  already marked in engine/context_font.cpp), and the manual-run functions only
  mutate context flags. The in-body notes (the "Strictly speaking, we do not need
  all of the flags..." comment, "Try fonts, potentially break run.", "If we don't
  match any font, at least use the first one." and the two-case LastGraphemeBreak
  comment) travel verbatim with their definitions. The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h (kbts_break, the KBTS_BREAK_FLAG_*
  flags, KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
  KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP, kbts_shape_context_flags,
  kbts_shape_codepoint_iterator, kbts_font_coverage_test and the kbts_u32/kbts_un
  type macros), api.h (the public declarations the definitions see: kbts_Break,
  kbts_BreakEnd, kbts_BreakBegin and kbts_FontCoverageTest*), core/macros.h
  (KBTS__FOR), engine/pipeline.h (kept for core/types.h's transitive feature-set
  symbols — the utf.cpp case), core/types.h (the full kbts_shape_context with its
  FontBlockSentinel/PublicFlags/LastGraphemeBreak/LastLineBreakIndex/
  BreakStartIndex/ManualRunDirection/ManualRunScript members, the context-font
  block/header/info types, KBTS__CONTEXT_FONTS_PER_BLOCK, the
  KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION/START_OF_MANUAL_RUN/
  USE_MANUAL_BREAK_INFO flags and kbts__shape_codepoint), engine/context_font.h
  (kbts__InternContextFontInfo), engine/input_codepoints.h (kbts__InputCodepoint,
  kbts__InputCodepointIterator, kbts__NextInputCodepoint) and
  engine/segmentation.h; ucd/tables.h, segment/classification.h, every font/
  header and the engine/ headers between pipeline.h and segmentation.h
  (lookup_filter, script_shaper, glyph_lookup, iteration, glyph_list,
  glyph_storage, shape_scratchpad, bucketed_glyphs, glyph_storage_ops,
  sequence_lookup, gpos_adjust, shaper_support, gsub_substitution, driver_support,
  shaping_ops, cluster, op_reader, shape_config, shape_context, variation,
  glyph_storage_lifecycle, glyph_config and shape_api), core/allocator.h and
  core/hash.h are not needed (the declarations and bodies reference no
  UCD/classification/font/glyph-storage/bucketed/sequence-lookup/GPOS/
  shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/
  shape-context/variation/glyph-storage-lifecycle/glyph-config/shape-api
  symbols — the script_shaper.cpp precedent). kbts_Break/kbts_BreakEnd (defined
  in segment/break_engine.h) and kbts_BreakBegin (defined in
  segment/break_entry.h) are public and both headers sit after segmentation.h in
  the aggregate order, so neither is included; they are reached through api.h
  (the shape_api.cpp case for kbts_BreakBegin). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/segmentation.md) records the declarations-only change.
  Verified: both targets compile (segmentation.cpp is clean in both; no new
  warnings), the aggregate still compiles, the bodies were diffed verbatim against
   the unmodified reference (region Ln 28146-28295; the only differences are the
   de-staticising and the four KBTS_EXPORT removals — there are no Step B
   substitutions in these bodies), and all 20 goldens match (reference and ported,
   read-only).
- engine/shape_input.h -> engine/shape_input.cpp: the 9 shape-input functions
  (kbts_ShapeCodepointWithUserId, kbts__ShapeCodepoint static, kbts_ShapeCodepoint,
  kbts_ShapeUtf32WithUserId, kbts_ShapeUtf32, kbts_ShapeUtf8WithUserId,
  kbts_ShapeUtf8, kbts_ShapePushFeature and kbts_ShapePopFeature) left the header
  as external-linkage definitions in engine/shape_input.cpp (de-staticised: the
  `static` marker on kbts__ShapeCodepoint drops off). The eight are public
  (declared in api.h:58-65), so per the declaration-ownership rule their
  declarations are not repeated here; the header declares only
  kbts__ShapeCodepoint plainly and keeps nothing else — no typedefs, no macros, no
  data. The block carries no static data tables; the two D4 markers travel with the
  block's two kbts__PushArray calls in kbts_ShapeCodepointWithUserId — the hoisted
  feature overrides and the hoisted global variations, both pushed via the context's
  ScratchArena, one of the five arenas wired at kbts_PlaceShapeContext2 in
  engine/shape_context.cpp, so its allocator defaults to kbts__DefaultAllocator.
  The in-body notes (the "@Robustness: There is probably a saner way of doing
  this." manual-break comment and the "Check for breaks." comment) travel verbatim
  with their definitions. The .cpp takes the aggregate prerequisites in ../ form:
  definitions.h (kbts_user_id_generation_mode and the KBTS_USER_ID_GENERATION_MODE_*
  modes, kbts_feature_override, kbts_variation, kbts_decode, the KBTS_BREAK_FLAG_*
  flags and KBTS_SHAPE_ERROR_OUT_OF_MEMORY), api.h (the eight public declarations
  the definitions see, plus kbts_DecodeUtf8 and kbts_BreakAddCodepoint),
  core/macros.h (KBTS__FOR, KBTS__ZERO, KBTS__ARRAY_LENGTH), engine/pipeline.h
  (kept for core/types.h's transitive feature-set symbols — the utf.cpp case),
  core/types.h (the full kbts_shape_context with its
  ScratchFeatureOverrides/ScratchGlobalVariations/CurrentFeatureOverrides/
  CurrentGlobalVariations/LastLineBreakIndex/ManualRunDirection/ManualRunScript/
  NextUserId/InputCodepointCount/LastGraphemeBreak/BreakState members,
  KBTS__MAX_VARIATION_AXIS_COUNT, KBTS_MAX_SIMULTANEOUS_FEATURES, the
  KBTS__CONTEXT_FLAG_* flags and the internal kbts__shape_codepoint type),
  core/allocator.h (kbts__PushArray), engine/input_codepoints.h (kbts__InputCodepoint),
  engine/segmentation.h (kbts__UpdateBreaks) and engine/shape_input.h;
  ucd/tables.h, segment/classification.h, every font/ header and the engine/ headers
  between pipeline.h and shape_input.h (lookup_filter, script_shaper, glyph_lookup,
  iteration, glyph_list, glyph_storage, shape_scratchpad, bucketed_glyphs,
  glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support, gsub_substitution,
  driver_support, shaping_ops, cluster, op_reader, shape_config, shape_context,
  variation, context_font, glyph_storage_lifecycle, glyph_config and shape_api) and
  core/hash.h are not needed (the declarations and bodies reference no
  UCD/classification/font/glyph-storage/bucketed/sequence-lookup/GPOS/shaper-support/
  gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/shape-context/
  variation/context-font/glyph-storage-lifecycle/glyph-config/shape-api symbols —
  the script_shaper.cpp precedent). kbts_BreakAddCodepoint (defined in
  segment/break_engine.h) and kbts_DecodeUtf8 (defined in codec/utf.cpp) are public
  and reached through api.h; both headers sit after shape_input.h in the aggregate
  order, so neither is included (the shape_api.cpp case for kbts_BreakBegin). Added
  to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/shape_input.md) records the declarations-only change and
  the moved D4 markers. Verified: both targets compile (shape_input.cpp is clean in
  both; no new warnings), the aggregate still compiles, the bodies were diffed
  verbatim against the unmodified reference (region Ln 28297-28601, 305 lines; the
  only differences are the de-staticising of kbts__ShapeCodepoint, the two added D4
  markers, the eight KBTS_EXPORT removals and the two KBTS_MEMCPY->std::memcpy Step
  B substitutions — all intended or pre-existing — plus three pre-existing
  trailing-whitespace normalisations carried from the ported header), and all 20
  goldens match (reference and ported, read-only).
- engine/shape_direct.h -> engine/shape_direct.cpp: the 4 shaping-driver functions
  (kbts__ShapeDirect static, kbts_DestroyShapeScratchpad, kbts_ShapeDirect2 and
  kbts_ShapeDirect) left the header as external-linkage definitions in
  engine/shape_direct.cpp (de-staticised: the `static` marker on kbts__ShapeDirect
  drops off). The three are public (declared in api.h:88-89 and api.h:147), so per
  the declaration-ownership rule their declarations are not repeated here; the
  header declares only kbts__ShapeDirect plainly and keeps nothing else — no
  typedefs, no macros, no data. The block carries no allocation sites: it frees the
  start-of-allocation bucketed-glyph blocks and the scratchpad itself through the
  scratchpad's allocator (kbts__AllocatorFree), whose allocator defaults to
  kbts__DefaultAllocator — already marked at kbts_PlaceShapeContext2 in
  engine/shape_context.cpp — so no new D4 marker. The .cpp takes the aggregate
  prerequisites in ../ form: definitions.h, api.h, core/macros.h,
  engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
  utf.cpp case), segment/classification.h (pulled in transitively by engine/cluster.h's
  kbts__attach_state, which carries a kbts_indic_syllabic_class member — the
  ttf_classdef.cpp case), core/types.h, font/ttf_tables.h, font/ttf_unpack.h,
  font/ttf_byteswap.h and font/ttf_byteswap_tables.h (the KBTS__DLLIST_SENTINEL_INIT /
  KBTS__DLLIST_REMOVE / KBTS__DLLIST_INSERT_BEFORE macros the teardown uses; the
  byteswap_tables declarations pull in the byteswap context and the unpacked value
  record transitively — the ttf_classdef.cpp case), engine/lookup_filter.h
  (kbts__GlyphIsValid; its declarations reference kbts__unpacked_lookup from
  font/ttf_unpack.h and kbts__feature_id from engine/pipeline.h), engine/glyph_list.h
  (KBTS__FOR_GLYPH, kbts__UnbucketGlyph), engine/glyph_storage.h
  (kbts__SequentialLookupCount), core/allocator.h (kbts__AllocatorFree),
  engine/bucketed_glyphs.h (kbts__BucketGlyph), engine/driver_support.h
  (kbts__PushGlyphList, kbts__PopGlyphList, kbts__FreeGlyphBucket),
  engine/shaping_ops.h (kbts__ExecuteOp), engine/cluster.h (kbts__BeginCluster,
  kbts__EndCluster), engine/op_reader.h (kbts__ReadOp),
  engine/glyph_storage_lifecycle.h (kbts__EnsureGlyphStorageInitialized) and
  engine/shape_direct.h; ucd/tables.h, font/ttf_access.h, font/ttf_classdef.h,
  font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
  font/glyph_lookup.h, engine/iteration.h, engine/shape_scratchpad.h,
  engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
  engine/shaper_support.h, engine/gsub_substitution.h, core/hash.h,
  engine/shape_config.h, engine/shape_context.h, engine/variation.h,
  engine/context_font.h, engine/glyph_config.h, engine/shape_api.h,
  engine/input_codepoints.h, engine/segmentation.h and engine/shape_input.h are not
  needed (the declarations and bodies reference no UCD/accessor/classdef/subtable/
  blob/script-shaper/glyph-lookup/iteration/scratchpad/storage-ops/sequence-lookup/
  GPOS/shaper-support/gsub/hash/shape-config/shape-context/variation/context-font/
  glyph-config/shape-api/input-codepoints/segmentation/shape-input symbols — the
  script_shaper.cpp precedent). kbts_ActiveGlyphIterator is public and reached
  through api.h. This corrects the contract doc's earlier attributions:
  kbts__PushGlyphList/kbts__PopGlyphList/kbts__FreeGlyphBucket live in
  engine/driver_support.h (not engine/glyph_list.h — the driver_support.cpp
  conversion moved them), kbts_ActiveGlyphIterator is public via api.h (not
  engine/glyph_storage_lifecycle.h), and the DLLIST macros live in
  font/ttf_byteswap_tables.h. Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by
  the library and the drift driver). The contract doc (engine/shape_direct.md)
  records the declarations-only change and the corrected attributions. Verified:
  both targets compile (shape_direct.cpp is clean in both; no new warnings), the
  aggregate still compiles, the bodies were diffed verbatim against the unmodified
  reference (region Ln 28603-28846, 244 lines; the only differences are the
  de-staticising of kbts__ShapeDirect, the three KBTS_EXPORT removals and the one
   KBTS_MEMSET->std::memset Step B substitution — all intended or pre-existing), and
   all 20 goldens match (reference and ported, read-only).
- engine/shape_run.h -> engine/shape_run.cpp: the 2 run/paragraph-boundary functions
   (kbts__BeginParagraph and kbts_ShapeEnd) left the header as external-linkage
   definitions in engine/shape_run.cpp (de-staticised: the `static` marker on
   kbts__BeginParagraph drops off). kbts_ShapeEnd is public (declared in api.h:56),
   so per the declaration-ownership rule its declaration is not repeated here; the
   header declares only the one internal helper kbts__BeginParagraph plainly and
   keeps nothing else — no typedefs, no macros, no data. The block carries no static
   data tables and no allocation sites: kbts_ShapeEnd routes through
   kbts__InputCodepoint with AllocateIfNeeded=1 (its allocation already marked at
   kbts__InputCodepoint in engine/input_codepoints.cpp — the segmentation.cpp case),
   and kbts__BeginParagraph only mutates context state and interns font info (whose
   allocation is already marked at kbts__InternContextFontInfo in
   engine/context_font.cpp). The in-body comment ("We check the break flags of the
   one-past-last codepoint, so reset it here.") travels verbatim with kbts_ShapeEnd's
   definition. Both signatures are single-line, so no continuation re-alignment is
   needed. The .cpp takes the aggregate prerequisites in ../ form: definitions.h
   (KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP and the kbts types), api.h
   (the public kbts_ShapeEnd declaration the definition sees, plus kbts_BreakEnd at
   api.h:168), core/macros.h (KBTS__BUCKETED_GLYPHS_PER_BLOCK — pulled in
   transitively by core/types.h's kbts__bucketed_glyph_block, the glyph_storage.cpp
   case), engine/pipeline.h (kept for core/types.h's transitive feature-set / op-kind
   / op-list / feature-id symbols — the utf.cpp case), core/types.h (the
   kbts_shape_context struct with its FontCount/FontBlockSentinel/Flags/RunFontInfo/
   RunScript/RunParagraphDirection/RunDirection/InputCodepointCount/BreakState/
   RunCodepointIterator/DoneShapingRuns/Error members, the context-font types
   kbts__context_font/kbts__context_font_block/kbts__context_font_info, the internal
   kbts__shape_codepoint type and KBTS__CONTEXT_FONTS_PER_BLOCK),
   engine/context_font.h (kbts__InternContextFontInfo), engine/input_codepoints.h
   (kbts__InputCodepoint), engine/segmentation.h (kbts__UpdateBreaks) and
   engine/shape_run.h; ucd/tables.h, segment/classification.h, every font/ header and
   the engine/ headers between pipeline.h and shape_run.h (lookup_filter,
   script_shaper, glyph_lookup, iteration, glyph_list, glyph_storage, shape_scratchpad,
   bucketed_glyphs, glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support,
   gsub_substitution, driver_support, shaping_ops, cluster, op_reader, shape_config,
   shape_context, variation, glyph_storage_lifecycle, glyph_config and shape_api) and
   core/allocator.h and core/hash.h are not needed (the declarations and bodies
   reference no UCD/classification/font/glyph-storage/bucketed/sequence-lookup/GPOS/
   shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/
   shape-context/variation/glyph-storage-lifecycle/glyph-config/shape-api/allocator
   symbols — the script_shaper.cpp precedent). Added to
   QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
   The contract doc (engine/shape_run.md) records the declarations-only change and
   corrects the attributions (the context-font types live in core/types.h, not
   engine/context_font.h; KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP lives
   in definitions.h; the run driver lives in engine/run_driver.h, not appended here).
   Verified: both targets compile (shape_run.cpp is clean in both; no new warnings),
   the aggregate still compiles, the bodies were diffed verbatim against the
   unmodified reference (region Ln 28848-28897, 50 lines; the only differences are
    the de-staticising of kbts__BeginParagraph, the KBTS_EXPORT removal on
    kbts_ShapeEnd and the KBTS_MEMSET->std::memset Step B substitution — all intended
    or pre-existing), and all 20 goldens match (reference and ported, read-only).
- engine/shape_variation.h -> engine/shape_variation.cpp: the 4 public variation API
   functions (kbts_ShapeSetFontVariationVector, kbts_ShapeSetFontVariation,
   kbts_ShapePushGlobalVariation and kbts_ShapePopGlobalVariation) left the header as
   external-linkage definitions in engine/shape_variation.cpp (no de-staticising: all
   four were already plain in the port, KBTS_EXPORT gone in Step B). All four are
   public (declared in api.h:77, 79, 80 and 81), so per the declaration-ownership
   rule their declarations live in api.h and are not repeated here; the header
   therefore declares nothing and keeps an empty namespace block — the fifth
   subsystem header to end up with no declarations (font/glyph_lookup.h,
   engine/shape_scratchpad.h, engine/shape_context.h and engine/shape_api.h were the
   first four). The block carries no static data tables and no allocation sites: the
   four functions only mutate context state (the font's variation vector and dirty
   flags, the scratch global-variations array), and the global-variation push/pop
   write into the pre-sized ScratchGlobalVariations array bounded by
   KBTS__ARRAY_LENGTH. The in-body notes ("@Duplication with PushFeature." and
   "@Duplication with PopFeature.") travel verbatim with their definitions. All four
   signatures are single-line, so no continuation re-alignment is needed. The .cpp
   takes the aggregate prerequisites in ../ form: definitions.h (the kbts_variation
   type and the kbts types), api.h (the four public declarations the definitions see,
   plus kbts_ShapeSetFontVariations at api.h:78 and kbts_GetVariationInfo at
   api.h:103), core/macros.h (KBTS__ARRAY_LENGTH, KBTS__FOR, and
   KBTS__BUCKETED_GLYPHS_PER_BLOCK — pulled in transitively by core/types.h's
   kbts__bucketed_glyph_block, the glyph_storage.cpp case), engine/pipeline.h (kept
   for core/types.h's transitive feature-set / op-kind / op-list / feature-id symbols
   — the utf.cpp case), core/types.h (the kbts_shape_context struct with its
   ScratchGlobalVariations/ScratchGlobalVariationCount/Flags/Error members, the
   kbts__context_font type and the KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY /
   KBTS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY flags) and engine/context_font.h
   (kbts__GetContextFont), plus engine/shape_variation.h; ucd/tables.h,
   segment/classification.h, every font/ header and the engine/ headers between
   pipeline.h and shape_variation.h (lookup_filter, script_shaper, glyph_lookup,
   iteration, glyph_list, glyph_storage, shape_scratchpad, bucketed_glyphs,
   glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support, gsub_substitution,
   driver_support, shaping_ops, cluster, op_reader, shape_config, shape_context,
   variation, glyph_storage_lifecycle, glyph_config, shape_api, input_codepoints,
   segmentation, shape_run and shape_direct) and core/allocator.h and core/hash.h are
   not needed (the declarations and bodies reference no UCD/classification/font/
   glyph-storage/bucketed/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/
   cluster/op-reader/hash/shape-config/shape-context/glyph-storage-lifecycle/
   glyph-config/shape-api/input-codepoints/segmentation/shape-run/shape-direct/
   allocator symbols — the script_shaper.cpp precedent; kbts_ShapeSetFontVariations
   and kbts_GetVariationInfo are public and reached through api.h, so neither
   engine/context_font.h nor engine/variation.h is pulled in for them). Added to
   QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
   The contract doc (engine/shape_variation.md) records the declarations-only change
   and corrects the attributions (kbts_ShapeSetFontVariations and kbts_GetVariationInfo
   are public via api.h, not engine/context_font.h / engine/variation.h; the
   kbts_variation type lives in definitions.h, not core/types.h). Verified: both
   targets compile (shape_variation.cpp is clean in both; no new warnings), the
   aggregate still compiles, the bodies were diffed verbatim against the unmodified
   reference (region Ln 28899-28986, 88 lines; the only differences are the four
   KBTS_EXPORT removals, the KBTS_MEMCPY->std::memcpy Step B substitution and one
   pre-existing trailing-whitespace normalisation on the blank line before
   kbts_ShapePopGlobalVariation's return — all intended or pre-existing), and all 20
   goldens match (reference and ported, read-only).
- engine/config_cache.h -> engine/config_cache.cpp: the 5 config-cache functions
  (kbts__UidEquals static; kbts__FifoBinPush static; kbts__U32WrappingNewer
  qor_pp_forceinline; kbts__FindOrCreateShapeConfig static;
  kbts__FindOrCreateGlyphConfig static) left the header as external-linkage
  definitions in engine/config_cache.cpp (de-staticised: the four `static` markers
  drop off; de-inlined: the qor_pp_forceinline marker on kbts__U32WrappingNewer
  drops off); all five are internal (kbts__, none in api.h), so the header declares
  them plainly and keeps the kbts__fifo_bin_allocation typedef — no macros, no
  data. The block carries no static data tables; the eight D4 markers travel with
  the block's arena allocations — the existing-shape-config and
  existing-glyph-config blocks pushed via ConfigArena (kbts__PushType in
  kbts__FindOrCreateShapeConfig / kbts__FindOrCreateGlyphConfig), the large scratch
  configs and their compressed-config/scratch buffers via ScratchArena
  (kbts_CreateShapeConfig2 / kbts__PushSize in kbts__FindOrCreateShapeConfig), the
  config-cache and glyph-config cache bin bases via PermanentArena
  (kbts__PushSize in kbts__FindOrCreateShapeConfig / kbts__FindOrCreateGlyphConfig)
  and the huge-config creation and its compressed-config memory via
  PermanentArena's allocator (kbts_CreateShapeConfig2 / kbts__AllocatorAllocate in
  kbts__FindOrCreateShapeConfig); each of these arenas is one of the five wired at
  kbts_PlaceShapeContext2, so its allocator defaults to kbts__DefaultAllocator.
  The in-body notes (the "This assumes the bin is aligned at least to Alignment."
  comment, the two "We got overwritten. Invalidate." comments and the two "We are
  close to being invalidated. Copy ourselves to the front." comments) travel
  verbatim with their definitions. All five signatures are single-line, so no
  continuation re-alignment is needed. The .cpp takes the aggregate prerequisites
  in ../ form: definitions.h (the kbts types and KBTS_SHAPE_ERROR_OUT_OF_MEMORY),
  api.h (the eight public declarations the definitions see: kbts_PlaceShapeConfig2,
  kbts_SizeOfShapeConfig2, kbts_CreateShapeConfig2, kbts_CompressShapeConfig,
  kbts_CompressShapeConfigBufferSizes, kbts_DestroyShapeConfig,
  kbts_SizeOfGlyphConfig and kbts_PlaceGlyphConfig), core/macros.h (KBTS__FOR,
  KBTS__ZERO, KBTS__ROUND_UP_POW2, kbts__LsbPositionOrBitWidth32),
  engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
  utf.cpp case), core/types.h (the kbts_shape_context struct with its cache
  members, the existing-config/existing-glyph-config block/item and huge-config
  types, kbts__fifo_bin, the cache-size enum/macro and the two block-validity
  helpers), font/ttf_tables.h, font/ttf_unpack.h and font/ttf_byteswap.h (pulled
  in for font/ttf_byteswap_tables.h's declarations — the KBTS__DLLIST_INSERT_BEFORE
  macro and the byteswap context / unpacked value record, the ttf_classdef.cpp
  case), font/ttf_byteswap_tables.h (KBTS__DLLIST_INSERT_BEFORE), core/allocator.h
  (kbts__PushType, kbts__PushSize, kbts__BeginLifetime, kbts__EndLifetime,
  kbts__ArenaAllocator, kbts__AllocatorAllocate; its declarations reference
  kbts__arena_block/kbts__arena_lifetime from core/types.h) and
  engine/glyph_config.h (kbts__GlyphConfigHash), plus engine/config_cache.h;
  ucd/tables.h, segment/classification.h, font/ttf_access.h, font/ttf_classdef.h,
  engine/lookup_filter.h, font/ttf_byteswap_subtables.h, font/blob.h,
  engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
  engine/glyph_list.h, engine/glyph_storage.h, engine/shape_scratchpad.h,
  engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
  engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
  engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h,
  engine/op_reader.h, core/hash.h, engine/shape_config.h, engine/shape_context.h,
  engine/variation.h, engine/context_font.h, engine/glyph_storage_lifecycle.h,
  engine/shape_api.h, engine/input_codepoints.h, engine/segmentation.h,
  engine/shape_input.h, engine/shape_direct.h, engine/shape_run.h and
  engine/shape_variation.h are not needed (the declarations and bodies reference no
  UCD/classification/accessor/classdef/subtable/blob/script-shaper/glyph-lookup/
  iteration/glyph-list/glyph-storage/scratchpad/bucketed/storage-ops/
  sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/
  hash/shape-config/shape-context/variation/context-font/glyph-storage-lifecycle/
  shape-api/input-codepoints/segmentation/shape-input/shape-direct/shape-run/
  shape-variation symbols — the script_shaper.cpp precedent; the eight public
  functions are reached through api.h). Added to
  QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
  The contract doc (engine/config_cache.md) records the declarations-only change
  and corrects the attributions (the shape-config lifecycle/compression API is
  public via api.h, not engine/shape_config.h — that header now declares only the
  internal kbts__PlaceShapeConfig; KBTS__DLLIST_INSERT_BEFORE lives in
  font/ttf_byteswap_tables.h). Verified: both targets compile (config_cache.cpp is
  clean in both; no new warnings), the aggregate still compiles, the bodies were
  diffed verbatim against the unmodified reference (region Ln 28988-29472; 396
  content lines, zero differences, modulo the four de-staticisings, the
  de-inlining, the seven KBTS_ALIGNOF->std::alignment_of, two KBTS_MEMMOVE->
  std::memmove and two KBTS_MEMCPY->std::memcpy Step B substitutions already in
  the port, the eight added D4 markers and the two pre-existing
   trailing-whitespace normalisations at reference Ln 29109 and Ln 29150), and all
   20 goldens match (reference and ported, read-only).
- engine/run_driver.h -> engine/run_driver.cpp: the 3 run-driver functions
  (kbts__ShapeRun static; kbts_ShapeRun and kbts_ShapeRun2 public) left the header
  as external-linkage definitions in engine/run_driver.cpp (de-staticised: the
  `static` marker on kbts__ShapeRun drops off). kbts_ShapeRun is public (declared in
  api.h:57), so per the declaration-ownership rule its declaration is not repeated
  here; kbts_ShapeRun2 was KBTS_EXPORT in the original with no declaration anywhere
  in the port, so it is added to api.h:58 — the definitions in run_driver.cpp see
  both through api.h (the variation.cpp case). The header therefore declares only
  kbts__ShapeRun plainly and keeps nothing else — no typedefs, no macros, no data.
  The block carries no static data tables; the two D4 markers travel with the
  block's scratch-arena allocations — the scratchpad memory pushed via kbts__PushSize
  and the normalized variation vector pushed via kbts__PushArray, both from
  Context->ScratchArena, one of the five arenas wired at kbts_PlaceShapeContext2, so
  its allocator defaults to kbts__DefaultAllocator — already marked in
  engine/shape_context.cpp. The in-body notes ("Resolve neutral directions.", the
  whitespace-merge comment, the rewind/peek comment, "Initialize and keep matching.",
  "Initialize the shape_config now, before pushing glyphs.", the no-script
  exceptional-case comment, the "@Memory: Store this alongside the shape_config!"
  marker and the "Signal the terminating line break with a 0-sized run." comment)
  travel verbatim with their definitions. All three signatures are single-line, so
  no continuation re-alignment is needed. The .cpp takes the aggregate prerequisites
  in ../ form: definitions.h (the kbts_run/kbts_run2 types, the
  script/direction/break-flag/shaper enums and KBTS_SHAPE_ERROR_OUT_OF_MEMORY), api.h
  (the public declarations the definitions see, plus kbts_ClearActiveGlyphs at
  api.h:128, kbts_PushGlyph at api.h:127, kbts_ActiveGlyphIterator at api.h:132,
  kbts_ShapeCodepointIteratorIsValid at api.h:73, kbts_SizeOfShapeScratchpad at
  api.h:144, kbts_PlaceShapeScratchpad at api.h:145, kbts_GetVariationInfo at
  api.h:104 and kbts_NormalizeVariationVector at api.h:105), core/macros.h
  (KBTS__BUCKETED_GLYPHS_PER_BLOCK — pulled in transitively by core/types.h's
  kbts__bucketed_glyph_block, the glyph_storage.cpp case), engine/pipeline.h (kept
  for core/types.h's transitive feature-set symbols — the utf.cpp case; also
  kbts__ScriptProperties/kbts__script_properties), core/types.h (the
  kbts_shape_context struct with its RunFontInfo/RunScript/RunParagraphDirection/
  RunDirection/Language/InputCodepointCount/RunCodepointIterator/DoneShapingRuns/
  Error/GlyphStorage/ScratchArena members, the kbts__interned_context_font_info and
  kbts__shape_codepoint types, kbts_shape_config, kbts_glyph_config,
  kbts_shape_scratchpad and KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB), core/allocator.h
  (kbts__PushSize, kbts__PushArray, kbts__ArenaAllocator; its declarations reference
  kbts__arena_block/kbts__arena_lifetime from core/types.h),
  engine/input_codepoints.h (kbts__InputCodepointIterator, kbts__NextInputCodepoint,
  kbts__InputCodepoint), engine/shape_direct.h (kbts__ShapeDirect),
  engine/shape_run.h (kbts__BeginParagraph), engine/config_cache.h
  (kbts__FindOrCreateShapeConfig, kbts__FindOrCreateGlyphConfig) and
  engine/run_driver.h; ucd/tables.h, segment/classification.h, every font/ header
  and the engine/ headers between pipeline.h and run_driver.h (lookup_filter,
  script_shaper, glyph_lookup, iteration, glyph_list, glyph_storage, shape_scratchpad,
  bucketed_glyphs, glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support,
  gsub_substitution, driver_support, shaping_ops, cluster, op_reader, shape_config,
  shape_context, variation, context_font, glyph_storage_lifecycle, glyph_config,
  shape_api, segmentation, shape_input, shape_direct, shape_run, shape_variation,
  config_cache) and core/hash.h are not needed (the declarations and bodies
  reference no UCD/classification/font/accessor/byteswap/classdef/lookup-filter/
  subtable/blob/script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/
  scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/
  shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/
  context-font/glyph-storage-lifecycle/glyph-config/shape-api/segmentation/
  shape-input/shape-variation symbols — the script_shaper.cpp precedent; the public
  functions are reached through api.h). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES
  (shared by the library and the drift driver). The contract doc
  (engine/run_driver.md) records the declarations-only change, the api.h addition
  and the corrected attributions (kbts__interned_context_font_info lives in
  core/types.h, not engine/context_font.h; kbts_ClearActiveGlyphs/kbts_PushGlyph/
  kbts_ActiveGlyphIterator are public via api.h, not engine/glyph_storage_lifecycle.h;
  kbts_SizeOfShapeScratchpad/kbts_PlaceShapeScratchpad are public via api.h, not
  engine/shape_scratchpad.h; kbts_GetVariationInfo/kbts_NormalizeVariationVector are
  public via api.h, not engine/variation.h). Verified: both targets compile
  (run_driver.cpp is clean in both; no new warnings), the aggregate still compiles,
  the bodies were diffed verbatim against the unmodified reference (region Ln
  29474-29706; the only differences are the de-staticising of kbts__ShapeRun, the
  two KBTS_EXPORT removals on kbts_ShapeRun/kbts_ShapeRun2 — pre-existing from Step
  B — the two added D4 markers and one pre-existing trailing-whitespace
  normalisation carried from the ported header), and all 20 goldens match (reference
  and ported, read-only).
- font/load.h -> font/load.cpp: the 5 font-file identification/loading functions
  (kbts_FontCount, kbts__SelectCmapSubtable static, kbts__SelectCmapSubtableFromBlob
  static, kbts_LoadFont, kbts_FontIsValid) left the header as external-linkage
  definitions in font/load.cpp (de-staticised: the two `static` markers drop off).
  The three are public (declared in api.h:94, 98 and 97), so per the
  declaration-ownership rule their declarations live in api.h and are not repeated
  here; the header declares only the two internal helpers plainly and keeps nothing
  else — no typedefs, no macros, no data. The block carries no static data tables
  (kbts__CmapFormatPrecedence lives in core/types.h, already converted) and no
  allocation sites: the bump allocator places over caller-supplied memory, it does
  not heap-allocate (the glyph_storage.cpp precedent), and the InvalidFont labels are
  error paths. The in-body notes ("Apparently, this is a valid way of specifying an
  empty table." and "Add the align just to make sure we can accept any pointer.")
  travel verbatim with their definitions. The .cpp takes the aggregate prerequisites
  in ../ form: definitions.h, api.h (the three public declarations the definitions
  see), core/macros.h (KBTS__FOR, KBTS__ZERO, KBTS__ARRAY_LENGTH,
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
  Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
  driver). The contract doc (font/load.md) records the declarations-only change.
  Verified: both targets compile (load.cpp is clean in both; no new warnings), the
  aggregate still compiles, the bodies were diffed verbatim against the unmodified
  reference (region Ln 29730-30133; the only differences are the two
  de-staticisings, the three KBTS_EXPORT removals on kbts_FontCount/kbts_LoadFont/
  kbts_FontIsValid — pre-existing from Step B — and the KBTS_ALIGNOF ->
   std::alignment_of Step B substitution), and all 20 goldens match (reference and
   ported, read-only).
- font/matrix.h -> font/matrix.cpp: the 2 glyph-lookup-matrix marking helpers
   (kbts__MarkMatrixCoverage, kbts__MarkMatrixClassDef) left the header as
   external-linkage definitions in font/matrix.cpp (de-staticised: the two `static`
   markers drop off); both are internal (kbts__, none in api.h), so per the
   declaration-ownership rule they are declared plainly in the header, which keeps
   nothing else — no typedefs, no macros, no data. The block carries no static data
   tables and no allocation sites: it marks caller-supplied lookup matrices in
   place, it does not heap-allocate. The in-body note ("We do not record a font
   error here, because some test fonts have a Maxp.GlyphCount fixed to 100.")
   travels verbatim with kbts__MarkMatrixCoverage's definition. Both signatures are
   single-line, so no continuation re-alignment is needed. The .cpp takes the
   aggregate prerequisites in ../ form: definitions.h (the kbts_u32/kbts_u16/
   kbts_u64/kbts_un type macros and the forward typedefs engine/lookup_filter.h's
   declarations reference — kbts_glyph, kbts_glyph_storage, kbts_shape_scratchpad),
   api.h, core/macros.h (KBTS__FOR, KBTS__POINTER_AFTER), engine/pipeline.h (kept
   for engine/lookup_filter.h's declarations — kbts__feature_id/kbts_shaper/
   kbts_shaping_table — and for core/types.h's transitive feature-set symbols —
   the utf.cpp case), core/types.h (kbts__ReadU16Unaligned), font/ttf_tables.h
   (kbts__coverage, kbts__range_record, kbts__class_definition_1,
   kbts__class_definition_2, kbts__class_range_record), font/ttf_unpack.h
   (kbts__unpacked_lookup, pulled in for engine/lookup_filter.h's
   kbts__GlyphPassesLookupFilter/kbts__SkipGlyph declarations — the
   ttf_classdef.cpp case), engine/lookup_filter.h (kbts__matrix_index,
   kbts__GlyphLookupMatrixIndex, kbts__GlyphLookupSubtableMatrixIndex) and
   font/matrix.h; ucd/tables.h, segment/classification.h, font/ttf_access.h,
   font/ttf_byteswap.h, font/ttf_byteswap_tables.h, font/ttf_classdef.h,
   font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
   font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h,
   engine/glyph_storage.h, core/allocator.h, engine/shape_scratchpad.h,
   engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
   engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
   engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h,
   engine/op_reader.h, core/hash.h, engine/shape_config.h, engine/shape_context.h,
   engine/variation.h, engine/context_font.h, engine/glyph_storage_lifecycle.h,
   engine/glyph_config.h, engine/shape_api.h, engine/input_codepoints.h,
   engine/segmentation.h, engine/shape_input.h, engine/shape_direct.h,
   engine/shape_run.h, engine/shape_variation.h, engine/config_cache.h,
   engine/run_driver.h and font/load.h are not needed (the declarations and bodies
   reference no UCD/classification/accessor/byteswap/classdef/subtable/blob/
   script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/allocator/
   scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/
   shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/
   context-font/glyph-storage-lifecycle/glyph-config/shape-api/input-codepoints/
   segmentation/shape-input/shape-direct/shape-run/shape-variation/config-cache/
   run-driver/font-load symbols — the script_shaper.cpp precedent). Added to
   QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
   The contract doc (font/matrix.md) records the declarations-only change.
   Verified: both targets compile (matrix.cpp is clean in both; no new warnings —
   the C4366/C4996 noise attributes to the unconverted blob_place.h/lifecycle.h),
   the aggregate still compiles, the bodies were diffed verbatim against the
   unmodified reference (region Ln 30135-30250, 116 lines; the only differences
   are the two de-staticisings and the two pre-existing trailing-whitespace
   normalisations on the `SubtableMatrix ?` ternary lines — carried from the
   ported header), and all 20 goldens match (reference and ported, read-only).
- font/blob_place.h -> font/blob_place.cpp: the public kbts_PlaceBlob (the 1512-line
   blob-placement driver: bump-allocates the kbts blob header plus every recorded
   table into the output memory, stamps the header, then byteswaps the copied tables
   in place under the bounds-checked byteswap context — head, cmap (incl. cmap-14 UVS),
   GDEF, hhea/vhea, hmtx/vmtx, maxp, OS/2, name, fvar, avar, HVAR/VVAR, MVAR and the
   GSUB/GPOS lookup tables — selecting the preferred cmap subtable and marking the
   glyph-lookup matrices as it walks the substitution rules) left the header as an
   external-linkage definition in font/blob_place.cpp. It is public (declared in
   api.h:99), so per the declaration-ownership rule its declaration lives in api.h and
   is not repeated here; the header therefore declares nothing and keeps an empty
   namespace block — the sixth subsystem header to end up with no declarations (font/
   glyph_lookup.h, engine/shape_scratchpad.h, engine/shape_context.h, engine/shape_api.h
   and engine/shape_variation.h were the first five). There is no de-staticising: the
   function was already plain in the port (KBTS_EXPORT gone in Step B). The block
   carries no static data tables and no allocation sites: the bump allocator places
   over the caller-supplied OutputMemory/ScratchMemory, it does not heap-allocate (the
   glyph_storage.cpp precedent), and the InvalidFont/InvalidTable labels are error
   paths. The in-body notes ("Stamp packed font data.", "Byteswap it.", "We don't need
   to track our own header.", the two "We do not swap..." comments, the "@Cleanup:
   Merge this with the other GDEF pass." marker, "We need a valid MAXP table.", the two
   Harfbuzz-test OS/2 and name comments, "@Robustness: Is this enough?", the "done
   byteswapping / Bake our own data." comments and the "CAREFUL: Here, we remap
   LookupType only." warning) travel verbatim with the definition. The signature is
   single-line, so no continuation re-alignment is needed. The .cpp takes the aggregate
   prerequisites in ../ form: definitions.h (the kbts types, blob constants, KBTS_FOURCC,
   KBTS_SHAPER_COUNT, kbts_shaping_table and the KBTS_SHAPING_TABLE_GSUB/GPOS ids),
   api.h (the public kbts_PlaceBlob declaration the definition sees), core/macros.h
   (KBTS__FOR, KBTS__POINTER_OFFSET/AFTER/DIFF32, KBTS__IDIV_ROUND_UP, KBTS__ARRAY_LENGTH,
   KBTS__MAX, KBTS__ZERO, KBTS_DUMPF), engine/pipeline.h (kept for core/types.h's
   transitive feature-set symbols — the utf.cpp case; also kbts__op_list for
   engine/glyph_storage.h's extern declaration), core/types.h (the unaligned readers and
   kbts__OverwriteU16Unaligned, kbts_shape_config for engine/glyph_storage.h's
   declarations), font/ttf_tables.h (the on-disk record types and kbts__sequence_lookup_record),
   font/ttf_unpack.h (kbts__unpacked_lookup, kbts__UnpackLookup, kbts__unpacked_chained_sequence_rule,
   kbts__UnpackChainedSequenceRule; also pulled in transitively by font/ttf_access.h's
   declarations — the ttf_classdef.cpp case), font/ttf_access.h (the rule-set/rule/ligature/
   lookup accessors), font/ttf_byteswap.h (the byteswap context, bounds tracking, the
   in-place/array byteswap helpers, kbts__MarkOkToReadContext, kbts__SpanIsInBounds and
   kbts__UnpackChainedSequenceRuleChecked), font/ttf_byteswap_tables.h (kbts__ByteSwapCoverage,
   kbts__ByteSwapItemVariationStore, kbts__ByteSwapDeltaSetIndexMap, kbts__ByteSwapGsubGposCommon,
   kbts__ByteSwapLookup; the byteswap_tables declarations pull in the byteswap context and
   the unpacked value record transitively — the ttf_classdef.cpp case), font/ttf_classdef.h
   (kbts__ByteSwapClassDefinition; its declarations reference kbts__cover_glyph_result and
   kbts__unpacked_value_record — pulled in transitively), engine/lookup_filter.h
   (kbts__matrix_index, kbts__GlyphLookupSubtableMatrixIndex), font/ttf_byteswap_subtables.h
   (kbts__ByteSwapGsubLookupSubtable, kbts__ByteSwapGposLookupSubtable), font/blob.h (the
   kbts__BlobTableHeaderChecked/ManualSize macros), engine/glyph_storage.h (the bump
   allocator and its push macros), font/load.h (kbts__SelectCmapSubtable), font/matrix.h
   (kbts__MarkMatrixCoverage, kbts__MarkMatrixClassDef) and font/blob_place.h;
   ucd/tables.h, segment/classification.h, engine/script_shaper.h, font/glyph_lookup.h,
   engine/iteration.h, engine/glyph_list.h, core/allocator.h, engine/shape_scratchpad.h,
   engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
   engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
   engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h,
   core/hash.h, engine/shape_config.h, engine/shape_context.h, engine/variation.h,
   engine/context_font.h, engine/glyph_storage_lifecycle.h, engine/glyph_config.h,
   engine/shape_api.h, engine/input_codepoints.h, engine/segmentation.h,
   engine/shape_input.h, engine/shape_direct.h, engine/shape_run.h, engine/shape_variation.h,
   engine/config_cache.h and engine/run_driver.h are not needed (the declarations and
   bodies reference no UCD/classification/script-shaper/glyph-lookup/iteration/glyph-list/
   allocator/scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/
   driver/shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/
   context-font/glyph-storage-lifecycle/glyph-config/shape-api/input-codepoints/
   segmentation/shape-input/shape-direct/shape-run/shape-variation/config-cache/
   run-driver symbols — the script_shaper.cpp precedent; the public function is reached
   through api.h). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and
   the drift driver). The contract doc (font/blob_place.md) records the declarations-only
   change and the empty-header outcome. Verified: both targets compile (blob_place.cpp is
   clean in both; the C4366 unaligned-address noise is now attributed to the new .cpp —
   the same eight pre-existing warnings, re-attributed, no new warnings), the aggregate
   still compiles, the bodies were diffed verbatim against the unmodified reference
   (region Ln 30252-31763, 1512 lines; the only differences are the KBTS_EXPORT removal,
   the six KBTS_MEMSET/KBTS_MEMCPY -> std::memset/std::memcpy Step B substitutions and
   four pre-existing trailing-whitespace normalisations — all intended or pre-existing),
    and all 20 goldens match (reference and ported, read-only).
- font/info.h -> font/info.cpp: the 2 font-inspection functions (kbts_GetFontInfo2,
    kbts_GetFontInfo) left the header as external-linkage definitions in font/info.cpp.
    Both are public (declared in api.h:102-103), so per the declaration-ownership rule
    their declarations live in api.h and are not repeated here; the header therefore
    declares nothing and keeps an empty namespace block — the seventh subsystem header to
    end up with no declarations (font/glyph_lookup.h, engine/shape_scratchpad.h,
    engine/shape_context.h, engine/shape_api.h, engine/shape_variation.h and
    font/blob_place.h were the first six). There is no de-staticising: both functions
    were already plain in the port (KBTS_EXPORT gone in Step B). The block carries no
    static data tables and no allocation sites: the functions fill the caller-supplied
    kbts_font_info2/kbts_font_info in place (std::memset/std::memcpy are not allocation),
    and the font-invalid path is an error path. The "@Incomplete: Support vhea, too."
    note travels verbatim with kbts_GetFontInfo2's definition. Both signatures are
    single-line, so no continuation re-alignment is needed. The .cpp takes the aggregate
    prerequisites in ../ form: definitions.h (the kbts types, the blob-table IDs, the
    kbts_blob_header type and the string-id/weight/width/style-flag enums), api.h (the
    public declarations the definitions see — kbts_GetFontInfo2, kbts_GetFontInfo and
    kbts_FontIsValid), core/macros.h (KBTS__FOR, KBTS__POINTER_OFFSET/AFTER),
    engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
    utf.cpp case), core/types.h (kbts__ReadS16Unaligned/kbts__ReadU16Unaligned),
    font/ttf_tables.h (the name/os2/hea/head record types, kbts__name_record and the
    OS/2 selection flags) and font/blob.h (the kbts__BlobTableDataType macro) plus
    font/info.h; ucd/tables.h, segment/classification.h, font/ttf_unpack.h,
    font/ttf_access.h, font/ttf_byteswap.h, font/ttf_byteswap_tables.h,
    font/ttf_classdef.h, engine/lookup_filter.h, font/ttf_byteswap_subtables.h,
    engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h,
    engine/glyph_storage.h, core/allocator.h, engine/shape_scratchpad.h,
    engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
    engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
    engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h,
    core/hash.h, engine/shape_config.h, engine/shape_context.h, engine/variation.h,
    engine/context_font.h, engine/glyph_storage_lifecycle.h, engine/glyph_config.h,
    engine/shape_api.h, engine/input_codepoints.h, engine/segmentation.h,
    engine/shape_input.h, engine/shape_direct.h, engine/shape_run.h,
    engine/shape_variation.h, engine/config_cache.h, engine/run_driver.h, font/load.h,
    font/matrix.h and font/blob_place.h are not needed (the declarations and bodies
    reference no UCD/classification/unpack/accessor/byteswap/classdef/lookup-filter/
    subtable/script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/allocator/
    scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/
    shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/
    context-font/glyph-storage-lifecycle/glyph-config/shape-api/input-codepoints/
    segmentation/shape-input/shape-direct/shape-run/shape-variation/config-cache/
    run-driver/font-load/matrix/blob-place symbols — the script_shaper.cpp precedent;
    kbts_FontIsValid is public and reached through api.h, and font/load.h sits after
    info.h in the aggregate order). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
    by the library and the drift driver). The contract doc (font/info.md) records the
    declarations-only change. Verified: both targets compile (info.cpp is clean in both;
    no new warnings), the aggregate still compiles, the bodies were diffed verbatim
    against the unmodified reference (region Ln 31765-31942, 178 lines; the only
    differences are the two KBTS_EXPORT removals, the KBTS_MEMSET -> std::memset and
    KBTS_MEMCPY -> std::memcpy Step B substitutions, the two KBTS__FALLTHROUGH ->
    [[fallthrough]] Step B substitutions and one pre-existing trailing-whitespace
    normalisation on the KBTS_FONT_STYLE_FLAG_REGULAR line — all intended or
    pre-existing), and all 20 goldens match (reference and ported, read-only).
- font/lifecycle.h -> font/lifecycle.cpp: the 3 font-lifecycle functions
    (kbts_FontFromMemory, kbts_FontFromFile, kbts_FreeFont) left the header as
    external-linkage definitions in font/lifecycle.cpp. All three are public
    (declared in api.h:93, 95 and 96), so per the declaration-ownership rule their
    declarations live in api.h and are not repeated here; the header therefore
    declares nothing and keeps an empty namespace block — the eighth subsystem header to
    end up with no declarations (font/glyph_lookup.h, engine/shape_scratchpad.h,
    engine/shape_context.h, engine/shape_api.h, engine/shape_variation.h,
    font/blob_place.h and font/info.h were the first seven). There is no
    de-staticising: all three were already plain in the port (KBTS_EXPORT gone in
    Step B). The block carries no static data tables; the two D4 markers travel with
    the block's two kbts__DefaultAllocator fallbacks — kbts_FontFromMemory (the load
    state's scratch and output blob buffers are allocated through the given allocator,
    which defaults to kbts__DefaultAllocator) and kbts_FontFromFile (the file image is
    allocated through the given allocator, which defaults to kbts__DefaultAllocator).
    All three signatures are single-line, so no continuation re-alignment is needed.
    Step B already removed the reference's KB_TEXT_SHAPE_NO_CRT guard and its
    #ifndef _MSC_VER fopen/fopen_s conditional (the port uses a plain fopen), so the
    C4996 fopen-deprecation noise re-attributes to the new .cpp (the same pre-existing
    warning, no new warnings). The .cpp takes the aggregate prerequisites in ../ form:
    definitions.h (the kbts types and the KBTS_LOAD_FONT_ERROR_* codes), api.h (the
    public declarations the definitions see — kbts_FontFromMemory, kbts_FontFromFile,
    kbts_FreeFont, kbts_LoadFont and kbts_PlaceBlob), core/macros.h (KBTS__ZERO),
    engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
    utf.cpp case), core/types.h (kbts_arena/kbts__arena_block/kbts__arena_lifetime,
    which core/allocator.h's declarations reference), core/allocator.h
    (kbts__DefaultAllocator, kbts__AllocatorAllocate/kbts__AllocatorFree) and
    font/lifecycle.h; ucd/tables.h, segment/classification.h, every font
    record/unpack/access/byteswap/classdef/lookup-filter/subtable/blob/script-shaper/
    glyph-lookup header, engine/iteration.h, engine/glyph_list.h,
    engine/glyph_storage.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
    engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
    engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h,
    engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h, core/hash.h,
    engine/shape_config.h, engine/shape_context.h, engine/variation.h,
    engine/context_font.h, engine/glyph_storage_lifecycle.h, engine/glyph_config.h,
    engine/shape_api.h, engine/input_codepoints.h, engine/segmentation.h,
    engine/shape_input.h, engine/shape_direct.h, engine/shape_run.h,
    engine/shape_variation.h, engine/config_cache.h, engine/run_driver.h,
    font/load.h, font/matrix.h, font/blob_place.h and font/info.h are not needed (the
    declarations and bodies reference no UCD/classification/record/unpack/accessor/
    byteswap/classdef/lookup-filter/subtable/blob/script-shaper/glyph-lookup/
    iteration/glyph-list/glyph-storage/scratchpad/bucketed/storage-ops/sequence-lookup/
    GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/
    shape-context/variation/context-font/glyph-storage-lifecycle/glyph-config/
    shape-api/input-codepoints/segmentation/shape-input/shape-direct/shape-run/
    shape-variation/config-cache/run-driver/font-load/matrix/blob-place/font-info
    symbols — the script_shaper.cpp precedent; kbts_LoadFont and kbts_PlaceBlob are
    public and reached through api.h, and font/load.h and font/blob_place.h sit after
    lifecycle.h in the aggregate order). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES
    (shared by the library and the drift driver). The contract doc
    (font/lifecycle.md) records the declarations-only change. Verified: both targets
    compile (the C4996 fopen noise re-attributes to the new .cpp; no new warnings),
    the aggregate still compiles, the bodies were diffed verbatim against the
    unmodified reference (region Ln 31944-32067; the only differences are the three
    KBTS_EXPORT removals, the KB_TEXT_SHAPE_NO_CRT guard removal, the #ifndef
    _MSC_VER fopen/fopen_s conditional replaced by the plain fopen, and one
    pre-existing trailing-whitespace normalisation on the blank line after the
     kbts_LoadFont call — all intended or pre-existing), and all 20 goldens match
     (reference and ported, read-only).
- segment/break_engine.h -> segment/break_engine.cpp: the 8 break-engine functions
    (kbts__DoBreak, kbts__DoLineBreak, kbts__BreakStateStartParagraph,
    kbts__FlushDirection, kbts__BreakAddCodepoint static; kbts_BreakEnd,
    kbts_BreakAddCodepoint, kbts_Break public) left the header as
    external-linkage definitions in segment/break_engine.cpp (de-staticised: the
    `static` markers on the five internal helpers drop off). The three are
    public (declared in api.h:168-170), so per the declaration-ownership rule
    their declarations live in api.h and are not repeated here; the header
    declares only the five internal helpers plainly and keeps the two
    compile-time constants — the KBTS__LINE_BREAK_* priority enum (used by the
    KBTS_REQUIRED_LINE_BREAK/KBTS_LINE_BREAK/KBTS_LINE_UNBREAK macros in the .cpp
    definitions) and the kbts__break_flush_flags typedef/enum. The block carries
    no static data tables and no allocation sites: it is pure state mutation over
    the caller-supplied kbts_break_state (the KBTS_BREAK/KBTS_BREAK2 local macros
    are FlagState bit-buffering, not allocation). The in-body notes (the
    bracket-resolution and backwards-break-order comments in kbts__DoBreak, the
    "@Incomplete: ET+ EN -> EN+ EN" and "Surely, there are other edge cases"
    markers in kbts__FlushDirection, the "Super secret cheat code for signaling
    end-of-text" note, the two "@Incomplete: Canonicalize the bracket." markers,
    the NI-merge explanation, the Unicode-bidi digits note, the "@Cleanup: This
    is the same flag code as DoLineBreak..." marker, the "@Cleanup: This is the
    only time we explicitly use EX and FO" marker and the CAUTION note about
    updating ParagraphStartPosition after kbts__FlushDirection) travel verbatim
    with their definitions. The .cpp takes the aggregate prerequisites in ../
    form: definitions.h (the kbts_break/kbts_bracket/kbts_break_state types, the
    KBTS_BREAK_FLAG_*/KBTS_BREAK_STATE_FLAG_*/KBTS_DIRECTION_*/KBTS_SCRIPT_*/
    KBTS_UNICODE_FLAG_*/KBTS_UNICODE_BIDIRECTIONAL_CLASS_*/
    KBTS_LINE_BREAK_CLASS_*/KBTS_WORD_BREAK_CLASS_*/
    KBTS_JAPANESE_LINE_BREAK_STYLE_*/KBTS_BREAK_CONFIG_FLAG_* enums and the kbts
    type macros), api.h (the public declarations the definitions see:
    kbts_BreakAddCodepoint, kbts_BreakEnd, kbts_Break), core/macros.h
    (KBTS__ZERO, KBTS__FOR, KBTS__ARRAY_LENGTH, KBTS__IN_SET, KBTS__SET32),
    ucd/tables.h (the eight Unicode-property accessors and kbts__ScriptExtensions),
    segment/classification.h (kbts_GraphemeBreakTransition and the
    KBTS_GRAPHEME_BREAK_STATE_* states) and segment/break_engine.h;
    engine/pipeline.h, core/types.h and every font/ and engine/ header are not
    needed (the declarations and bodies reference no pipeline/config/font/
    glyph-storage/sequence-lookup/GPOS symbols — the script_shaper.cpp
    precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library
    and the drift driver). The contract doc (segment/break_engine.md) records the
    declarations-only change. Verified: both targets compile (break_engine.cpp is
    clean in both; no new warnings), the aggregate still compiles
    (qor_textshaping_impl.cpp clean), the bodies were diffed verbatim against the
    unmodified reference (region Ln 32069-33455; the only differences are the
    five de-staticisings, the three KBTS_EXPORT removals and the one
    KBTS__FALLTHROUGH -> [[fallthrough]] Step B substitution already in the port,
     the four pre-existing trailing-whitespace normalisations carried from the
     ported header, and the line-break-priority enum and break-flush typedef/enum
     now in the header), and all 20 goldens match (reference and ported,
     read-only).
- segment/text_properties.h -> segment/text_properties.cpp: the 3 text-property
     guessing functions (kbts_GuessTextProperties, kbts_GuessTextPropertiesUtf32
     and kbts_GuessTextPropertiesUtf8) left the header as external-linkage
     definitions in segment/text_properties.cpp. There is no de-staticising: all
     three were already plain in the port (KBTS_EXPORT gone in Step B). All three
     are public (declared in api.h:163-165), so per the declaration-ownership rule
     their declarations live in api.h and are not repeated here; the header
     therefore declares nothing and keeps an empty namespace block — the ninth
     subsystem header to end up with no declarations (font/glyph_lookup.h,
     engine/shape_scratchpad.h, engine/shape_context.h, engine/shape_api.h,
     engine/shape_variation.h, font/blob_place.h, font/info.h and font/lifecycle.h
     were the first eight). The block carries no static data tables and no
     allocation sites: the bodies are pure break-engine state mutation over the
     stack-local kbts_break_state, with no in-body notes to travel. All three
     signatures are single-line, so no continuation re-alignment is needed. The
     .cpp takes the aggregate prerequisites in ../ form: definitions.h (the
     kbts_break_state/kbts_break/kbts_decode types, the KBTS_TEXT_FORMAT_*/
     KBTS_BREAK_FLAG_*/KBTS_SCRIPT_DONT_KNOW/KBTS_DIRECTION_DONT_KNOW/
     KBTS_JAPANESE_LINE_BREAK_STYLE_* enums and the kbts type macros), api.h (the
     public declarations the definitions see: the three kbts_GuessTextProperties*,
     kbts_BreakBegin, kbts_BreakAddCodepoint, kbts_Break and kbts_DecodeUtf8) and
     segment/text_properties.h; core/macros.h, engine/pipeline.h, core/types.h,
     ucd/tables.h, segment/classification.h, segment/break_engine.h, every font/
     and engine/ header and the later segment/codec/core headers are not needed
     (the bodies reference no macro/pipeline/config/UCD/classification/font/
     glyph-storage/break-engine-internal symbols — the script_shaper.cpp
     precedent). kbts_BreakBegin (defined in segment/break_entry.h below
     text_properties.h) and kbts_DecodeUtf8 (defined in codec/utf.h below
     text_properties.h) are public and reached through api.h (the shape_api.cpp
     case); kbts_BreakAddCodepoint/kbts_Break are defined in segment/break_engine.h
     above text_properties.h but are public, so they too are reached through api.h.
     Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the
     drift driver). The contract doc (segment/text_properties.md) records the
     declarations-only change and corrects the macro attribution (the bodies use
     no macros from core/macros.h). Verified: both targets compile
     (text_properties.cpp is clean in both; no new warnings), the aggregate still
     compiles, the bodies were diffed verbatim against the unmodified reference
     (region Ln 33457-33537; the only difference is the three KBTS_EXPORT
     removals — pre-existing from Step B), and all 20 goldens match (reference
     and ported, read-only).
- segment/break_entry.h -> segment/break_entry.cpp: the 4 break-entry functions
     (kbts_BreakBegin, kbts_BreakEntireString, kbts_BreakEntireStringUtf32 and
     kbts_BreakEntireStringUtf8) left the header as external-linkage definitions
     in segment/break_entry.cpp. There is no de-staticising: all four were
     already plain in the port (KBTS_EXPORT gone in Step B). All four are public
     (declared in api.h:167 and api.h:171-173), so per the declaration-ownership
     rule their declarations live in api.h and are not repeated here; the header
     therefore declares nothing and keeps an empty namespace block — the tenth
     subsystem header to end up with no declarations (font/glyph_lookup.h,
     engine/shape_scratchpad.h, engine/shape_context.h, engine/shape_api.h,
     engine/shape_variation.h, font/blob_place.h, font/info.h, font/lifecycle.h
     and segment/text_properties.h were the first nine). The block carries no
     static data tables and no allocation sites: the break state is a stack local,
     the memset calls are not allocation, and the caller supplies the break and
     flag buffers. The in-body notes ("@Speed: Clearing all the brackets isn't
     great.", "Force a direction break at the start of the text.", "These should
     be out-of-bounds while the buffers haven't filled up." and "@Speed: Binary
     search!") travel verbatim with their definitions. kbts_BreakBegin's signature
     is single-line; the three multi-line signature continuations
     (kbts_BreakEntireString and its two wrappers) were re-aligned to the
     de-prefixed signature (first-parameter alignment, 28/33/32 spaces; the
     reference's continuations sat at 40/45/44). The .cpp takes the aggregate
     prerequisites in ../ form: definitions.h (the kbts_break_state/kbts_break/
     kbts_break_flags/kbts_decode types, the KBTS_DIRECTION_COUNT/
     KBTS_BREAK_FLAG_*/KBTS_TEXT_FORMAT_*/KBTS_JAPANESE_LINE_BREAK_STYLE_* enums
     and the kbts type macros), api.h (the public declarations the definitions
     see: the four kbts_Break* entry points, kbts_BreakAddCodepoint, kbts_Break
     and kbts_DecodeUtf8), core/macros.h (KBTS__ZERO, KBTS__MAX),
     segment/break_engine.h (kbts__BreakStateStartParagraph and kbts__DoBreak —
     the two internal helpers kbts_BreakBegin calls, declared in the header above
     break_entry.h in the aggregate order) and segment/break_entry.h;
     engine/pipeline.h, core/types.h, ucd/tables.h, segment/classification.h,
     every font/ and engine/ header and the later codec/core headers are not
     needed (the declarations and bodies reference no pipeline/config/UCD/
     classification/font/glyph-storage symbols — the script_shaper.cpp precedent).
     kbts_DecodeUtf8 is defined in codec/utf.h below break_entry.h in the
     aggregate order, so it is not included and is reached through api.h (the
     shape_api.cpp case); std::memset is available through the include chain
     without an explicit <cstring> (the core/allocator.cpp precedent). Added to
     QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift
     driver). The contract doc (segment/break_entry.md) records the
     declarations-only change. Verified: both targets compile (break_entry.cpp is
     clean in both; no new warnings), the aggregate still compiles, the bodies
     were diffed verbatim against the unmodified reference (region Ln 33539-33698,
     160 lines; the content matches verbatim modulo indentation — the only
     exact-line differences are the nine continuation lines re-aligned to the
     de-prefixed signature, with the four KBTS_EXPORT removals and the two
     KBTS_MEMSET -> std::memset Step B substitutions normalised in the
      comparison), and all 20 goldens match (reference and ported, read-only).
- core/language_ids.h -> core/language_ids.cpp: the single language-metadata
  function (kbts_WindowsIdsForLanguage, public) left the header as an
  external-linkage definition in core/language_ids.cpp. There is no
  de-staticising: the function was already plain in the port (KBTS_EXPORT gone
  in Step B). It is public (declared in api.h:109), so per the
  declaration-ownership rule its declaration lives in api.h and is not repeated
  here; the header therefore declares nothing and keeps an empty namespace block
  — the eleventh subsystem header to end up with no declarations (font/
  glyph_lookup.h, engine/shape_scratchpad.h, engine/shape_context.h,
  engine/shape_api.h, engine/shape_variation.h, font/blob_place.h, font/info.h,
  font/lifecycle.h, segment/text_properties.h and segment/break_entry.h were the
  first ten). The block carries no static data tables and no allocation sites:
  the KBTS__CASE1..5 macros are function-local (defined and undefined inside the
  definition) and the ids array is caller-supplied. The signature is
  single-line, so no continuation re-alignment is needed. The .cpp takes the
  aggregate prerequisites in ../ form: definitions.h (the kbts_language typedef
  and the KBTS_LANGUAGE_* enum, the kbts_windows_language_id typedef and the
  KBTS_WINDOWS_LANGUAGE_ID_* enum), api.h (the public declaration the definition
  sees) and core/language_ids.h; core/macros.h, engine/pipeline.h, core/types.h,
  ucd/tables.h, segment/classification.h, every font/ and engine/ header and the
  later codec/ and font/ headers are not needed (the body references no
  pipeline/config/font/glyph-storage/UCD/classification symbols — the
  script_shaper.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
  by the library and the drift driver). The contract doc (core/language_ids.md)
  records the declarations-only change. Verified: both targets compile
  (language_ids.cpp is clean in both; no new warnings), the aggregate still
  compiles, the body was diffed verbatim against the unmodified reference (region
  Ln 33835-34227, 393 lines; the only difference is the KBTS_EXPORT removal on
  the signature — pre-existing from Step B), and all 20 goldens match (reference
  and ported, read-only).
- font/name_lookup.h -> font/name_lookup.cpp: the font name-string lookup
  function (kbts_LookupFontString, public) left the header as an external-linkage
  definition in font/name_lookup.cpp, together with its function-local static
  table KbtsStringIdToOpenType (it travelled with the definition; no
  de-staticising needed since it is function-local). There is no
  de-staticising: the function was already plain in the port (KBTS_EXPORT gone
  in Step B). It is public (declared in api.h:110), so per the
  declaration-ownership rule its declaration lives in api.h and is not repeated
  here; the header therefore declares nothing and keeps an empty namespace block
  — the twelfth subsystem header to end up with no declarations. The .cpp takes
  the aggregate prerequisites in ../ form: definitions.h (the
  kbts_font_info_string_id / KBTS_FONT_INFO_STRING_ID_* enum, the
  kbts_windows_language_id typedef and KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN), api.h
  (the public declaration the definition sees, plus kbts_DecodeUtf16 /
  kbts_EncodeUtf8), core/macros.h (the kbts_un macro), engine/pipeline.h (needed
  transitively by core/types.h — the script_shaper.cpp case), core/types.h
  (kbts__ReadU16Unaligned), font/ttf_tables.h (kbts__name / kbts__name_record),
  font/blob.h (kbts__BlobTableDataType / KBTS_BLOB_TABLE_ID_NAME) and
  font/name_lookup.h; codec/utf.h is not included because its public
  declarations live in api.h. Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
  by the library and the drift driver). The contract doc (font/name_lookup.md)
  records the declarations-only change. Verified: both targets compile
  (name_lookup.cpp is clean in both; no new warnings), the body was diffed
  verbatim against the unmodified reference (region Ln 34229-34335, 107 lines;
  the only difference is the KBTS_EXPORT removal on the signature — pre-existing
  from Step B), and all 20 goldens match (reference and ported, read-only).
- Step D end state: qor_textshaping_impl.cpp and its contract doc
  (docs/src/qor/essentials/text/shaping/qor_textshaping_impl.md) were deleted —
  the last header had been converted, leaving the impl TU nothing to compile
  (plan: "qor_textshaping_impl.cpp is deleted once the last header is
  converted"). CMakeLists.txt was updated to match: the
  QOR_TEXTSHAPING_PORTED_SOURCES variable is gone and the library now compiles
  qor_textshaping.cpp plus QOR_TEXTSHAPING_CONVERTED_SOURCES directly; the drift
  driver comment was reworded (the aggregate is declarations-only, compiled
  nowhere, and exercised by golden_ported.cpp). Verified: reconfigure + both
  targets build clean (no unresolved externals, no new warnings) and all 20
  goldens match (reference and ported, read-only).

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