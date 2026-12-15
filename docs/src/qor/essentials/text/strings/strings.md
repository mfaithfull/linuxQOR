# strings.h contract

`strings.h` is the umbrella include for the qor string family and the
only sanctioned entry point: `localstring.h` rejects inclusion by any
other path. It defines the family's aliases and fixes their naming.

## Aliases

- `String` is `UTF8String`; `Char` is `String::CharT` (`char8_t`).
- `WindowsString` is `UTF16String`.
- `UCS4String` is `SimpleString<char32_t>`; `UCS2String` is
  `SimpleString<char16_t>`; `ASCIIString` is `SimpleString<char>`.
- `ISOLatin1String` through `ISOLatin4String` are
  `LocalString<char8_t, Mib::ISOLatinN>`.

## Extension contract

- Adding a new character-type specialization to `SimpleString`
  requires declaring its code page with an `encoding_of`
  specialization; without one the type falls back to the primary
  `encoding_of` declaration and reports the wrong encoding.
- `UCS2String` is a code-unit view of UTF-16 text, not a
  codepoint-aware string; `UTF16String` and `UTF8String` are the
  codepoint-aware types.