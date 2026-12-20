# font/ttf_access contract

The OpenType table-access subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It resolves the raw records in font/ttf_tables.h into typed
pointers the shaper walks, and resolves mark/anchor positions. Every symbol is
file-internal, not part of the exported interface (plan Step F).

- Script/langsys/feature accessors: `kbts__GetScript`, `kbts__GetDefaultLangsys`,
  `kbts__GetLangsys`, `kbts__GetFeature`.
- Lookup accessors: `kbts__GetLookupList`, `kbts__GetLookup`,
  `kbts__GetCmapSubtable`.
- Substitution rule accessors: `kbts__GetSequenceRuleSet`/`kbts__GetSequenceRule`,
  `kbts__GetClassSequenceRuleSet`/`kbts__GetClassSequenceRule`,
  `kbts__GetChainedSequenceRuleSet`/`kbts__GetChainedSequenceRule`,
  `kbts__GetChainedClassSequenceRuleSet`/`kbts__GetChainedClassSequenceRule`
  (class-definition tables may legitimately yield an out-of-bounds glyph class).
- GSUB/GPOS record accessors: `kbts__GetSequence`, `kbts__GetAlternateSet`,
  `kbts__GetLigatureSet`/`kbts__GetLigature`.
- Mark/anchor accessors: `kbts__GetMarkRecord`, `kbts__GetLigatureAttach`,
  `kbts__GetLigatureAttachAnchor`, `kbts__GetMarkInfo` with the `kbts__mark_info`
  type, and `kbts__ResolveAnchorXy` (resolves an anchor's X/Y, applying device
  variations through the scratchpad's item variation store).

Per plan Step D the header is declarations-only: the 24 accessors left the
header as external-linkage definitions in font/ttf_access.cpp (the `static`
dropped), and the `kbts__mark_info` typedef stays in the header. The block
carries no data tables and no allocation sites.

The block depends only on the table structs from font/ttf_tables.h, the pointer
types and `kbts__ResolveDevice` from font/ttf_unpack.h, the unaligned-read macros
and `kbts__Round32` from core/macros.h, and `kbts_shape_scratchpad`; it is
included at its extraction point in qor_textshaping.h and must keep compiling.