# obexheaders.h / obexheaders.cpp — OBEX headers

The header model and codec for `qor_obex`. Namespace
`qor::components::protocols::obex`.

## Contract

- A header is identified by its HI byte: the high two bits select the value encoding
  and the low six bits are the identifier, so an unrecognised header still knows its
  own size and can be skipped or re-emitted.
- Four encodings exist. Text and Bytes carry a two-byte length prefix that includes
  the three bytes of HI plus length; OneByte and FourByte carry the quantity inline
  with no prefix. Quantity values are big-endian.
- `ParseHeader` consumes one header from a buffer and returns the bytes consumed,
  zero when the buffer holds fewer bytes than the header declares (the caller must
  supply more), or `(size_t)-1` when the declared length is malformed — shorter than
  the three-byte minimum, or longer than what is available. Well-formed headers,
  known or unknown, are appended to the caller's vector.
- Text is null-terminated UTF-16BE. Only the basic plane is supported: a code unit
  maps directly to `wchar_t` on both platforms, so no surrogate pairing is performed
  and a non-basic-plane string is not representable.
- `AppendHeader` is the inverse and honours the same length-prefix rule, so a parsed
  header re-encodes to the bytes it came from.
- `FindHeader` matches on the full HI byte, encoding bits included, so the same
  identifier under a different encoding is a different header.

## Members

`ObExHeader` holds `hi`, the resolved `encoding`, `text` for the text encoding,
`bytes` for the byte-sequence encoding and `number` for the quantity encodings.
`obexheader` exposes the well-known HI constants and the codec entry points.