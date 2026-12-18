qor_textshaping codec subsystem.

The text-encoding layer extracted from qor_textshaping.h: UTF-8 decode and
encode (kbts_DecodeUtf8 / kbts_EncodeUtf8) and UTF-16 decode
(kbts_DecodeUtf16), which convert between codepoints and their encoded byte
forms. The font name-string lookup (font/name_lookup.h) reads name-table
strings through these codecs. Internal to the module, not part of the exported
interface.