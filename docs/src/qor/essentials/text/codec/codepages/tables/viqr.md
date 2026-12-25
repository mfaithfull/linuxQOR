# viqr.h contract

Generated VIQR mapping table for VIQRCodePage. Never hand-edited; regenerate
with `tools/codepage-tables/gen_task3_viqr.py` from RFC 1456
(https://www.rfc-editor.org/rfc/rfc1456.txt), fetched into
`tools/codepage-tables/data/rfc1456.txt` on 25 Dec 2026. RFC 1456 is IETF
informational with unlimited distribution; the licence check is recorded in the
provenance header (CP-6 gate). The GPLv2 Viet-Std `tabviscii[256]` table is
verification-only and contributes nothing to this artefact — the derived
code-point set is cross-checked against the committed RFC-1456-derived VISCII
table (`tables/viscii.h`) at generation time, and any divergence is a hard
error, not a silent drop.

One thing is emitted:

- `viqrSequences` — a `constexpr std::array<VIQRSequence, 148>` sorted by code
  point. Each `VIQRSequence` carries the `codePoint`, the ASCII `sequence`
  bytes (padded to four), and the `length`. The 148 entries are the 14 VIQR base
  letters (identity, length 1) plus the 134 accented combinations derived from
  RFC 1456 Table 1 mnemonics over RFC 1456 Table 2 diacritics (base + shape +
  tone; the d-bar is the two-byte `dd`/`DD`). Every sequence is distinct
  (injective), so the table round-trips byte-exactly in both directions.

The generator validates the derivation at generation time — the 134 accented
code points match the VISCII non-ASCII set, the sequences are injective, the NFC
round-trip re-composes each accented sequence to its code point, and the RFC
golden vectors match — so the provenance header stays truthful.

Included by exactly one translation unit — viqr.cpp (the codec builds its
code-point→sequence and packed-sequence→code-point maps from this table).