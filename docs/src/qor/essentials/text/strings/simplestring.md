# SimpleString contract

`SimpleString<charT>` is an owning, mutable string of fixed-width
characters with a fixed encoding declared by `encoding_of<charT>`. It
wraps `MutableBuffer<charT>`, a copy-on-write buffer that tracks content
with reference counts in its header and footer.

## Ownership

- Copies share the same buffer while it is shared; any write that would
  change shared content reallocates first, so one string's content can
  never change underneath another.
- Moves steal the buffer and leave the source empty.
- `std::basic_string<charT>` constructs by unit copy through the buffer, so
  `ASCIIString`, `UCS2String` and `UCS4String` each accept their own width's
  std string; the copy goes through `MutableBuffer::Write`, so an embedded NUL
  survives.
- `Reset()` clears the length, detaching from shared content when
  needed.
- The buffer is exposed internally (`GetModifiableBufferObject`) so
  `AbstractString::Fill` can reset and rewrite it; the buffer is not
  part of the public API.

## Encoding and access

- `GetEncoding()` reports the code page declared for `charT` (for
  example `char8_t` is UTF-8, `char16_t` is UTF-16, `char32_t` is
  UTF-32); the encoding cannot be changed per instance.
- `Length()`/`size()` count code units.
- `Fill(CharT)` writes the raw code unit repeatedly; `Fill(CodePoint)`
  encodes through the character codec of the declared encoding, so
  filling a UTF-8 string with a code point writes that code point's
  full byte sequence.
- Codec-based operations (`Transcode`, codepoint `Fill`, and anything
  that decodes) require a code page registered for the declared
  encoding. The registry is populated by the text module's
  `ThisModule`; with no code page registered, `GetCodec` throws
  `std::logic_error`.
- `At()`/`operator[]` bounds-check through the buffer and report
  out-of-range through the text error reporter, which is continuable;
  callers must bound indices themselves.
- `ToStdString()` returns the mapped std string type, so `UCS2String`
  (`SimpleString<char16_t>`) yields `std::wstring` where `wchar_t` is
  2 units and `std::u16string` elsewhere; `UCS4String` likewise maps to
  `wchar_t` only where `wchar_t` is 4 units.
- `SimpleString` has no codepoint-aware iterators. `UCS2String` is a
  `SimpleString` over `char16_t`, so its iterators step code units, not
  codepoints; use `UTF16String` for codepoint traversal of UTF-16
  text.