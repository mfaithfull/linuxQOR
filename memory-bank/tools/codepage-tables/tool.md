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

Both generated headers carry GENERATED/provenance/licence headers and a
`// doc:` line pointing at the matching `docs/src/.../codepages/tables/`
contract doc.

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
`KSX1001.TXT` (278,575 bytes) — Unicode, Inc. public MAPPINGS; licence
check recorded 23 Dec 2026 per CP-6.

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