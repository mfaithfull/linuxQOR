qor_textshaping codec subsystem.

The text-encoding layer: UTF-8 decode and encode (TS_DecodeUtf8 / TS_EncodeUtf8) and UTF-16 decode
(TS_DecodeUtf16), which convert between codepoints and their encoded byte forms (codec/utf.h/.cpp). The font name-string lookup (font/name_lookup.h) reads name-table strings through these codecs. Internal to the module, not part of the exported interface.
