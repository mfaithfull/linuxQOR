# Windows31JCodePage contract

Windows-31J (MIB 2024, IANA name `Windows-31J`) over `char8_t`, class D
(self-synchronising multi-byte): single-byte characters (0x01–0x7F ASCII and
C0 controls, 0xA1–0xDF half-width katakana) plus two-byte sequences (lead
0x81–0x9F / 0xE0–0xFC, trail 0x40–0x7E / 0x80–0xFC, 0x7F never a trail).
`Decode` consumes the whole sequence from `available` via range checks —
stateless, no cross-call state; that is what makes class D fit the unchanged
`CodePage` interface.

Windows-31J is Microsoft's CP932: the Shift-JIS base plus the NEC/IBM
extensions (the 0xED–0xEE and 0xFA–0xFC leads) and the user-defined area. It
shares the Shift-JIS lead/trail *shape* but is a **separate table** — the
extensions live inside the same lead ranges, so the codec machinery is reused
with the extended CP932 table, not the Shift_JIS table.

IANA name: Windows-31J. No preferred MIME name in the registry, so the IANA
name is passed as both name and MIME. Aliases: `csWindows31J`.

The mapping table is generated (tools/codepage-tables; the generated header
carries the Unicode public MAPPINGS CP932 source and its recorded licence
check). The source is **not injective**: 396 code points are duplicated
between the base area and the NEC/IBM extension leads, so `Encode` resolves a
first match (documented below, not an error).

## Single-byte domain

The source table maps single-byte 0x01–0x7F and 0xA1–0xDF:

- 0x01–0x7F is ASCII **plus** the C0 controls; unlike Shift_JIS, 0x5C maps to
  U+005C REVERSE SOLIDUS and 0x7E maps to U+007E TILDE (plain ASCII — CP932
  does not carry the JIS X 0201 yen-sign/overline substitution).
- 0xA1–0xDF is half-width katakana, U+FF61–U+FF9F.
- Byte 0x00 maps to U+0000 in the source, but U+0000 collides with the zero
  unmapped marker used by the Shift-JIS machinery, so it is **excluded**: byte
  0x00 decodes to the sentinel and re-encoding U+0000 returns false. NULL is
  not encoded.
- Bytes with no entry (0x80, 0x81–0x9F and 0xE0–0xFC leads, 0xA0, 0xFD–0xFF)
  are unmapped: they decode to the sentinel and re-encoding them returns
  false.

## DBCS quirks (documented, not errors)

- Trail bytes below 0x80 include 0x5C (`\`) and 0x7E (`~`); the lead
  disambiguates, so 0x81 0x5C is a valid two-byte sequence (U+FF3C FULLWIDTH
  REVERSE SOLIDUS), not a backslash. The invalid trails (0x00–0x3F, 0x7F) are
  never valid leads, so resynchronising at a trail byte is lossless.
- Unlike the Shift_JIS table, CP932 **does** carry U+FF3C (at 0x815F) and
  U+FF5E (at 0x8160), so encoding those code points succeeds here.
- The extension leads 0xED–0xEE and 0xFA–0xFC are covered by the table. The
  source duplicates 396 code points between the base area and these extension
  leads (e.g. U+7E8A at both 0xED40 and 0xFA5C); `Encode` emits the **first
  match** (the earliest lead/trail in ascending order), and a later duplicate
  sequence still decodes to the same code point but is never re-emitted. This
  first-match asymmetry is asserted in the tests, not required to round-trip
  byte-exactly.

## Encode / Decode behaviour

`Encode` returns false for a code point the page does not map and writes
nothing; with too little space for the whole output it also returns false
(leaving `available` and `space` unchanged). Single-byte codes write one unit,
two-byte codes two. `Decode` returns the sentinel 0xFFFD for truncated input
(a lead byte with nothing after it), invalid leads, trails outside the trail
ranges, and unmapped positions or single bytes, consuming one unit to
resynchronise; with no input available it returns 0xFFFD and leaves
`available` unchanged.