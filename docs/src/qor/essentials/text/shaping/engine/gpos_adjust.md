# engine/gpos_adjust contract

The GPOS adjustment-application subsystem, extracted verbatim from
qor_textshaping.h (plan Step C) and decomposed into a declarations-only header plus
its TU (plan Step D). It applies one GPOS positioning lookup to the current glyph
and its neighbours: single and pair position adjustments, cursive attachment,
mark-to-base/mark-to-mark and mark-to-ligature attachment, and nested sequence-lookup
adjustments. Every symbol is file-internal, not part of the exported interface
(plan Step F).

- Application primitives: `kbts__ApplyValueRecord` (add a resolved value record's
  placement and advance to a glyph), `kbts__NextGlyph` (find the next non-skipped
  glyph in either direction), `kbts__AttachGlyph` (attach a child glyph to a parent
  at an anchor, fixing up anti-topological attachments) and
  `kbts__SetLookupOnePastLastGlyph` (track the furthest glyph a lookup touched).
- Cursive-cluster flags: `kbts__cursive_flags` and its get/set helpers, marking the
  start and end glyphs of a cursive connection.
- `kbts__DoSingleAdjustment`: the driver — for the current glyph it resolves
  coverage, walks extension lookups, then dispatches on the GPOS lookup type
  (1 single, 2 pair, 3 cursive, 4/6 mark-to-base/mark-to-mark, 5
  mark-to-ligature, 7/8 sequence lookup), applying the first subtable that matches
  and recursing into nested sequence lookups up to `KBTS_MAX_GPOS_LOOKUP_DEPTH`.
  A local `KBTS__PAIR_SEARCH` macro implements the pair-positioning binary search.

The header (gpos_adjust.h) is declarations-only: it declares the seven helpers and
keeps the `kbts__cursive_flags` typedef/enum; their external-linkage definitions
live in gpos_adjust.cpp, with the `static`/`qor_pp_forceinline` markers dropped per
the Step D de-staticising convention. The block carries no data tables and no
allocation sites.

The TU depends on the GPOS record types and the glyph-class/lookup-flag constants
from font/ttf_tables.h, the unpacked record types and
`kbts__ResolveValueRecord`/`kbts__UnpackLookup` from font/ttf_unpack.h, the
anchor/mark/ligature accessors from font/ttf_access.h, the glyph filtering and GPOS
skip-flag macros from engine/lookup_filter.h, the coverage/class lookups from
font/ttf_classdef.h, the blob table accessor from font/blob.h, the shape scratchpad
and shape-config structs from core/types.h, sequence lookup from
engine/sequence_lookup.h, the shaper tests from engine/script_shaper.h,
`kbts__GposLookupBeginsWithCoverage` from font/ttf_byteswap_tables.h (which pulls in
font/ttf_byteswap.h transitively), and the macros from core/macros.h. It is included
at its extraction point in qor_textshaping.h and must keep compiling.