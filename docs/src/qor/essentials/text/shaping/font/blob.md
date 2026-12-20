# font/blob contract

The font-blob access subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It reaches into the loaded font image and resolves its tables and
glyph classes. Every symbol is file-internal, not part of the exported interface
(plan Step F).

- Blob table access: `kbts__BlobTableData` (returns a table's pointer from the
  `kbts_blob_header`, or null when the table is absent) with the
  `kbts__BlobTableDataType` cast macro; and `kbts__BlobTableHeaderCheckedManualSize`
  (bounds-checked table-header read with an explicit size) with the
  `kbts__BlobTableHeaderChecked` macro.
- Glyph classes: `kbts__GlyphClasses`, which resolves a glyph id's class set for
  the font; consumed by `kbts_CodepointToGlyphId` and the shaper.

Per plan Step D the header is declarations-only: the three helpers left the header
as external-linkage definitions in font/blob.cpp (the `static` dropped), and the
header keeps the two cast macros (`kbts__BlobTableDataType`,
`kbts__BlobTableHeaderChecked`). The block carries no static data tables and no
allocation sites.

The block depends on the blob and glyph-class types from the public declarations
(`kbts_blob_header`, `kbts_blob_table`, `kbts_blob_table_id`,
`kbts_load_font_error`, `kbts_glyph_classes`) in definitions.h/api.h, the
glyph-class enum and `kbts__gdef` from font/ttf_tables.h, the class-definition
resolver `kbts__GlyphClassFromTable` from font/ttf_classdef.h, and the
pointer-offset/zero and unaligned-read macros from core/macros.h and core/types.h;
it is included at its extraction point in qor_textshaping.h and must keep
compiling. The script/shaper classification helpers that follow it in the source
(`kbts__ScriptIsWeak`, `kbts__ShaperRtl`) are shaping concerns and are grouped
with the engine, not here.