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