# engine/variation contract

Font-variation and metrics support, extracted verbatim from qor_textshaping.h
(plan Step C). It owns the fixed-point conversion helpers, the public variation
queries (axis/instance info and variation-vector normalization) and the
MVAR-backed font-metric query, all reading the OpenType variation tables off a
font blob.

- `kbts__Fixed16_16ToFloat`: file-internal — converts a 16.16 fixed-point value
  to float.
- `kbts__Fixed16_16ToFloatFromMemory`: file-internal — copies a possibly
  unaligned 16.16 value out of memory, then converts it.
- `kbts_GetVariationInfo`: public — reads the font's fvar table and reports the
  axis count and instance count (either output pointer may be null).
- `kbts_NormalizeVariationVector`: public — normalizes a caller variation vector
  against the font's fvar axis ranges and, when present, the avar segment maps,
  writing normalized 2.14 fixed-point values. It clamps each input to the axis
  min/max, lerps across the avar position maps, and honours the
  KBTS__VARIATION_NORMALIZATION_COMPATIBILITY path (a macro the port does not
  define, so those branches are inert).
- `kbts__StringIdFromOpenTypeStringId`: file-internal — maps an OpenType
  name-table string ID to the corresponding KBTS font-info string ID.
- `kbts_GetVariationAxisInfo`: public — reads one variation axis (tag, minimum,
  default, maximum, flags and name string ID) from the fvar table.
- `kbts_GetVariationInstance`: public — reads one variation instance (subfamily
  and postscript name string IDs, flags and its coordinate vector) from the fvar
  table.
- `kbts__IsNan32`: forceinline — tests a float for NaN.
- `kbts_FontMetric`: public — looks up the MVAR value record for a metric tag and
  applies the item-variation-store delta using the normalized variation vector;
  when the font has no MVAR it falls back to the static font info (ascent,
  descent, line gap, capital height) via `kbts_GetFontInfo2`.

The block depends on content above the extraction point: the item-variation-store
delta and the 2.14 fixed-point conversions from font/ttf_unpack.h; the blob table
access from font/blob.h; the variation table structures (fvar, avar, mvar,
mvar_value_record, variation_axis_record, instance_record, segment_maps,
axis_value_map, item_variation_store, variation_region_list and fixed16_16) from
font/ttf_tables.h; the unaligned TTF read helpers, `kbts_font` and the
item-variation-store forward declaration from core/types.h; the pointer-offset,
loop, FOURCC and round/floor macros from core/macros.h; and the variation/info
public types (`kbts_variation`, `kbts_variation_axis_info`,
`kbts_variation_instance_info`, `kbts_variation_instance_flags`,
`kbts_font_info2`/`kbts_font_info2_2`), the FVAR/AVAR/MVAR blob-table IDs, the
font-info string-ID constants and the `kbts_GetFontInfo2` declaration from the
aggregate's public section above the extraction point. It is included at its
extraction point in qor_textshaping.h and must keep compiling.