# eucjp.h contract

Generated EUC-JP mapping tables for EUCJPCodePage. Never hand-edited;
regenerate with tools/codepage-tables/gen_eucjp_tables.py from the three Unicode
public MAPPINGS JIS sources (`JIS0208.TXT`, `JIS0212.TXT`, `JIS0201.TXT`).

Two coordinate tables are emitted, both keyed by JIS coordinate and mapped
through the EUC framing (coordinate + 0x8080):

- `eucjpJis0208ToCodePoint` — JIS X 0208, `eucjpJis0208CoordinateMin` (0x2121)
  to `eucjpJis0208CoordinateMax` (0x7426), `eucjpJis0208CoordinateCount`
  (0x5306) entries. Lead/trail = coordinate + 0x8080 (0xA1–0xFE). 6879 mapped
  positions; zero marks an unmapped coordinate.
- `eucjpJis0212ToCodePoint` — JIS X 0212, `eucjpJis0212CoordinateMin` (0x222F)
  to `eucjpJis0212CoordinateMax` (0x6D63), `eucjpJis0212CoordinateCount`
  (0x4B35) entries. Reached via the SS3 (0x8F) prefix: 0x8F + coordinate +
  0x8080 for both bytes. 6067 mapped positions; zero marks an unmapped
  coordinate.

The half-width katakana block (JIS X 0201, U+FF61–U+FF9F over bytes 0xA1–0xDF)
is **not** a table: it is contiguous, so EUCJPCodePage decodes/encodes it
arithmetically (code point = byte + 0xFEC0). The generator verifies this
contiguity against `JIS0201.TXT` at generation time.

The JIS X 0208 and JIS X 0212 code-point sets are disjoint and each mapping is
injective within its table, so the zero entry is an unambiguous unmapped marker
(no source entry maps U+0000). Decode resynchronises on unmapped or ill-formed
sequences rather than guessing a first match.

Included by exactly one translation unit — eucjp.cpp.