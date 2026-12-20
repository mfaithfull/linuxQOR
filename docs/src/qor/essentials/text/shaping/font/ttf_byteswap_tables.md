# font/ttf_byteswap_tables contract

The byteswap table-functions subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It byteswaps the common GSUB/GPOS and GDEF table structures in
place through the bounds-checked context from font/ttf_byteswap.h. Every symbol
is file-internal, not part of the exported interface (plan Step F).

- Coverage helpers: `kbts__cover_glyph_result`, `kbts__LookupBeginsWithCoverage`,
  `kbts__GsubLookupBeginsWithCoverage` and `kbts__GposLookupBeginsWithCoverage`
  (all lookup tables except types 5.3, 6.3 and 7 begin with a format/coverage
  pair).
- Feature and table byteswap: `kbts__ByteSwapFeature` (clipping out-of-bounds
  lookup indices), `kbts__ByteSwapGsubGposCommon`, `kbts__ByteSwapLookup`,
  `kbts__ByteSwapCoverage`, `kbts__ByteSwapDevice`, `kbts__ByteSwapAnchor`,
  `kbts__ByteSwapBaseArray` and `kbts__ByteSwapValueRecord`.
- Variation byteswap: `kbts__DeltaSetIndexMapBytesPerEntry`,
  `kbts__DeltaSetIndexMapBitsPerInnerIndex`, `kbts__ByteSwapDeltaSetIndexMap`,
  `kbts__ByteSwapItemVariationStore` (24-bit integers are deliberately not
  byteswapped).
- Mark and chained-rule byteswap: `kbts__ByteSwapMarkArray` and
  `kbts__ByteSwapChainedSequenceRuleSet`.

Per plan Step D the header is declarations-only: the 17 coverage/byteswap helpers
left the header as external-linkage definitions in font/ttf_byteswap_tables.cpp
(the `static`/`qor_pp_forceinline` dropped), and the header keeps the
`kbts__cover_glyph_result` typedef and the four KBTS__DLLIST_* macros. The block
carries no static data tables and no allocation sites; the in-body notes
(the "Except for lookup tables 5.3, 6.3 and 7..." comment, the `@Incomplete`
device note and the byteswap comments) travel with their definitions into the .cpp.

The block depends only on the byteswap context and helpers from font/ttf_byteswap.h,
the table structs and the kbts__item_variation_store_* offset macros from
font/ttf_tables.h, the unpacked types and `kbts__UnpackValueRecord` from
font/ttf_unpack.h, the accessors from font/ttf_access.h, the shaping-table enum
from definitions.h, and the read/write/popcount/DUMP helpers from core/macros.h
and core/types.h; it is included at its extraction point in qor_textshaping.h and
must keep compiling.