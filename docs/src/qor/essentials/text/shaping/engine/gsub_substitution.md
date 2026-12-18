# engine/gsub_substitution contract

The GSUB substitution-application subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It applies one GSUB substitution lookup to the
current glyph — single, multiple, alternate, ligature and reverse-chain
substitutions, plus sequence-lookup substitutions — mutating glyphs and advancing
the GSUB frame stack as nested lookups are pushed. Every symbol is file-internal,
not part of the exported interface (plan Step F).

- Result type: `kbts__substitution_result_flags` (matched substitution, matched
  sequence, tried-to-insert-while-check-only).
- Lookup-application state helpers: `kbts__BeginLookupApplication` /
  `kbts__EndLookupApplication` (bracket a lookup application and report the
  one-past-last glyph it reached), `kbts__CurrentBakedFeatureStageIndex`, and
  `kbts__NextGlyphUid` (uid counter for generated glyphs). The Begin/End pair is
  shared with the GPOS drivers and `kbts__WouldSubstitute`.
- `kbts__DoSubstitution`: the driver — for the current glyph it resolves coverage,
  walks extension lookups, then dispatches on the GSUB lookup type (1 single,
  2 multiple, 3 alternate, 4 ligature, 8 reverse-chain, 5/6 sequence), applying
  the first subtable that matches, mutating glyphs via `kbts__GsubMutate`,
  splicing inserted glyphs into the storage, and pushing nested sequence-lookup
  frames up to `KBTS_LOOKUP_STACK_SIZE`.

The block depends on the GSUB record types and the glyph/glyph-class constants
from font/ttf_tables.h, the unpacked record types and `kbts__UnpackLookup` /
`kbts__UnpackReverseChainSubstitution` from font/ttf_unpack.h, the rule accessors
from font/ttf_access.h, the glyph filtering and GSUB skip-flag macros from
engine/lookup_filter.h, the coverage lookup from font/ttf_classdef.h, the blob
table accessor from font/blob.h, the gsub frame and storage from
engine/glyph_storage.h, the glyph storage operations from
engine/glyph_storage_ops.h, the bucketed-glyph mutation from
engine/bucketed_glyphs.h, sequence lookup and coverage-sequence matching from
engine/sequence_lookup.h, the one-past-last tracking from engine/gpos_adjust.h,
and the macros from core/macros.h. It is included at its extraction point in
qor_textshaping.h and must keep compiling.