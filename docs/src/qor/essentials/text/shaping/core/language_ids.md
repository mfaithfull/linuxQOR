# core/language_ids contract

Language metadata, extracted verbatim from qor_textshaping.h (plan Step C). It
maps the ported language enumeration onto the Windows language identifiers used
when reading a font's name table.

- `kbts_WindowsIdsForLanguage`: public — given a `kbts_language`, fill the
  caller's `kbts_windows_language_id` array (up to `IdCapacity` entries) with the
  Windows language IDs for that language and return how many were written. The
  mapping is a per-language switch over the `KBTS_LANGUAGE_*` /
  `KBTS_WINDOWS_LANGUAGE_ID_*` enums, with the multi-id languages (Arabic,
  English, French, German, Serbian, Spanish, Mongolian, and the CASE1..CASE5
  macro-driven families) listing their region variants in priority order.

Per plan Step D the definition left the header as an external-linkage definition
in core/language_ids.cpp. It is public (declared in api.h), so per the
declaration-ownership rule its declaration lives in api.h (the single source for
public declarations) and is not repeated in this subsystem header; the header
therefore declares nothing and keeps an empty namespace block — the eleventh
subsystem header to end up with no declarations, because its only function is
public and it has no internal helpers, typedefs or macros. There is no
de-staticising: the function was already plain in the port (KBTS_EXPORT gone in
Step B). The block carries no static data tables and no allocation sites (the
KBTS__CASE1..5 macros are function-local and the ids array is caller-supplied).
The .cpp takes the aggregate prerequisites in ../ form: definitions.h (the
kbts_language / KBTS_LANGUAGE_* enum and the kbts_windows_language_id typedef /
KBTS_WINDOWS_LANGUAGE_ID_* enum), api.h (the public declaration the definition
sees) and core/language_ids.h; core/macros.h, engine/pipeline.h, core/types.h,
ucd/tables.h, segment/classification.h, every font/ and engine/ header and the
later codec/ and font/ headers are not needed (the body references no
pipeline/config/font/glyph-storage/UCD/classification symbols — the
script_shaper.cpp precedent).

The block depends only on the `kbts_language` / `KBTS_LANGUAGE_*` enum and the
`kbts_windows_language_id` typedef / `KBTS_WINDOWS_LANGUAGE_ID_*` enum from the
public declarations; it is included at its extraction point in
qor_textshaping.h and must keep compiling. It is the language-id producer for
the font name-string lookup (font/name_lookup.h).