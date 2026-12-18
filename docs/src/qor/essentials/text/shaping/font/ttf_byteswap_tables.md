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

The block depends only on the byteswap context and helpers from font/ttf_byteswap.h,
the table structs from font/ttf_tables.h, the unpacked types and
`kbts__UnpackValueRecord` from font/ttf_unpack.h, the accessors from
font/ttf_access.h, and the read/write/popcount helpers from core/macros.h; it is
included at its extraction point in qor_textshaping.h and must keep compiling.