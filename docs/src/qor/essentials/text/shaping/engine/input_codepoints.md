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