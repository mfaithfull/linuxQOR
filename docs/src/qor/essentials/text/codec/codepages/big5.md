# Big5CodePage contract

Big5 (MIB 2026) over `char8_t`, class D (self-synchronising multi-byte):
single-byte ASCII (0x01–0x7F identity) plus two-byte sequences (lead
0xA1–0xF9, trail 0x40–0x7E / 0xA1–0xFE, 0x7F never a trail). `Decode`
consumes the whole sequence from `available` via range checks — stateless, no
cross-call state; that is what makes class D fit the unchanged `CodePage`
interface.

IANA name: Big5. MIME name: Big5 (preferred MIME name passed as both).
Aliases: `csBig5`.

The mapping table is generated (tools/codepage-tables; the generated header
carries the Unicode public MAPPINGS source and its recorded licence check).
The source's own header caveat — these are *possible* mappings only and may
not match every product — is recorded in the table provenance header and the
table is used as-is.

## Documented alternative: CP950

The Windows variant of Big5 (CP950, Unicode `…/VENDORS/MICSFT/WINDOWS/CP950.TXT`)
adds the user-defined area on top of the standard set. It is **not
implemented** here — the registry Big5 (MIB 2026) uses the standard set, so
the codec is generated from `BIG5.TXT` only. CP950 is recorded as the
documented alternative for consumers that need the user-defined area.

## Single-byte domain

Big5 is ASCII-compatible. The source table lists **no** single-byte entries,
so the generator emits the structural ASCII identity: bytes 0x01–0x7F map to
themselves (no ASCII substitution — unlike Shift_JIS, where 0x5C is U+00A5
and 0x7E is U+203E). Byte 0x00 would map to U+0000, but U+0000 collides with
the zero unmapped marker, so it is excluded and returns the sentinel;
U+0000 has no encoding.

Bytes 0x80–0xA0 and 0xFA–0xFF are invalid leads: they decode to the sentinel
consuming one unit. Bytes 0xA1–0xF9 are two-byte leads; as a lone byte they
are a truncated sequence and also return the sentinel consuming one unit.

## DBCS quirks (documented, not errors)

- Trail bytes below 0x80 include 0x40–0x7E; the lead disambiguates. The
  invalid trails (0x00–0x3F, 0x7F, 0x80–0xA0, 0xFF) are never valid leads
  (leads are 0xA1–0xF9), so resynchronising at a trail byte is lossless.
- Lead 0xC8 carries **no** entries at all in the source table — the source
  header notes the C6A1–C8FE range is organised differently by the ETEN
  version of Big5. Every 0xC8 pair is an unmapped position: it decodes to the
  sentinel and resynchronises at the trail byte.
- The A1/A2 blocks carry Latin-1 supplement symbols as two-byte codes:
  U+00B7 MIDDLE DOT at 0xA150, U+00A7 SECTION SIGN at 0xA1B1, U+00D7
  MULTIPLICATION SIGN at 0xA1D1, U+00F7 DIVISION SIGN at 0xA1D2, U+00B1
  PLUS-MINUS SIGN at 0xA1D3, U+00A5 YEN SIGN at 0xA244, U+00A2 CENT SIGN at
  0xA246, U+00A3 POUND SIGN at 0xA247, U+00B0 DEGREE SIGN at 0xA258, and
  U+203E OVERLINE at 0xA1C2. These are two-byte encodings, not ASCII.

## Injectivity and the first-match asymmetry

The source maps **7 two-byte codes to U+FFFD REPLACEMENT CHARACTER**
(0xA15A, 0xA1C3, 0xA1C5, 0xA1FE, 0xA240, 0xA2CC, 0xA2CE — the source's own
conflict list: duplicates of other mappings, or characters not in Unicode).
The mapping is therefore **not injective** at U+FFFD: `Encode` resolves
U+FFFD to the **first match, 0xA15A** (ascending lead/trail order); the other
6 codes decode to U+FFFD but are never re-emitted by `Encode`. This is the
documented first-match asymmetry, asserted in the test rather than silently
accepted. Everywhere else the mapping is injective — every other Unicode value
appears at most once — so the round-trip is byte-exact.

## Encode / Decode behaviour

`Encode` returns false for a code point the page does not map and writes
nothing; with too little space for the whole output it also returns false
(leaving `available` and `space` unchanged). Single-byte codes write one unit,
two-byte codes two. `Decode` returns the sentinel 0xFFFD for truncated input
(a lead byte with nothing after it), invalid leads, trails outside the trail
ranges, and unmapped positions or single bytes, consuming one unit to
resynchronise; with no input available it returns 0xFFFD and leaves
`available` unchanged. The 7 U+FFFD codes are the exception: they are mapped
sequences, so they consume **2** units and return U+FFFD (the same value as
the sentinel, but a valid two-byte sequence, not an error).