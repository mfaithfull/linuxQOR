# font/info contract

Font inspection API, extracted verbatim from qor_textshaping.h (plan Step C). It
reads the loaded font blob and reports its metrics and name strings.

- `kbts_GetFontInfo2`: public — fill a versioned `kbts_font_info2` (the caller's
  size field selects the version) from the font's tables: OS/2 typo metrics
  (ascent/descent/line gap) with an hhea fallback, head units-per-em and
  bounding box, the name table's string records mapped onto the
  `KBTS_FONT_INFO_STRING_ID_*` slots (typographic family/subfamily falling back
  to family/subfamily), and the OS/2 weight/width/style classification. Guarded
  by `kbts_FontIsValid` (font/load.h).
- `kbts_GetFontInfo`: public — legacy wrapper: fill a `kbts_font_info2`, then
  copy the string pointers into the older `kbts_font_info` layout.

The block depends on content above the extraction point: `kbts_FontIsValid` from
font/load.h; the blob table accessor macro `kbts__BlobTableDataType` from
font/blob.h; the unaligned readers from core/types.h; the name/os2/hea/head
table types from font/ttf_tables.h; the `kbts_font`, `kbts_font_info`,
`kbts_font_info2*` types and the string-id, weight, width and style-flag enums
from the public declarations (the OS/2 selection flags from font/ttf_tables.h);
the pointer/loop macros from core/macros.h; and `std::memset`/`std::memcpy` from
<cstring>. It is included at its extraction point in qor_textshaping.h and must
keep compiling.