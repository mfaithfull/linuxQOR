# font/ttf_classdef contract

The class-definition and sequence-context subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It handles OpenType class definition tables and
byteswaps the sequence-context subtables that consume them. Every symbol is
file-internal, not part of the exported interface (plan Step F).

- Class definition tables: `kbts__DumpClassDefinition` (debug dump, gated by
  `KBTS_DUMP`), `kbts__ByteSwapClassDefinition` and `kbts__GlyphClassFromTable`
  with `kbts__glyph_class_from_table_result`. A ClassDef assigns glyphs into
  classes from Class 1 up; unassigned glyphs fall into class 0, so the class value
  can be recovered by subtracting 1.
- Coverage lookup: `kbts__CoverGlyph` — finds a glyph's index in a coverage table.
- Sequence-context byteswap: `kbts__ByteSwapSequenceContextSubtable`, handling
  sequence context formats 1, 2 and 3 (the format-2 path walks class sequence rule
  sets and dumps them under `KBTS_DUMP`).

The block depends only on the byteswap context/helpers from font/ttf_byteswap.h,
the coverage byteswap from font/ttf_byteswap_tables.h, the rule accessors from
font/ttf_access.h, and the read helpers and `KBTS_DUMP`/`KBTS_DUMPF` macros from
core/macros.h; it is included at its extraction point in qor_textshaping.h and
must keep compiling.