# engine/shaping_ops contract

The shaping-operations subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It contains `kbts__ExecuteOp`, the driver that dispatches on the
current operation kind and applies the shaping transformation: dotted-circle
pre-normalisation for invalid Indic clusters, full NFD decomposition and
selective recomposition, and Hangul syllable composition (L/V/T jamo assembly,
tone-mark reordering, LVT synthesis). Every symbol is file-internal, not part
of the exported interface (plan Step F).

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

The block depends on the glyph storage operations (`kbts__InsertGlyphBefore`,
`kbts__FreeGlyph`) from engine/glyph_storage_ops.h, the Unicode decomposition
helpers (`kbts__GetUnicodeDecomposition`, `kbts__GetDecompositionSize`,
`kbts__GetDecompositionCodepoint`) from ucd/tables.h, the public
`kbts_CodepointToGlyph`/`kbts_CodepointToGlyphId` declarations, the Hangul
syllable classification (`kbts__HangulSyllableInfo`, `kbts__hangul_syllable_type`,
`kbts__hangul_syllable_info`) and Indic syllabic helpers
(`kbts__SyllabicClassIsConsonant`) from the classification helpers above the
extraction point, the shaper tests (`kbts__ShaperRtl`) from
engine/script_shaper.h, the glyph UID allocator (`kbts__NextGlyphUid`) from
engine/gsub_substitution.h, and the macros from core/macros.h. It is included at
its extraction point in qor_textshaping.h and must keep compiling.