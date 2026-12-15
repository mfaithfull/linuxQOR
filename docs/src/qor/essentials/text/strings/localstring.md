# LocalString contract

`LocalString<C, defaultMib>` is an owning, mutable string with fixed
character width `C` and a per-instance encoding (a `Mib` code page)
stored in the buffer header by `EncodedBuffer`, which extends
`MutableBuffer` with an encoding word that is copied on reallocation.
The character width is fixed by `C`; the encoding is variable and
settable.

## Ownership

- Same copy-on-write ownership as `SimpleString`: copies share the
  buffer until a write forces a real copy; moves steal buffer and
  encoding.
- `Reset()` clears the length.

## Encoding contract

- `defaultMib` is only a template default; an instance's encoding is
  whatever was last set, starting from that default.
- `SetEncoding` relabels the buffer; it does not transcode. The caller
  guarantees that the declared `Mib` matches the bytes actually held —
  a `LocalString` is a claim about its bytes, not a conversion.
- `GetEncoding()` reports the instance's `Mib`.
- Choose `C` to match the locale's character width — the folder
  guidance suggests `char8_t` for European locales and `char16_t` for
  CJK locales. The class does not validate that choice.

## Inclusion and aliases

- `localstring.h` must be included through `strings.h`; a direct
  include is rejected by a guard in the header.
- `strings.h` defines `ISOLatin1String` through `ISOLatin4String` as
  `LocalString<char8_t, Mib::ISOLatinN>` for the four ISO/IEC 8859
  code pages.
- `size()` counts code units; iterators are raw over `C`.