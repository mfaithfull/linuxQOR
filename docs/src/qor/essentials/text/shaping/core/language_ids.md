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

The block depends only on the `kbts_language` / `KBTS_LANGUAGE_*` enum and the
`kbts_windows_language_id` typedef / `KBTS_WINDOWS_LANGUAGE_ID_*` enum from the
public declarations; it is included at its extraction point in
qor_textshaping.h and must keep compiling. It is the language-id producer for
the font name-string lookup (font/name_lookup.h).