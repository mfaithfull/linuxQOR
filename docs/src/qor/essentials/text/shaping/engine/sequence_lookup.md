# engine/sequence_lookup contract

The sequence-lookup matching subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It matches input glyph sequences against the
GSUB/GPOS sequence-context rules (single, class and chained variants; GSUB
formats 5/6 correspond to GPOS formats 7/8) and reports which records apply.
Every symbol is file-internal, not part of the exported interface (plan
Step F).

- Result types: `kbts__sequence_lookup_result` (matched records, record count,
  input-sequence count including skipped glyphs) and `kbts__sequence_match`.
- Matching helpers: `kbts__MatchIdOrClassSequenceSlowPath` (id/class sequence
  match with skip handling), `kbts__MatchCoverageSequence` (coverage-sequence
  match) and `kbts__BranchlessCompareArray16` (difference-mask array compare).
- `kbts__DoSequenceLookup`: the dispatcher — for the current glyph's coverage
  and class it walks the sequence rule sets of the lookup format and returns
  the matching records, with branchless fast paths and skip-tolerant slow
  fallbacks.

The block depends on the sequence/chained-context record types from
font/ttf_tables.h, the rule accessors from font/ttf_access.h, the unpacked
rule types from font/ttf_unpack.h, the class/coverage lookups from
font/ttf_classdef.h, the glyph filtering from engine/lookup_filter.h, and the
macros from core/macros.h; it is included at its extraction point in
qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

All four functions are internal (`kbts__`, none declared in api.h), so the
header now declares them plainly and keeps the two result/match typedefs; the
bodies moved verbatim to engine/sequence_lookup.cpp (added to
QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift driver).
The `qor_pp_noinline` marker on kbts__MatchIdOrClassSequenceSlowPath and the
three `static` markers drop off — they are external-linkage definitions now, so
inlining is per-TU only (the accepted Step D consequence) — and the multi-line
signature continuations were re-aligned to the de-prefixed signatures
(first-parameter alignment, the reference's convention). The block carries no
static data tables and no allocation sites (the rule arrays are stack locals);
the in-body notes (`// @Speed: We are calling this twice...`, `// @Incomplete:
Do this with all sequence types!`, `// @Hardcoded: Pre-alloc this using
LookupInfo!`, the `// @Robustness:` pair and the dispatch-mechanism /
coverage-rolling comments) travel verbatim with their definitions. The .cpp
takes the aggregate prerequisites in ../ form: definitions.h (kbts_glyph,
kbts_glyph_storage), api.h, core/macros.h (KBTS__ZERO, KBTS__FOR,
KBTS__POINTER_OFFSET, KBTS__POINTER_AFTER, KBTS_INSTRUMENT_FUNCTION_BEGIN/END),
engine/pipeline.h (kept for core/types.h's transitive feature-set symbols —
the utf.cpp case), core/types.h (kbts__ReadU16Unaligned), font/ttf_tables.h
(the sequence/chained-context record types), font/ttf_unpack.h
(kbts__unpacked_lookup and the chained-rule unpack declarations),
font/ttf_access.h (the rule-set and rule accessors), font/ttf_byteswap.h,
font/ttf_byteswap_tables.h (kbts__cover_glyph_result; pulled in transitively
by ttf_classdef.h's declarations — the ttf_classdef.cpp case),
font/ttf_classdef.h (kbts__GlyphClassFromTable, kbts__CoverGlyph) and
engine/lookup_filter.h (kbts__GlyphIsValid, kbts__SkipGlyph,
kbts__GlyphPassesLookupFilter, kbts__skip_flags; its kbts__SkipFlags
declaration also references kbts__feature_id and kbts_shaper from
engine/pipeline.h); ucd/tables.h, segment/classification.h,
font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h,
engine/glyph_storage.h, core/allocator.h, engine/shape_scratchpad.h,
engine/bucketed_glyphs.h and engine/glyph_storage_ops.h are not needed (the
declarations and bodies reference no UCD/classification/subtable/blob/
script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/allocator/
scratchpad/bucketed/storage-ops symbols — the script_shaper.cpp precedent).