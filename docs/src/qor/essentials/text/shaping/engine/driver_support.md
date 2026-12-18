# engine/driver_support contract

The driver-support helpers, extracted verbatim from qor_textshaping.h (plan Step
C, Gap 2). They back the substitution driver: splicing and restoring glyph lists
around the glyph-storage sentinel, initializing gsub frames, probing whether a
lookup would substitute, reversing glyph DLLIST sublists, reading unaligned
big-endian values, freeing glyph buckets, and loading a glyph's parents.

- `kbts__PushGlyphList`: file-internal — splice a glyph range into the storage's
  glyph DLLIST around the sentinel and return the saved list state (sentinel
  neighbours plus the glyphs one before / one past the range).
- `kbts__PopGlyphList`: file-internal — restore the storage's glyph DLLIST from a
  saved list state, re-link the sentinel, and zero the list.
- `kbts__GsubFrameInitialize`: file-internal — zero a `kbts__gsub_frame` and set
  its InputGlyph and LookupIndex.
- `kbts__WouldSubstitute`: file-internal — probe whether any lookup of the feature
  would match/substitute for a glyph window of up to four glyphs: build a scratch
  list, push it into the storage, iterate the feature's lookups, run the
  substitution frames, and return 1 as soon as a matched substitution occurs
  (restoring the old list on the way out).
- `kbts__DllistReverseSublist`: file-internal — reverse a glyph DLLIST sublist in
  place and re-link its ends.
- `kbts__ReadU24BeUnaligned`: file-internal — read a three-byte big-endian value
  from unaligned bytes.
- `kbts__FreeGlyphBucket`: file-internal — move a lookup glyph bucket back onto
  the scratchpad's free-bucketed-block list and re-init its sentinel.
- `kbts__LoadParents`: file-internal — load a glyph's parent codepoints (from the
  parent-info deltas, expanded through the Unicode decomposition of each parent)
  into a `kbts_glyph_parent` array, reporting the count.

The block depends on content above the extraction point: the glyph, glyph-storage
and glyph-list types (`kbts_glyph`, `kbts_glyph_storage`, `kbts__glyph_list`);
`kbts__gsub_frame` from engine/glyph_storage.h; the lookup iteration and
substitution helpers (`kbts__IterateLookups`, `kbts__NextLookup`,
`kbts__BeginLookupApplication`, `kbts__EndLookupApplication`,
`kbts__DoSubstitution`, `kbts__GlyphIsValid`) from engine/sequence_lookup.h and
engine/gsub_substitution.h; the scratchpad and its bucketed-block headers; the
shape config and feature/skip-flag types; the Unicode decomposition helpers
(`kbts__GetUnicodeDecomposition`, `kbts__GetDecompositionCodepoint`) and the
parent-info helpers (`kbts__GetParentInfoDeltas`, `kbts__GetParentInfoCount`);
the DLLIST sentinel-init macro; KBTS_ASSERT, KBTS__FOR, KBTS__ZERO and
std::memset. It is included at its extraction point in qor_textshaping.h and must
keep compiling. These helpers are consumed by the run driver later in the header.