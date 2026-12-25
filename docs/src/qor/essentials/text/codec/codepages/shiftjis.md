# ShiftJISCodePage contract

Shift_JIS (MIB 17) over `char8_t`, class D (self-synchronising multi-byte):
single-byte characters (0x20–0x7E ASCII, 0xA1–0xDF half-width katakana) plus
two-byte sequences (lead 0x81–0x9F / 0xE0–0xFC, trail 0x40–0x7E / 0x80–0xFC,
0x7F never a trail). `Decode` consumes the whole sequence from `available` via
range checks — stateless, no cross-call state; that is what makes class D fit
the unchanged `CodePage` interface.

IANA name: Shift_JIS. MIME name: Shift_JIS. Aliases: `MS_Kanji`, `csShiftJIS`.

The mapping table is generated (tools/codepage-tables; the generated header
carries the Unicode public MAPPINGS source and its recorded licence check). The
source's own header caveat — these are *possible* mappings only and may not
match every product — is recorded in the table provenance header and the table
is used as-is.

## Single-byte domain

The source table maps single-byte 0x20–0x7E and 0xA1–0xDF only:

- 0x20–0x7E is ASCII **except** 0x5C → U+00A5 YEN SIGN and 0x7E → U+203E
  OVERLINE (the JIS X 0201 convention). U+005C and U+007E are not the targets
  of those bytes; U+007E has no encoding at all, and U+005C is mapped at
  two-byte 0x815F instead.
- 0xA1–0xDF is half-width katakana, U+FF61–U+FF9F.
- Bytes with no entry (C0 controls 0x00–0x1F, 0x7F, 0x80, 0xA0, 0xFD–0xFF) are
  unmapped: they decode to the sentinel and re-encoding them returns false.

## DBCS quirks (documented, not errors)

- Trail bytes below 0x80 include 0x5C (`\`) and 0x7E (`~`); the lead
  disambiguates, so 0x81 0x5C is a valid two-byte sequence (U+2015 HORIZONTAL
  BAR), not a backslash. The invalid trails (0x00–0x3F, 0x7F) are never valid
  leads, so resynchronising at a trail byte is lossless.
- The source carries **no** 0xED/0xEF extension leads (its highest lead is
  0xEA), so this codec does not cover the Windows-31J extensions — that is
  MIB 2024's job, with its own table. Leads 0xEB–0xFC are structurally valid
  but carry no entries here and decode to the sentinel.
- U+FF3C (FULLWIDTH REVERSE SOLIDUS) and U+FF5E (FULLWIDTH TILDE) are absent
  from the source table; encoding them returns false.

The mapping is injective — every Unicode value appears at most once — so no
first-match asymmetry arises; unmapped positions inside the lead/trail grid
decode to the sentinel and resynchronise at the trail byte.

## Encode / Decode behaviour

`Encode` returns false for a code point the page does not map and writes
nothing; with too little space for the whole output it also returns false
(leaving `available` and `space` unchanged). Single-byte codes write one unit,
two-byte codes two. `Decode` returns the sentinel 0xFFFD for truncated input
(a lead byte with nothing after it), invalid leads, trails outside the trail
ranges, and unmapped positions or single bytes, consuming one unit to
resynchronise; with no input available it returns 0xFFFD and leaves
`available` unchanged.