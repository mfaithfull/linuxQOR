---
Type: Tool
Scripts:
  - File: tools/codepage-tables/gen_codepage_tables.py
    Usage: "python gen_codepage_tables.py --source <file> --family <isolatin15|euckr> --out <generated header> — all required, no defaults"
    Output: "writes the generated C++ table header to --out; prints entry count, injectivity verdict, coordinate range (euckr), and VERDICT fail=0/1 to stdout"
---

# codepage-tables

## What it does

Emits the generated code page mapping tables under
`src/qor/essentials/text/codec/codepages/tables/` from committed,
licence-checked source files, so codec tables are reproducible offline and
their provenance (CP-6 hard gate) travels with the source, not the header.

Families:

- `isolatin15` — parses the ISO 8859-15 source (Unicode public MAPPINGS
  `8859-15.TXT`), emits a 256-entry byte-to-code-point array. Total and
  injective by construction.
- `euckr` — parses KS X 1001 (`KSX1001.TXT`), emits the coordinate table
  over `euckrKsCoordinateMin`..`euckrKsCoordinateCount` with EUC code =
  KS coordinate + 0x8080. Verifies injectivity (each Unicode value at most
  once) and that no source row maps U+0000, keeping 0 an unambiguous
  unmapped marker.
- `ibm437` — parses the cp437_DOSLatinUS source (`CP437.TXT`, Unicode public
  MAPPINGS VENDORS/MICSFT/PC), emits a 256-entry byte-to-code-point array
  under `src/qor/essentials/text/extracodecs/codepages/tables/`. Byte 0x00
  is excluded (U+0000 collides with the zero unmapped marker); the remaining
  255 entries are injective.
- `adobestandardencoding` / `adobesymbolencoding` — parse the **reversed**
  Adobe sources (`stdenc.txt` / `symbol.txt`, Unicode public MAPPINGS
  VENDORS/ADOBE): field 1 is the Unicode value, field 2 the Adobe code (four
  tab fields, not Format A). The generator inverts the table and emits three
  arrays: `<family>ByteToCodePoint` (256 entries, first-match `Decode` policy,
  zero = unmapped) plus a **parallel pair** `<family>EncodeCodePoint` /
  `<family>EncodeByte` (sorted by code point, covering every source row) for
  the `Encode` direction, so `Encode` accepts either value of a non-injective
  byte and yields the same byte. **Deviation:** a single code-point-to-byte
  array was intended, but `std::pair` brace-init in a constexpr `std::array`
  fails to compile under MSVC (its user-provided constructors), so the Encode
  map is stored as two parallel arrays of trivially-copyable types. The
  multi-valued byte sets (stdenc 0x20/0x2D/0xA4/0xB4/0xC5; symbol
  0x20/0x44/0x57/0x6D/0xA4), the row counts (154 / 194) and the mapped-byte
  counts (149 / 189) are hard-checked at generation time. Byte 0x00 has no
  source entry and stays unmapped; no Unicode value is duplicated.

Generated headers carry GENERATED/provenance/licence headers and a `// doc:`
line pointing at the matching `docs/src/.../codepages/tables/` contract doc;
the doc path is family-aware — extracodecs families (e.g. `ibm437`) point at
`docs/src/qor/essentials/text/extracodecs/codepages/tables/<family>.md`,
codec families keep
`docs/src/qor/essentials/text/codec/codepages/tables/<family>.md`.

## Contract

Required arguments (none may default, per TOOL-FORMAT):

- `--source` — committed source file under `tools/codepage-tables/data/`
  (`character-sets-1.csv`, `8859-15.TXT`, `KSX1001.TXT`).
- `--family` — `isolatin15` or `euckr`; selecting a family fixes the parser,
  the output shape, and the coordinate constants.
- `--out` — generated header to write (overwritten wholesale; never
  hand-edited).

Resolved paths the run writes: only `--out`. Nothing else is written; the
report goes to stdout.

Exit codes: `0` clean (`VERDICT fail=0`); `1` on a parse error, non-
injective mapping, U+0000 collision, or unknown family.

The WHATWG single-byte spike and later CJK/IBM families extend this
generator; new families add a parser + a `docs/src/.../codepages/tables/`
contract doc, not a new script.

## Provenance

Sources committed under `tools/codepage-tables/data/`:
`character-sets-1.csv` (40,898 bytes), `8859-15.TXT` (10,039 bytes),
`KSX1001.TXT` (278,575 bytes), `CP437.TXT` (9,794 bytes) — Unicode, Inc.
public MAPPINGS; licence check recorded 23 Dec 2026 per CP-6, with CP437.TXT
recorded 25 Dec 2026. The reversed Adobe sources `stdenc.txt` (8,143 bytes)
and `symbol.txt` (10,489 bytes) carry the older Unicode terms (1991-2011);
their distribution notice was verified verbatim in the fetched files and
recorded 25 Dec 2026 per CP-6.

Bugs fixed relative to the first draft:

- Builder tuple arity mismatch (name/value pairs were built with the wrong
  field count).
- O(n²) name lookup — replaced with a dict keyed by byte position.
- Name parsing: `parts[2] == "#"` means the remainder of the line is the
  name (`parts[3:]` joined), which the first draft mis-handled.

Validated against the hand-checked positions: ISO-8859-15 € at 0xA4, Š/š at
0xA6/0xA8, Ž/ž at 0xB4/0xB8, Œ/œ at 0xBC/0xBD; EUC-KR U+3000 at KS 0x2121
(EUC 0xA1A1), U+AC00 at KS 0x3021 (EUC 0xB0A1); round-trip exercised by
the four exemplar codec tests (1087/1087 green).