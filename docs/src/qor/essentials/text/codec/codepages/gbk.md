# GBKCodePage contract

GBK (MIB 113) over `char8_t`, class D (self-synchronising multi-byte):
single-byte ASCII (0x01–0x7F identity) plus the single-byte euro sign at 0x80
(U+20AC) plus two-byte sequences (lead 0x81–0xFE, trail 0x40–0x7E / 0x80–0xFE,
0x7F never a trail). `Decode` consumes the whole sequence from `available` via
range checks — stateless, no cross-call state; that is what makes class D fit
the unchanged `CodePage` interface.

IANA name: GBK. There is **no preferred MIME name**, so the IANA name is passed
as both `name` and `MIMEName`. Aliases: `CP936`, `MS936`, `windows-936`,
`csGBK` (the triage row aliases GBK = CP936 = MS936 = windows-936). All four
aliases resolve to the same instance.

The mapping table is generated (tools/codepage-tables; the generated header
`tables/gbk.h` carries the CP936.TXT source and its recorded licence check —
the same source/licence the GB2312 step recorded, per CP-6). The source's own
header caveat — these are *possible* mappings only and may not match every
product — is recorded in the table provenance header and the table is used
as-is.

## Superset relationship to GB2312

GBK is the **FULL CP936 table**, the superset of the GB2312 subset shared by
GB_2312-80 (MIB 57) and GB2312 (MIB 2025). The GB2312 "level" region (lead
0xA1–0xF7, trail 0xA1–0xFE, 7,478 codes) is contained in GBK's lead 0x81–0xFE /
trail 0x40–0xFE domain. GBK has its **own** generated table (`tables/gbk.h`);
it does not reuse `tables/gb2312.h`. The superset relationship is proven in the
test by decoding GB2312-region codes (0xA1A1 → U+3000, 0xB0A1 → U+554A) under
the GBK registration, and by the exhaustive two-byte sweep whose mapped count
(21,791) strictly exceeds the GB2312 region count (7,478).

## Single-byte domain

GBK is ASCII-compatible. Bytes 0x01–0x7F map to themselves. Byte 0x80 is the
euro sign (U+20AC), a single-byte GBK extension **absent from GB2312-80** — the
GB2312 codecs leave it unmapped, GBK includes it. Byte 0x00 would map to
U+0000, but U+0000 collides with the zero unmapped marker, so it is excluded and
returns the sentinel; U+0000 has no encoding.

Bytes 0x81–0xFE are two-byte leads; as a lone byte they are truncated and return
the sentinel consuming one unit. Byte 0xFF is an invalid lead (above the lead
range) and also returns the sentinel consuming one unit.

## DBCS quirks (documented, not errors)

- The trail ranges are 0x40–0x7E and 0x80–0xFE; the gap 0x7F is never a trail,
  and trails below 0x40 are invalid. The invalid trails (0x00–0x3F, 0x7F) are
  never valid leads (leads are 0x81–0xFE), so resynchronising at a trail byte is
  lossless.
- Trail bytes 0x80–0xFE overlap the lead range 0x81–0xFE; the position
  disambiguates (first byte is a lead, second is a trail), exactly as in the
  other table-driven DBCS codecs.

## Injectivity

The mapping is **injective** — 21,791 distinct two-byte code points, no
duplicates, no code maps U+FFFD — and no single-byte code point overlaps a
two-byte code point, so there is no first-match asymmetry and the round-trip is
byte-exact everywhere. The 2,149 unmapped positions inside the lead/trail grid
decode to the sentinel and resynchronise at the trail byte.

## Encode / Decode behaviour

`Encode` returns false for a code point the page does not map and writes
nothing; with too little space for the whole output it also returns false
(leaving `available` and `space` unchanged). Single-byte codes (0x01–0x7F, and
the 0x80 euro sign) write one unit, two-byte codes two. `Decode` returns the
sentinel 0xFFFD for truncated input, invalid leads, trails outside the trail
ranges, and unmapped positions or the excluded single byte 0x00, consuming one
unit to resynchronise; with no input available it returns 0xFFFD and leaves
`available` unchanged.