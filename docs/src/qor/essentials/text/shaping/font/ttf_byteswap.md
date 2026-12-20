# font/ttf_byteswap contract

The bounds-checked byteswap subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It normalises the endianness of font tables in place while tracking
which regions have been read, so a malformed font cannot drive an out-of-bounds
read. Every symbol is file-internal, not part of the exported interface (plan F).

- Context and bounds: `kbts__byteswap_context` (file base/end, error flag, the
  marked-region state) and `kbts__bounds`, with `kbts__BeginBounds` /
  `kbts__EndBounds` to open and close a validated span.
- Marked-region checking: `kbts__check_and_mark_region_result_flags` (and its
  enum), `kbts__AddressIsMarked`, `kbts__SpanIsInBounds`, `kbts__CheckAndMarkRegion`
  and `kbts__MarkOkToReadContext` — the "read-once, in-bounds" guard around table
  reads.
- Checked unpack: `kbts__UnpackChainedSequenceRuleChecked`, a bounds-aware variant
  of the chained-sequence-rule unpack.
- Context-aware byteswap helpers: `kbts__ByteSwapArray16Context`,
  `kbts__ByteSwapArray32Context`, `kbts__ByteSwap16InPlaceContext` and
  `kbts__ByteSwap32InPlaceContext`, which byteswap through the context so each
  access is bounds-checked and recorded.

Per plan Step D the header is declarations-only: the 11 bounds/marking/byteswap
helpers left the header as external-linkage definitions in font/ttf_byteswap.cpp
(the `static` dropped), and the header keeps the `kbts__byteswap_context`,
`kbts__bounds` and `kbts__check_and_mark_region_result_flags` typedefs/enums.
The block carries no static data tables and no allocation sites; the two
"@Incomplete: Make this table-local." notes travel with their definitions into
the .cpp.

The block depends only on the unaligned read/write macros, `kbts__MarkOkToRead`
and `kbts__ByteSwapArray16/32Unchecked` from core/types.h, `kbts_blob_header`
from definitions.h, `kbts__ByteSwap16/32` and `KBTS__POINTER_AFTER` from
core/macros.h, and the table structs from font/ttf_tables.h and
font/ttf_unpack.h; it is included at its extraction point in qor_textshaping.h
and must keep compiling.