# font/load contract

Font-file identification and loading, extracted verbatim from qor_textshaping.h
(plan Step C). It covers getting a font from raw bytes: identifying the file
format, selecting the cmap subtable that represents the font's text, parsing the
image into a load state, and testing the load result. Blob construction and the
create/release surface live in font/blob_place.h and font/lifecycle.h.

- `kbts_FontCount`: public — identify the font file by its magic (`ttcf`
  collection, `OTTO`, sfnt 1.0, or an already-built `kbts` blob) and return the
  number of fonts it holds.
- `kbts__SelectCmapSubtable`: file-internal — walk a cmap table's encoding
  records and pick the preferred subtable: format precedence
  (`kbts__CmapFormatPrecedence`), platform-3 tie-break, and format-14 capture.
- `kbts__SelectCmapSubtableFromBlob`: file-internal — resolve the cmap table from
  a blob header and delegate to `kbts__SelectCmapSubtable`.
- `kbts_LoadFont`: public — parse the font image: follow the TTC directory for a
  collection index, walk the sfnt table directory into the load state's table
  slots, count the GSUB/GPOS lookups and subtables, read the maxp glyph count,
  size the glyph-lookup matrices and the bump-allocated blob (scratch/output
  sizes), and attach an already-built `kbts` blob directly (selecting its cmap
  subtable). Reports NEED_TO_CREATE_BLOB or INVALID_FONT.
- `kbts_FontIsValid`: public — the load-result predicate: a font is valid when it
  carries no error and has a blob.

The block depends on content above the extraction point: the on-disk table types
(TTC header, table directory/record, cmap, GSUB/GPOS, maxp) from
font/ttf_tables.h; the blob table accessor `kbts__BlobTableHeaderChecked` from
font/blob.h; the cmap subtable resolver `kbts__GetCmapSubtable` from
font/ttf_access.h; the matrix-indexing helpers from engine/lookup_filter.h; the
bump allocator from engine/glyph_storage.h; the unaligned readers and
`kbts__CmapFormatPrecedence` from core/types.h; the byteswap helpers and pointer
/ loop macros from core/macros.h (with `KBTS_FOURCC` from the aggregate's public
section); `std::alignment_of` from <type_traits>; and the `kbts_font`,
`kbts_load_font_state`, `kbts_load_font_error` types from the public
declarations. It is included at its extraction point in qor_textshaping.h and
must keep compiling.