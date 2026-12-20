# engine/driver_support contract

The driver-support helpers, extracted verbatim from qor_textshaping.h (plan Step
C, Gap 2) and decomposed into a declarations-only header plus its TU (plan Step
D). They back the substitution driver: splicing and restoring glyph lists around
the glyph-storage sentinel, initializing gsub frames, probing whether a lookup
would substitute, reversing glyph DLLIST sublists, reading unaligned
big-endian values, freeing glyph buckets, and loading a glyph's parents. Every
symbol is internal (kbts__, not part of the exported interface — plan Step F).

- `kbts__PushGlyphList`: splice a glyph range into the storage's glyph DLLIST
  around the sentinel and return the saved list state (sentinel neighbours plus
  the glyphs one before / one past the range).
- `kbts__PopGlyphList`: restore the storage's glyph DLLIST from a saved list
  state, re-link the sentinel, and zero the list.
- `kbts__GsubFrameInitialize`: zero a `kbts__gsub_frame` and set its InputGlyph
  and LookupIndex.
- `kbts__WouldSubstitute`: probe whether any lookup of the feature would
  match/substitute for a glyph window of up to four glyphs: build a scratch list,
  push it into the storage, iterate the feature's lookups, run the substitution
  frames, and return 1 as soon as a matched substitution occurs (restoring the
  old list on the way out).
- `kbts__DllistReverseSublist`: reverse a glyph DLLIST sublist in place and
  re-link its ends.
- `kbts__ReadU24BeUnaligned`: read a three-byte big-endian value from unaligned
  bytes.
- `kbts__FreeGlyphBucket`: move a lookup glyph bucket back onto the scratchpad's
  free-bucketed-block list and re-init its sentinel.
- `kbts__LoadParents`: load a glyph's parent codepoints (from the parent-info
  deltas, expanded through the Unicode decomposition of each parent) into a
  `kbts_glyph_parent` array, reporting the count.

The header (driver_support.h) is declarations-only: it declares the eight helpers
plainly and keeps nothing else (no typedefs, no macros); their external-linkage
definitions live in driver_support.cpp, with the `static` markers dropped per the
Step D de-staticising convention. The block carries no data tables and no
allocation sites (the probe's scratch glyph array is stack-local).

The TU depends on the glyph, glyph-storage, glyph-parent and shaping-table types
from definitions.h, the macros (KBTS__ZERO, KBTS__FOR, KBTS_ASSERT) from
core/macros.h, the feature-set/op-list types from engine/pipeline.h (kept for
core/types.h's transitive feature-set symbols), the Unicode decomposition and
parent-info accessors from ucd/tables.h, the glyph-list, bucketed-block-header,
scratchpad and shape-config types from core/types.h, the lookup-list/lookup/
coverage/device record types from font/ttf_tables.h, the unpacked record types
from font/ttf_unpack.h and the byteswap context from font/ttf_byteswap.h (both
pulled in transitively by the declarations of engine/lookup_filter.h —
`kbts__unpacked_lookup` — and font/ttf_byteswap_tables.h — the ttf_classdef.cpp
case), the DLLIST sentinel-init macro from font/ttf_byteswap_tables.h, the glyph
filtering and skip flags from engine/lookup_filter.h, the lookup iteration from
engine/iteration.h, the gsub frame from engine/glyph_storage.h, and the lookup-
application and substitution helpers from engine/gsub_substitution.h. It is
included at its extraction point in qor_textshaping.h and must keep compiling.
These helpers are consumed by the run driver and the cluster/shaping-ops headers
later in the aggregate.