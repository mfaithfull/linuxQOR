# engine/input_codepoints contract

Input-codepoint subsystem, extracted verbatim from qor_textshaping.h (plan Step
C). It owns the shaping context's input text: how a flat codepoint index maps
into the context's exponentially-sized input-codepoint blocks, how those blocks
are allocated on demand, how to iterate the input codepoints, and how internal
codepoints are converted to the public `kbts_shape_codepoint` /
`kbts_shape_codepoint2` structs.

- `kbts__input_codepoint_index`: the index triple (block index, in-block index,
  block codepoint count) locating a flat codepoint within the block scheme.
- `kbts__InputCodepointIndex`: file-internal — maps a flat codepoint index to an
  index triple; the first block is a fixed small size
  (`KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB`), later blocks double in size, so
  small inputs do not over-allocate.
- `kbts__InputCodepoint`: file-internal — returns the codepoint at a flat index
  from `Context->InputBlocks`, allocating the block on the PermanentArena via
  `kbts__PushArray` when requested and not yet present (setting
  KBTS_SHAPE_ERROR_OUT_OF_MEMORY if allocation fails).
- `kbts__InputCodepointIterator`: file-internal — sets up a codepoint iterator
  over the half-open range [StartCodepointIndex, OnePastLastCodepointIndex).
- `kbts_ShapeCurrentCodepointsIterator`: public — an iterator over all current
  input codepoints (0 .. InputCodepointCount).
- `kbts__NextInputCodepoint`: file-internal — advances the iterator, rolling over
  to the next block when the current block's codepoints are exhausted.
- `kbts_ShapeCodepointIteratorIsValid`: public — whether the iterator is still
  within its end block.
- `kbts__PublicShapeCodepointFromInternal` / `...FromInternal2`: file-internal —
  copy an internal `kbts__shape_codepoint` into the public `kbts_shape_codepoint`
  / `kbts_shape_codepoint2` (the latter version-checked by its `Size` field),
  resolving the font from the interned context-font info.
- `kbts_ShapeCodepointIteratorNext` / `...Next2`: public — advance the iterator
  and output the next codepoint as `kbts_shape_codepoint` / `kbts_shape_codepoint2`.
- `kbts_ShapeGetShapeCodepoint` / `...2`: public — fetch the codepoint at an
  index as `kbts_shape_codepoint` / `kbts_shape_codepoint2` (zeroing the output
  when the index has no stored codepoint).

The block depends on content above the extraction point: the MSB-position helper
(`kbts__MsbPositionOrZero32`) and zero macro from core/macros.h;
`KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB`, the internal `kbts__shape_codepoint`
type, the interned context-font info and context-font info types from
core/types.h; `kbts__PushArray` from core/allocator.h; the public
`kbts_shape_codepoint`, `kbts_shape_codepoint2` and
`kbts_shape_codepoint_iterator` types and KBTS_SHAPE_ERROR_OUT_OF_MEMORY from
the aggregate public section; the shape-context type; and `std::memset` from the
standard includes. It is included at its extraction point in qor_textshaping.h
and must keep compiling.

## Step D conversion (declarations-only)

The 6 internal helpers (`kbts__InputCodepointIndex`, `kbts__InputCodepoint`,
`kbts__InputCodepointIterator`, `kbts__NextInputCodepoint`,
`kbts__PublicShapeCodepointFromInternal` and
`kbts__PublicShapeCodepointFromInternal2`) left the header as external-linkage
definitions in engine/input_codepoints.cpp (de-staticised: the six `static`
markers drop off); all six are internal (kbts__, none in api.h), so the header
declares them plainly and keeps the `kbts__input_codepoint_index` typedef. The 6
public functions (`kbts_ShapeCurrentCodepointsIterator`,
`kbts_ShapeCodepointIteratorIsValid`, `kbts_ShapeCodepointIteratorNext`,
`kbts_ShapeCodepointIteratorNext2`, `kbts_ShapeGetShapeCodepoint` and
`kbts_ShapeGetShapeCodepoint2`) are declared in api.h (api.h:71-76, the single
source for public declarations), so per the declaration-ownership rule their
declarations are not repeated here; the definitions in input_codepoints.cpp see
them through api.h. The block carries no static data tables; the D4 marker
travels with `kbts__InputCodepoint`'s `kbts__PushArray` call (the block's one
allocation site, where new input-codepoint blocks are allocated through the
context's PermanentArena, whose allocator defaults to kbts__DefaultAllocator —
already marked at kbts_PlaceShapeContext2 in engine/shape_context.cpp). The
.cpp takes the aggregate prerequisites in ../ form: definitions.h, api.h (the
six public declarations the definitions see), core/macros.h (KBTS__ZERO and
kbts__MsbPositionOrZero32), engine/pipeline.h (kept for core/types.h's
transitive feature-set / op-kind symbols — the utf.cpp case), core/types.h (the
kbts__shape_codepoint and kbts__interned_context_font_info types, the full
kbts_shape_context with its InputBlocks array and
KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB), core/allocator.h (kbts__PushArray) and
engine/input_codepoints.h; ucd/tables.h, segment/classification.h, every font/
header and the engine/ headers between pipeline.h and input_codepoints.h
(lookup_filter, script_shaper, glyph_lookup, iteration, glyph_list,
glyph_storage, shape_scratchpad, bucketed_glyphs, glyph_storage_ops,
sequence_lookup, gpos_adjust, shaper_support, gsub_substitution, driver_support,
shaping_ops, cluster, op_reader, hash, shape_config, shape_context, variation,
context_font, glyph_storage_lifecycle, glyph_config and shape_api) are not
needed (the declarations and bodies reference no UCD/classification/font/
glyph-storage/bucketed/sequence-lookup/GPOS/shaper-support/gsub/driver/
shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/
context-font/glyph-storage-lifecycle/glyph-config/shape-api symbols — the
script_shaper.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
by the library and the drift driver). Verified: both targets compile
(input_codepoints.cpp is clean in both; no new warnings), the aggregate still
compiles, the bodies were diffed verbatim against the unmodified reference
(region Ln 27840-28064; the only differences are the six de-staticisings, the
six KBTS_EXPORT removals and the two KBTS_MEMSET->std::memset Step B
substitutions — all intended or pre-existing — plus the added D4 marker), and
all 20 goldens match (reference and ported, read-only).