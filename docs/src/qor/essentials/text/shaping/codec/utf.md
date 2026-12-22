# codec/utf contract

Text-encoding codecs, extracted verbatim from qor_textshaping.h (plan Step C).
They convert between codepoints and their encoded byte forms; the font
name-string lookup (font/name_lookup.h) reads name-table strings through them.

- `kbts_DecodeUtf8`: moved to qor_textsegment (qor_text_plan_3 §4.2 codec bridge) —
  decode one UTF-8 codepoint from a byte buffer, returning the codepoint, a validity flag
  (continuation bytes must match `10xxxxxx` and the sequence must fit within `Length`) and
  the number of source characters consumed. It is defined in segment/break_entry.cpp and
  declared in segment/api.h; it lives in segment until the deferred codec consolidation
  rejoins the family in qor_codec, and shaping re-exports it so call sites resolve it
  unchanged. The bridge must not spread: `kbts_DecodeUtf16` and `kbts_EncodeUtf8` stay here.
- `kbts_EncodeUtf8`: public — encode a codepoint into its 1..4-byte UTF-8 form,
  returning the bytes, their length and a validity flag (0 for codepoints above
  U+10FFFF).
- `kbts_DecodeUtf16`: public — decode one UTF-16 code unit, or a surrogate pair
  when the high unit is in D800..DBFF and a low unit follows, with a
  big-endian flag (`KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN`) that byteswaps each unit
  before use.

The block depends on the `kbts_decode`, `kbts_encode_utf8` and
`kbts_decode_utf16_flags` types and the `KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN` flag
from the public declarations; `kbts__ReadU16Unaligned` from core/types.h; and
`kbts__ByteSwap16`, `KBTS__ZERO` and `KBTS__FOR` from core/macros.h. It is
included at its extraction point in qor_textshaping.h and must keep compiling.