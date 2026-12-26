# adobestandardencoding.h contract

Generated Adobe Standard Encoding tables for AdobeStandardEncodingCodePage.
Never hand-edited; regenerate with
`tools/codepage-tables/gen_codepage_tables.py --family adobestandardencoding`
from `stdenc.txt` (Unicode public MAPPINGS, VENDORS/ADOBE, table v1.0,
2011 July 12 — the Adobe Standard Encoding source).

The source is **reversed** relative to Format A: field 1 is the Unicode value
and field 2 the Adobe code. The generator inverts it and emits **three**
constexpr arrays:

- `adobestandardencodingByteToCodePoint` — the `Decode` direction, a 256-entry
  byte-to-code-point array. Zero marks an unmapped byte. For a multi-valued
  byte it holds the **first** Unicode value seen in the source (the first-match
  `Decode` policy); the secondary value is noted in the line comment as
  `[also U+XXXX]`.
- `adobestandardencodingEncodeCodePoint` and `adobestandardencodingEncodeByte`
  — the `Encode` direction, two **parallel** arrays sorted by code point that
  together form the inverted code-point-to-byte map covering **every** source
  row. This is what lets `Encode` accept either value of a non-injective byte
  and yield the same byte. `std::pair` is deliberately avoided: its
  user-provided constructors make brace-init in a constexpr `std::array` fail
  to compile under MSVC, so the map is stored as two parallel arrays of
  trivially-copyable types instead (a deviation from a single-array spec).

The source is non-injective: bytes `0x20`, `0x2D`, `0xA4`, `0xB4` and `0xC5`
each carry two Unicode values, so `Decode` resolves the first match and the
secondary value does not round-trip through `Encode`→`Decode`. Byte `0x00` has
no source entry and stays unmapped. 149 of 256 bytes are mapped from 154 source
rows; no Unicode value appears twice, so the `Encode` map is unambiguous. The
generator hard-checks the row count, the mapped-byte count and the multi-valued
byte set at generation time (a divergence is a hard error, not a silent drop).

Included by exactly one translation unit — adobestandardencoding.cpp.