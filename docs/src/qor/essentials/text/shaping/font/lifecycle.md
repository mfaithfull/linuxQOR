# font/lifecycle contract

Font-object lifecycle, extracted verbatim from qor_textshaping.h (plan Step C).
It creates a `kbts_font` from raw bytes — from memory or from a file — and
releases the blob it owns. The load entry points it drives live in font/load.h
and font/blob_place.h; this fragment is the create/release surface on top of
them.

- `kbts_FontFromMemory`: public — build a font from an in-memory file image. Runs
  `kbts_LoadFont` over the data; on NEED_TO_CREATE_BLOB it allocates the load
  state's scratch and output sizes through the given allocator (defaulting to
  `kbts__DefaultAllocator`), calls `kbts_PlaceBlob`, frees the scratch (and the
  output on error), and stamps the allocator onto the returned font so
  `kbts_FreeFont` can release the blob later.
- `kbts_FontFromFile`: public — read a font file through the C runtime's stdio
  (`fopen`/`fseek`/`ftell`/`fread`/`fclose`; D6 keeps the load path stdio-based
  until decomposition), allocate the file image, and delegate to
  `kbts_FontFromMemory`; on success it optionally hands the image and size back
  to the caller, otherwise frees them. Maps open/read/allocate failures to the
  `KBTS_LOAD_FONT_ERROR_*` codes.
- `kbts_FreeFont`: public — free the font's blob through its stored allocator.

The block depends on content above the extraction point: `kbts_LoadFont` and
`kbts_PlaceBlob` (font/load.h and font/blob_place.h, with their public
declarations in the aggregate above); the allocator layer (`kbts__DefaultAllocator`,
`kbts__AllocatorAllocate`/`kbts__AllocatorFree`) from core/allocator.h; the
`kbts_font`, `kbts_load_font_state`, `kbts_load_font_error` types and
`KBTS_LOAD_FONT_ERROR_*` codes from the public declarations; the zero macro from
core/macros.h; and the C runtime's stdio file functions, available transitively
through the module's includes. It is included at its extraction point in
qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

The 3 function bodies moved out of this header into `font/lifecycle.cpp` (added to
QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift driver).
All three are public (declared in api.h:93, 95 and 96), so per the
declaration-ownership rule their declarations live in api.h and are not repeated
here; the header therefore declares nothing and keeps an empty namespace block —
the eighth subsystem header to end up with no declarations (font/glyph_lookup.h,
engine/shape_scratchpad.h, engine/shape_context.h, engine/shape_api.h,
engine/shape_variation.h, font/blob_place.h and font/info.h were the first
seven). There is no de-staticising: all three were already plain in the port
(KBTS_EXPORT gone in Step B). The block carries no static data tables; the two D4
markers travel with the block's two `kbts__DefaultAllocator` fallbacks —
kbts_FontFromMemory (the load state's scratch and output blob buffers are
allocated through the given allocator, which defaults to kbts__DefaultAllocator)
and kbts_FontFromFile (the file image is allocated through the given allocator,
which defaults to kbts__DefaultAllocator). All three signatures are single-line,
so no continuation re-alignment is needed. Step B already removed the reference's
`KB_TEXT_SHAPE_NO_CRT` guard and its `#ifndef _MSC_VER` fopen/fopen_s conditional
(the port uses a plain `fopen`), so the C4996 fopen-deprecation noise re-attributes
to the new .cpp (the same pre-existing warning, no new warnings). The .cpp takes
the aggregate prerequisites in ../ form: definitions.h (the kbts types and the
`KBTS_LOAD_FONT_ERROR_*` codes), api.h (the public declarations the definitions
see — kbts_FontFromMemory, kbts_FontFromFile, kbts_FreeFont, kbts_LoadFont and
kbts_PlaceBlob), core/macros.h (KBTS__ZERO), engine/pipeline.h (kept for
core/types.h's transitive feature-set symbols — the utf.cpp case), core/types.h
(kbts_arena/kbts__arena_block/kbts__arena_lifetime, which core/allocator.h's
declarations reference), core/allocator.h (kbts__DefaultAllocator,
kbts__AllocatorAllocate/kbts__AllocatorFree) and font/lifecycle.h; ucd/tables.h,
segment/classification.h, every font record/unpack/access/byteswap/classdef/
lookup-filter/subtable/blob/script-shaper/glyph-lookup header, engine/iteration.h,
engine/glyph_list.h, engine/glyph_storage.h, engine/shape_scratchpad.h,
engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h,
engine/op_reader.h, core/hash.h, engine/shape_config.h, engine/shape_context.h,
engine/variation.h, engine/context_font.h, engine/glyph_storage_lifecycle.h,
engine/glyph_config.h, engine/shape_api.h, engine/input_codepoints.h,
engine/segmentation.h, engine/shape_input.h, engine/shape_direct.h,
engine/shape_run.h, engine/shape_variation.h, engine/config_cache.h,
engine/run_driver.h, font/load.h, font/matrix.h, font/blob_place.h and
font/info.h are not needed (the declarations and bodies reference no
UCD/classification/record/unpack/accessor/byteswap/classdef/lookup-filter/
subtable/blob/script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/
scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/
shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/
context-font/glyph-storage-lifecycle/glyph-config/shape-api/input-codepoints/
segmentation/shape-input/shape-direct/shape-run/shape-variation/config-cache/
run-driver/font-load/matrix/blob-place/font-info symbols — the script_shaper.cpp
precedent; kbts_LoadFont and kbts_PlaceBlob are public and reached through api.h,
and font/load.h and font/blob_place.h sit after lifecycle.h in the aggregate
order). Verified: both targets compile (the C4996 fopen noise re-attributes to the
new .cpp; no new warnings), the aggregate still compiles, the bodies were diffed
verbatim against the unmodified reference (region Ln 31944-32067; the only
differences are the three KBTS_EXPORT removals, the KB_TEXT_SHAPE_NO_CRT guard
removal, the `#ifndef _MSC_VER` fopen/fopen_s conditional replaced by the plain
`fopen`, and one pre-existing trailing-whitespace normalisation on the blank line
after the kbts_LoadFont call — all intended or pre-existing), and all 20 goldens
match (reference and ported, read-only).