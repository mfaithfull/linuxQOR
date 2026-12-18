# font/ttf_byteswap_subtables contract

The subtable-byteswap subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It byteswaps the GSUB/GPOS lookup subtables and the chained
sequence-context subtable in place through the bounds-checked context. Every
symbol is file-internal, not part of the exported interface (plan Step F).

- `kbts__DumpCoverage` — debug dump of a coverage table, gated by `KBTS_DUMP`.
- `kbts__ByteSwapChainedSequenceContextSubtable` — byteswaps a chained
  sequence-context subtable (with class-definition dumps under `KBTS_DUMP`).
- `kbts__ByteSwapGsubLookupSubtable` — byteswaps a GSUB lookup subtable across
  the single/multiple/alternate/ligature/extension/reverse-chain substitution
  formats, with per-format dumps under `KBTS_DUMP`.
- `kbts__ByteSwapGposLookupSubtable` — byteswaps a GPOS lookup subtable across
  the single/pair/cursive/entry-exit/mark-to-base/mark-to-ligature/extension
  adjustment formats (case 9 recurses into the extension's target lookup).

The block depends only on the byteswap context/helpers from font/ttf_byteswap.h,
the table byteswap functions and coverage helpers from font/ttf_byteswap_tables.h,
the class-definition helpers from font/ttf_classdef.h, the table structs from
font/ttf_tables.h, and the read/write/popcount and `KBTS_DUMP`/`KBTS_DUMPF`
macros from core/macros.h; it is included at its extraction point in
qor_textshaping.h and must keep compiling.