# font/name_lookup contract

Font name-string lookup, extracted verbatim from qor_textshaping.h (plan Step
C). It reads one string out of a loaded font's name table for a given Windows
language id and converts it to UTF-8.

- `kbts_LookupFontString`: public — resolve the font's `name` table, map the
  `kbts_font_info_string_id` onto the OpenType name id (via the
  `KbtsStringIdToOpenType` table, with NONE mapping to 0xFFFF), scan the name
  records for a Windows-platform (platform id 3, encoding id outside the code-page
  range 3..5) record matching the requested language id and name id, then decode
  the stored UTF-16 big-endian string with `kbts_DecodeUtf16`, re-encode each
  codepoint with `kbts_EncodeUtf8`, and copy it into the caller's buffer up to
  `StringCapacity`, returning the number of bytes written.

The block depends on content above the extraction point: the `kbts_font`,
`kbts_font_info_string_id` and `kbts_windows_language_id` types and the
`KBTS_FONT_INFO_STRING_ID_*` enum from the public declarations;
`kbts__BlobTableDataType` and `KBTS_BLOB_TABLE_ID_NAME` from font/blob.h; the
`kbts__name` / `kbts__name_record` table types from font/ttf_tables.h;
`kbts__ReadU16Unaligned` from core/types.h; `kbts_DecodeUtf16` / `kbts_EncodeUtf8`
and `KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN` from codec/utf.h and the public
declarations; and the pointer macros from core/macros.h. It is included at its
extraction point in qor_textshaping.h and must keep compiling.