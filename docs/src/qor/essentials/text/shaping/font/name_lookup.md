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

Per plan Step D the definition left the header as an external-linkage definition
in font/name_lookup.cpp. It is public (declared in api.h), so per the
declaration-ownership rule its declaration lives in api.h (the single source for
public declarations) and is not repeated in this subsystem header; the header
therefore declares nothing and keeps an empty namespace block — the twelfth
subsystem header to end up with no declarations, because its only function is
public and it has no internal helpers, typedefs or macros. There is no
de-staticising: the function was already plain in the port (KBTS_EXPORT gone in
Step B). The function-local `static` table `KbtsStringIdToOpenType` travelled
with the definition into the .cpp (it is function-local, so no de-staticising is
needed). The .cpp takes the aggregate prerequisites in ../ form: definitions.h
(the kbts_font_info_string_id / KBTS_FONT_INFO_STRING_ID_* enum, the
kbts_windows_language_id typedef and KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN), api.h
(the public declaration the definition sees, plus kbts_DecodeUtf16 /
kbts_EncodeUtf8), core/macros.h (the kbts_un macro), engine/pipeline.h (needed
transitively by core/types.h — the script_shaper.cpp case), core/types.h
(kbts__ReadU16Unaligned), font/ttf_tables.h (kbts__name / kbts__name_record),
font/blob.h (kbts__BlobTableDataType / KBTS_BLOB_TABLE_ID_NAME) and
font/name_lookup.h. codec/utf.h is not included: its public declarations live in
api.h.

The block depends on content above the extraction point: the `kbts_font`,
`kbts_font_info_string_id` and `kbts_windows_language_id` types and the
`KBTS_FONT_INFO_STRING_ID_*` enum from the public declarations;
`kbts__BlobTableDataType` and `KBTS_BLOB_TABLE_ID_NAME` from font/blob.h; the
`kbts__name` / `kbts__name_record` table types from font/ttf_tables.h;
`kbts__ReadU16Unaligned` from core/types.h; `kbts_DecodeUtf16` / `kbts_EncodeUtf8`
and `KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN` from codec/utf.h and the public
declarations; and the pointer macros from core/macros.h. It is included at its
extraction point in qor_textshaping.h and must keep compiling.