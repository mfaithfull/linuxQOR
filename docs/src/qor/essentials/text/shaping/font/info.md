# font/info contract

Font inspection API, extracted verbatim from qor_textshaping.h (plan Step C). It
reads the loaded font blob and reports its metrics and name strings.

- `kbts_GetFontInfo2`: public — fill a versioned `kbts_font_info2` (the caller's
  size field selects the version) from the font's tables: OS/2 typo metrics
  (ascent/descent/line gap) with an hhea fallback, head units-per-em and
  bounding box, the name table's string records mapped onto the
  `KBTS_FONT_INFO_STRING_ID_*` slots (typographic family/subfamily falling back
  to family/subfamily), and the OS/2 weight/width/style classification. Guarded
  by `kbts_FontIsValid` (font/load.h).
- `kbts_GetFontInfo`: public — legacy wrapper: fill a `kbts_font_info2`, then
  copy the string pointers into the older `kbts_font_info` layout.

The block depends on content above the extraction point: `kbts_FontIsValid` from
font/load.h; the blob table accessor macro `kbts__BlobTableDataType` from
font/blob.h; the unaligned readers from core/types.h; the name/os2/hea/head
table types from font/ttf_tables.h; the `kbts_font`, `kbts_font_info`,
`kbts_font_info2*` types and the string-id, weight, width and style-flag enums
from the public declarations (the OS/2 selection flags from font/ttf_tables.h);
the pointer/loop macros from core/macros.h; and `std::memset`/`std::memcpy` from
<cstring>. It is included at its extraction point in qor_textshaping.h and must
keep compiling.

## Step D conversion (declarations-only)

The 2 function bodies moved out of this header into `font/info.cpp` (added to
QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift driver).
Both are public (declared in api.h:102-103), so per the declaration-ownership
rule their declarations live in api.h and are not repeated here; the header
therefore declares nothing and keeps an empty namespace block — the seventh
subsystem header to end up with no declarations (font/glyph_lookup.h,
engine/shape_scratchpad.h, engine/shape_context.h, engine/shape_api.h,
engine/shape_variation.h and font/blob_place.h were the first six). There is no
de-staticising: both functions were already plain in the port (KBTS_EXPORT gone
in Step B). The block carries no static data tables and no allocation sites: the
functions fill the caller-supplied `kbts_font_info2`/`kbts_font_info` in place
(`std::memset`/`std::memcpy` are not allocation), and the font-invalid path is an
error path. The in-body note ("@Incomplete: Support vhea, too.") travels verbatim
with kbts_GetFontInfo2's definition. Both signatures are single-line, so no
continuation re-alignment is needed. The .cpp takes the aggregate prerequisites
in ../ form: definitions.h (the kbts types, the blob-table IDs, the
`kbts_blob_header` type and the string-id/weight/width/style-flag enums), api.h
(the public declarations the definitions see — kbts_GetFontInfo2,
kbts_GetFontInfo and kbts_FontIsValid), core/macros.h (KBTS__FOR,
KBTS__POINTER_OFFSET/AFTER), engine/pipeline.h (kept for core/types.h's
transitive feature-set symbols — the utf.cpp case), core/types.h
(kbts__ReadS16Unaligned/kbts__ReadU16Unaligned), font/ttf_tables.h (the
name/os2/hea/head record types, kbts__name_record and the OS/2 selection flags)
and font/blob.h (the kbts__BlobTableDataType macro) plus font/info.h;
ucd/tables.h, segment/classification.h, font/ttf_unpack.h, font/ttf_access.h,
font/ttf_byteswap.h, font/ttf_byteswap_tables.h, font/ttf_classdef.h,
engine/lookup_filter.h, font/ttf_byteswap_subtables.h, engine/script_shaper.h,
font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h,
engine/glyph_storage.h, core/allocator.h, engine/shape_scratchpad.h,
engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h,
engine/op_reader.h, core/hash.h, engine/shape_config.h, engine/shape_context.h,
engine/variation.h, engine/context_font.h, engine/glyph_storage_lifecycle.h,
engine/glyph_config.h, engine/shape_api.h, engine/input_codepoints.h,
engine/segmentation.h, engine/shape_input.h, engine/shape_direct.h,
engine/shape_run.h, engine/shape_variation.h, engine/config_cache.h,
engine/run_driver.h, font/load.h, font/matrix.h and font/blob_place.h are not
needed (the declarations and bodies reference no UCD/classification/unpack/
accessor/byteswap/classdef/lookup-filter/subtable/script-shaper/glyph-lookup/
iteration/glyph-list/glyph-storage/allocator/scratchpad/bucketed/storage-ops/
sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/
hash/shape-config/shape-context/variation/context-font/glyph-storage-lifecycle/
glyph-config/shape-api/input-codepoints/segmentation/shape-input/shape-direct/
shape-run/shape-variation/config-cache/run-driver/font-load/matrix/blob-place
symbols — the script_shaper.cpp precedent; kbts_FontIsValid is public and reached
through api.h, and font/load.h sits after info.h in the aggregate order).
Verified: both targets compile (info.cpp is clean in both; no new warnings), the
aggregate still compiles, the bodies were diffed verbatim against the unmodified
reference (region Ln 31765-31942, 178 lines; the only differences are the two
KBTS_EXPORT removals, the KBTS_MEMSET -> std::memset and KBTS_MEMCPY ->
std::memcpy Step B substitutions, the two KBTS__FALLTHROUGH -> [[fallthrough]]
Step B substitutions and one pre-existing trailing-whitespace normalisation on
the `KBTS_FONT_STYLE_FLAG_REGULAR` line — all intended or pre-existing), and all
20 goldens match (reference and ported, read-only).