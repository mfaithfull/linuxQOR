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

The block depends only on the blob and glyph-class types from the public
declarations (`kbts_blob_header`, `kbts_blob_table`, `kbts_blob_table_id`,
`kbts_load_font_error`, `kbts_glyph_classes`) and the pointer-offset macros from
core/macros.h; it is included at its extraction point in qor_textshaping.h and
must keep compiling. The script/shaper classification helpers that follow it in
the source (`kbts__ScriptIsWeak`, `kbts__ShaperRtl`) are shaping concerns and are
grouped with the engine, not here.