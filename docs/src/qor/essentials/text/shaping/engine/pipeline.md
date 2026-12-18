# engine/pipeline contract

The shaping-pipeline definitions subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It defines what the shaping engine runs per
script and shaper: the internal position/encoding enums the cluster shaper
tracks, the module's OpenType feature-ID space, the operation-kind and pipeline
vocabulary, the per-shaper operation lists, the script-to-shaper property
table, and the feature-tag to feature-ID mapping. Every symbol is
file-internal, not part of the exported interface (plan Step F).

- `kbts__reph_position` / `kbts__reph_encoding`: Arabic reph placement and
  encoding classifications, consumed by the Indic-script property table and the
  cluster shaper's reph handling.
- `kbts__syllabic_position`: Indic syllabic-position classes (pre-base, base,
  post-base, subjoined, final, SMVD) used to track syllable structure while
  shaping Indic clusters.
- `kbts__feature_id` / `KBTS__FEATURE_ID_*`: the internal OpenType feature-ID
  space — `KBTS__FEATURE_ID_UNREGISTERED` plus every registered feature tag,
  bounded by `KBTS__FEATURE_ID_COUNT`, which sizes the feature-set bitmap.
- `kbts__feature_set`: a 64-bits-per-word bitmap of feature IDs, tested and set
  by the feature helpers below the font/engine fragments.
- `kbts__op_kind`, `kbts__feature_stage`, `kbts__op_list`: the pipeline
  vocabulary — the operation kinds the driver dispatches on, the feature stages
  that gate each operation, and the per-shaper pipeline record pairing them.
- `kbts__Ops_*` / `kbts__FeatureStages_*` / `kbts__OpList_*`: the nine
  per-shaper pipelines (Default, Hangul, Arabic with and without Rclt, Indic,
  Khmer, Myanmar, Tibetan, Use), each an operation list plus the feature stages
  selecting its lookups.
- `kbts__script_properties` / `kbts__ScriptProperties`: the script-tag to
  shaper mapping, indexed by `KBTS_SCRIPT_*`, consumed when placing a shape
  config and resolving a run's shaper.
- `kbts__FeatureTagToId`: maps a public `kbts_feature_tag` to its internal
  `kbts__feature_id` (unregistered for unknown tags), used when baking feature
  overrides and iterating font features.

The block depends only on content above the extraction point: the public enums
and type macros (`kbts_script`, `kbts_shaper`, `kbts_feature_tag`,
`KBTS_SCRIPT_COUNT`, `KBTS_SHAPER_*`, `KBTS_FOURCC`) and the
`KBTS__FEATURE_FLAG*` and `KBTS__ARRAY_LENGTH` macros from core/macros.h. It is
consumed below by engine/glyph_storage.h (`kbts__ShaperOpLists` indexes the op
lists) and by the shape-config placement, glyph-config baking and run-shaper
resolution in the main header. It is included at its extraction point in
qor_textshaping.h and must keep compiling.