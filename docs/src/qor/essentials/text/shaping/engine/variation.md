# engine/variation contract

Font-variation and metrics support, extracted verbatim from qor_textshaping.h
(plan Step C) and decomposed into a declarations-only header plus its TU (plan
Step D). It owns the fixed-point conversion helpers, the public variation
queries (axis/instance info and variation-vector normalization) and the
MVAR-backed font-metric query, all reading the OpenType variation tables off a
font blob.

- `kbts__Fixed16_16ToFloat`: internal — converts a 16.16 fixed-point value
  to float.
- `kbts__Fixed16_16ToFloatFromMemory`: internal — copies a possibly
  unaligned 16.16 value out of memory, then converts it.
- `kbts_GetVariationInfo`: public — reads the font's fvar table and reports the
  axis count and instance count (either output pointer may be null).
- `kbts_NormalizeVariationVector`: public — normalizes a caller variation vector
  against the font's fvar axis ranges and, when present, the avar segment maps,
  writing normalized 2.14 fixed-point values. It clamps each input to the axis
  min/max, lerps across the avar position maps, and honours the
  KBTS__VARIATION_NORMALIZATION_COMPATIBILITY path — a macro both the original
  (kb_text_shape.h) and the port (core/macros.h) define unconditionally, so the
  compatibility branch is active in both.
- `kbts__StringIdFromOpenTypeStringId`: internal — maps an OpenType
  name-table string ID to the corresponding KBTS font-info string ID.
- `kbts_GetVariationAxisInfo`: public — reads one variation axis (tag, minimum,
  default, maximum, flags and name string ID) from the fvar table.
- `kbts_GetVariationInstance`: public — reads one variation instance (subfamily
  and postscript name string IDs, flags and its coordinate vector) from the fvar
  table.
- `kbts__IsNan32`: internal — tests a float for NaN.
- `kbts_FontMetric`: public — looks up the MVAR value record for a metric tag and
  applies the item-variation-store delta using the normalized variation vector;
  when the font has no MVAR it falls back to the static font info (ascent,
  descent, line gap, capital height) via `kbts_GetFontInfo2`.

Per plan Step D the header is declarations-only: the four internal helpers are
declared here (de-staticised/de-inlined — the three `static` markers and the
`qor_pp_forceinline` marker on `kbts__IsNan32` drop off), and the five public
functions are declared in api.h (the single source for public declarations) and
are not repeated here. `kbts_GetVariationInfo` and `kbts_NormalizeVariationVector`
were already declared in api.h; `kbts_GetVariationAxisInfo`,
`kbts_GetVariationInstance` and `kbts_FontMetric` were `KBTS_EXPORT` in the
original but had no declaration anywhere in the port, and are added to api.h so
the definitions in variation.cpp see them and the `kbts_GetVariationAxisInfo`
call in engine/context_font.h keeps a visible declaration now that variation.h
no longer defines it. The block carries no static data tables — the string-ID
mapping is a function-local table inside `kbts__StringIdFromOpenTypeStringId`
and travels with its definition — and no allocation sites.

The TU takes only the prerequisites its declarations and body reach, in aggregate
order: definitions.h (the kbts types, KBTS_FOURCC, the FVAR/AVAR/MVAR
blob-table IDs, the font-info string-ID constants, the variation-instance flags
and the variation/info public types), api.h (the public declarations the
definitions see, plus `kbts_GetFontInfo2` for `kbts_FontMetric`'s fallback),
core/macros.h (KBTS__FOR, KBTS__POINTER_OFFSET/POINTER_AFTER,
kbts__Round32/kbts__Floor32 and KBTS__VARIATION_NORMALIZATION_COMPATIBILITY),
engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
utf.cpp case), core/types.h (the unaligned read helpers, `kbts_font` and the
item-variation-store forward declaration), font/ttf_tables.h (the variation
table structures — fvar, avar, mvar, mvar_value_record, variation_axis_record,
instance_record, segment_maps, axis_value_map, item_variation_store,
variation_region_list and fixed16_16 — plus the item-variation-store
pointer-offset macros), font/ttf_unpack.h (`kbts__ItemVariationStoreDelta`,
`kbts__FloatToFixed2_14`, `kbts__Fixed2_14ToFloat`), font/blob.h
(`kbts__BlobTableDataType`) and engine/variation.h itself. ucd/tables.h,
segment/classification.h, font/ttf_access.h, font/ttf_byteswap.h,
font/ttf_byteswap_tables.h, font/ttf_classdef.h, engine/lookup_filter.h,
font/ttf_byteswap_subtables.h, engine/script_shaper.h, font/glyph_lookup.h,
engine/iteration.h, engine/glyph_list.h, engine/glyph_storage.h,
core/allocator.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h,
engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h, core/hash.h,
engine/shape_config.h and engine/shape_context.h are not needed (the
declarations and bodies reference no UCD/classification/accessor/byteswap/
classdef/lookup-filter/subtable/script-shaper/glyph-lookup/iteration/glyph-list/
glyph-storage/allocator/scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/
shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/
shape-context symbols — the script_shaper.cpp precedent). It is included at its
extraction point in qor_textshaping.h and must keep compiling.