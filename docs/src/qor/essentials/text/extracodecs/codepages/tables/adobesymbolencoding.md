# adobesymbolencoding.h contract

Generated Adobe Symbol Encoding tables for AdobeSymbolEncodingCodePage.
Never hand-edited; regenerate with
`tools/codepage-tables/gen_codepage_tables.py --family adobesymbolencoding`
from `symbol.txt` (Unicode public MAPPINGS, VENDORS/ADOBE, table v1.0,
2011 July 12 — the Adobe Symbol Encoding source).

The source is **reversed** relative to Format A: field 1 is the Unicode value
and field 2 the Adobe code. The generator inverts it and emits **three**
constexpr arrays:

- `adobesymbolencodingByteToCodePoint` — the `Decode` direction, a 256-entry
  byte-to-code-point array. Zero marks an unmapped byte. For a multi-valued
  byte it holds the **first** Unicode value seen in the source (the first-match
  `Decode` policy); the secondary value is noted in the line comment as
  `[also U+XXXX]`.
- `adobesymbolencodingEncodeCodePoint` and `adobesymbolencodingEncodeByte`
  — the `Encode` direction, two **parallel** arrays sorted by code point that
  together form the inverted code-point-to-byte map covering **every** source
  row. This is what lets `Encode` accept either value of a non-injective byte
  and yield the same byte. `std::pair` is deliberately avoided: its
  user-provided constructors make brace-init in a constexpr `std::array` fail
  to compile under MSVC, so the map is stored as two parallel arrays of
  trivially-copyable types instead (a deviation from a single-array spec).

The source is non-injective: bytes `0x20`, `0x44`, `0x57`, `0x6D` and `0xA4`
each carry two Unicode values, so `Decode` resolves the first match and the
secondary value does not round-trip through `Encode`→`Decode`. Byte `0x00` has
no source entry and stays unmapped. 189 of 256 bytes are mapped from 194 source
rows; no Unicode value appears twice, so the `Encode` map is unambiguous. The
generator hard-checks the row count, the mapped-byte count and the multi-valued
byte set at generation time (a divergence is a hard error, not a silent drop).

Included by exactly one translation unit — adobesymbolencoding.cpp.