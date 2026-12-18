# font/blob_place contract

Blob placement, extracted verbatim from qor_textshaping.h (plan Step C). It is
the tail of the font-load path: given the load state produced by `kbts_LoadFont`
(font/load.h), it builds the `kbts` font blob the shaper works against.

- `kbts_PlaceBlob`: public — place the loaded font into caller scratch/output
  memory. It bump-allocates the `kbts_blob_header` plus every recorded table
  into the output memory (copying the table bytes from the source image), stamps
  the header (magic, version, lookup counts), then byteswaps the copied tables
  in place under the bounds-checked byteswap context: head, cmap (including the
  cmap-14 UVS records), GDEF, hhea/vhea, hmtx/vmtx, maxp, OS/2, name, fvar,
  avar, HVAR/VVAR and MVAR, and the GSUB/GPOS lookup tables. As it walks the
  substitution rules it selects the preferred cmap subtable
  (`kbts__SelectCmapSubtable`, font/load.h) and marks the glyph-lookup and
  glyph-lookup-subtable matrices (`kbts__MarkMatrixCoverage` /
  `kbts__MarkMatrixClassDef`, font/matrix.h), recording the GPOS lookup-index
  offset and the matrix offsets on the header. On failure it clears the blob and
  reports the load-error code.

The block depends on content above the extraction point: the bump allocator from
engine/glyph_storage.h; the byteswap context, bounds tracking and in-place
byteswap helpers from font/ttf_byteswap.h and font/ttf_byteswap_tables.h; the
blob table accessors from font/blob.h; the on-disk table and substitution-record
types from font/ttf_tables.h; `kbts__SelectCmapSubtable` from font/load.h and
the matrix-marking helpers from font/matrix.h; the pointer/loop macros and
fixed-width type macros from core/macros.h; `std::memset`/`std::memcpy` from
<cstring>; and the `kbts_font`, `kbts_load_font_state`, `kbts_load_font_error`
types and blob constants from the public declarations. It is included at its
extraction point in qor_textshaping.h and must keep compiling.