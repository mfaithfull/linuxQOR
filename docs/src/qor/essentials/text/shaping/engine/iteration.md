# engine/iteration contract

The feature/lookup iteration subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It walks the feature and lookup structure of
the GSUB/GPOS shaping tables during shaping. Every symbol is file-internal,
not part of the exported interface (plan Step F).

- Feature iteration: `kbts__iterate_features` with `kbts__IterateFeatures`
  (starts at the GSUB/GPOS header for the configured language system, given
  the enabled feature set), `kbts__IsValidFeatureIteration` and
  `kbts__NextFeature` (advances to the next enabled feature, tracking its
  tag, id and flag).
- Lookup iteration: `kbts__iterate_lookups` with `kbts__IterateLookups`
  (starts at a feature's lookup list) and `kbts__NextLookup` (advances to the
  next lookup).

The block depends on the shaping-table record types from font/ttf_tables.h,
the feature/lookup accessors from font/ttf_access.h, `kbts__BlobTableDataType`
from font/blob.h, the feature-set helpers (`kbts__ContainsFeature`,
`kbts__FeatureTagToId`) from earlier content in qor_textshaping.h, and the
macros from core/macros.h; it is included at its extraction point in
qor_textshaping.h and must keep compiling.