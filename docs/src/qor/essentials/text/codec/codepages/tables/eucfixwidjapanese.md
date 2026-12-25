# eucfixwidjapanese.h contract

Generated Extended_UNIX_Code_Fixed_Width_for_Japanese mapping tables for
EUCFixWidJapaneseCodePage. Never hand-edited; regenerate with
tools/codepage-tables/gen_eucfixwidjapanese_tables.py from the three Unicode
public MAPPINGS JIS sources (`JIS0208.TXT`, `JIS0212.TXT`, `JIS0201.TXT`) and the
IANA registry byte definition (`character-sets-1.csv` rows 111–123, CC0).

Two coordinate tables are emitted, both keyed by JIS coordinate and mapped
through the MIB 19 fixed-width framing (each character is two octets):

- `eucfixwidJis0208ToCodePoint` — JIS X 0208, `eucfixwidJis0208CoordinateMin`
  (0x2121) to `eucfixwidJis0208CoordinateMax` (0x7426),
  `eucfixwidJis0208CoordinateCount` (0x5306) entries. Encoded as coordinate +
  0x8080 (lead/trail 0xA1–0xFE, restricted to A0–FF). 6879 mapped positions;
  zero marks an unmapped coordinate.
- `eucfixwidJis0212ToCodePoint` — JIS X 0212, `eucfixwidJis0212CoordinateMin`
  (0x222F) to `eucfixwidJis0212CoordinateMax` (0x6D63),
  `eucfixwidJis0212CoordinateCount` (0x4B35) entries. Reached with 1st byte =
  coord_hi + 0x80 (A0–FF) and 2nd byte = coord_lo **raw** (21–7E) — the X0212
  sub-framing pinned by the plan §10 open item. 6067 mapped positions; zero
  marks an unmapped coordinate.

The half-width katakana block (JIS X 0201, U+FF61–U+FF9F over bytes 0xA1–0xDF)
is **not** a table: it is contiguous, so EUCFixWidJapaneseCodePage
decodes/encodes it arithmetically (code point = byte + 0xFEC0) under the 0x00
lead. The generator verifies this contiguity against `JIS0201.TXT` at generation
time. The registry's coarse katakana trail range (A0–FF) is narrowed by the
codec to the source-defined block 0xA1–0xDF.

The JIS X 0208 and JIS X 0212 code-point sets are disjoint and each mapping is
injective within its table, so the zero entry is an unambiguous unmapped marker
(no source entry maps U+0000). Decode resynchronises on unmapped or ill-formed
sequences rather than guessing a first match.

Included by exactly one translation unit — eucfixwidjapanese.cpp.