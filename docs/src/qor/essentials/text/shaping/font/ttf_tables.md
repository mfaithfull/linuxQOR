# font/ttf_tables contract

The OpenType/TTF table structure subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It holds the raw on-disk table records the
shaper reads a font through, plus the glyph-class and lookup-flag constants.
Every symbol is file-internal, not part of the exported interface (plan Step F).

- Constants: `KBTS__GLYPH_CLASS_*` (base/ligature/mark/component), the
  `KBTS__LOOKUP_FLAG_*` set, and the anonymous format enums for the table types.
- sfnt containers: `kbts__ttc_header`, `kbts__table_directory`,
  `kbts__table_record`.
- cmap: `kbts__cmap`, `kbts__encoding_record`, `kbts__cmap_0/2/4/6/12_13/14`,
  `kbts__sub_header`, `kbts__sequential_map_group`, `kbts__variation_selector`,
  `kbts__default_uvs`/`kbts__non_default_uvs`/`kbts__uvs_mapping`,
  `kbts__unicode_range`.
- GSUB/GPOS: `kbts__gsub_gpos`, the single/multiple/alternate/ligature/extension
  and reverse-chain substitution records, the sequence/class/chained-sequence
  rule sets and contexts, `kbts__device`, `kbts__coverage`, `kbts__range_record`,
  `kbts__class_definition_1/2`, `kbts__class_range_record`.
- GDEF/mark: `kbts__gdef`, `kbts__anchor`, `kbts__mark_record`/`kbts__mark_array`,
  `kbts__mark_glyph_sets`, `kbts__ligature_attach`/`kbts__ligature_array`,
  `kbts__mark_to_base_attachment`/`kbts__mark_to_ligature_attachment`.
- GPOS adjustments: `kbts__single_adjustment_1/2`, `kbts__pair_value_record`,
  `kbts__pair_set`, `kbts__pair_adjustment_1/2`, `kbts__entry_exit`,
  `kbts__cursive_attachment`, `kbts__base_array`, `kbts__long_mtx`.
- Font-wide tables: `kbts__head`, `kbts__hea`, `kbts__os2`, `kbts__name`/
  `kbts__name_record`/`kbts__lang_tag_record`.
- Variations: `kbts__fvar`, `kbts__avar`, `kbts__segment_maps`,
  `kbts__axis_value_map`, `kbts__hvar_vvar_common`, `kbts__vvar`, `kbts__mvar`,
  `kbts__mvar_value_record`, `kbts__delta_set_index_map`,
  `kbts__variation_region_list`, `kbts__region_axis_coordinates`,
  `kbts__item_variation_store`/`kbts__item_variation_data`,
  `kbts__feature_variations`/`kbts__feature_variation_record`/`kbts__condition_set`/
  `kbts__condition_1`/`kbts__feature_table_substitution(_record)`,
  `kbts__maxp`.

The struct records are packed (`#pragma pack(push, 1)` … `#pragma pack(pop)`),
mirroring the on-disk layout; one record notes the pack does not apply to it. The
block is a guarded transformation of the original (plan D7); it is included at its
extraction point in qor_textshaping.h and must keep compiling. It depends only on
the fixed-width `kbts_*` types from core/macros.h, so it is self-contained apart
from that. It carries no bodies — no functions, no data tables, no allocation
sites, only enums, the packed struct typedefs and the three
`kbts__item_variation_store_*` pointer-offset macros — so per plan Step D it needs
no `.cpp`: it is already declarations-only, which is the exception the plan names
for `definitions.h`/`api.h`. It is the first extracted subsystem header the
bodyless exception applies to.