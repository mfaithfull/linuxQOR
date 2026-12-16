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
- The mapped std string (`std_string_char_for<C>::type`, e.g. `std::string`
  for `char8_t`) constructs by unit copy with the instance encoding taken
  from the argument. The buffer is allocated before `SetEncoding` so the
  encoding word lands in the header, and a reallocation during the copy
  preserves it through `HeaderOnCopy`, so the declared code page survives
  the copy.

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
- `LocalString` declares no conversion operator of its own; the implicit
  conversion to the mapped std string comes from `AbstractString`, so
  `ISOLatin1String` converts to `std::string`. A duplicate here would hide
  the base operator and, being ill-formed for the mapped type, leave the
  family with no working conversion at all.