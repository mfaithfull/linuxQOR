# VIQRCodePage contract

VIQR (MIB 2083) over `char8_t`, a mnemonic 7-bit ASCII encoding of Vietnamese
(RFC 1456). Each Vietnamese letter is one Unicode code point; its VIQR form is
the base letter followed by ASCII diacritic characters — at most three bytes
(base + shape + tone), or two for the d-bar (`dd`/`DD`). One code point per
sequence (CP-3 shape), and the sequences are self-delimiting: a sequence ends
at the first byte that cannot continue it. `Decode` walks the sequence from
`available` — stateless, no cross-call state; that is what makes the variable
width fit the unchanged `CodePage` interface (plan §4.2).

Registration: name `VIQR`, MIME name `VIQR`, one alias `csVIQR`.

## Derivation

The code-point → ASCII-sequence map is derived from **RFC 1456 alone**
(https://www.rfc-editor.org/rfc/rfc1456.txt, IETF informational, unlimited
distribution; licence check recorded in the table provenance header, CP-6):

- RFC 1456 Table 1 gives the VIQR mnemonic for every Vietnamese letter — 128 in
  the 0x80–0xFF half of the table plus 6 letters placed in C0 control positions
  (RFC 1456 section 3).
- RFC 1456 Table 2 gives the diacritic → ASCII equivalents: shape `^`
  (circumflex), `+` (horn), `(` (breve); tone `'` (acute), `` ` `` (grave),
  `?` (hook above), `~` (tilde), `.` (dot below); d-bar `dd`/`DD`.
- Each mnemonic is converted to its Unicode code point by applying the
  diacritic mapping and canonical composition (NFC); the mnemonic itself is the
  VIQR ASCII sequence for that code point. The generator verifies injectivity,
  the NFC round-trip, and the RFC golden vectors at generation time.

The GPLv2 Viet-Std `tabviscii[256]` table is **verification-only**: the derived
code-point set is cross-checked against the committed RFC-1456-derived VISCII
table (`tables/viscii.h`); no Viet-Std data is imported into the artefact
(Task 1b precedent, `qor_codec_plan_1b.md` §2.3).

## Domain

148 code points: the 14 VIQR base letters (a, e, i, o, u, y, d and their
capitals — identity, one-byte sequences) plus the 134 accented combinations of
a letter and diacritical marks (RFC 1456 section 2: "an additional 134
combinations"). The 134 match the committed VISCII table's non-ASCII code-point
set exactly, and every sequence is distinct (injective), so the map round-trips
byte-exactly in both directions over the whole domain.

## Diacritic ordering

A sequence is **base + shape + tone**, per the RFC 1456 section 4 examples
(`Nu+o+'c Vie^.t Nam`, `tr<a(>ng`, `m<u~>`, `h<o?>i`). Shape precedes tone; at
most one shape and one tone apply to a letter, so the order is unambiguous. The
d-bar is a special two-byte case (`dd` → U+0111, `DD` → U+0110) handled
separately from the vowel diacritic walk.

## Encode

`Encode` resolves a code point to its sequence and writes it whole: false for a
code point outside the 148-point domain, and false when `available` is smaller
than the whole sequence (the sequence is never written partially). On any
failure `space` and `available` are left untouched; space is checked before any
unit is written.

## Decode

Sentinel 0xFFFD on every error, with the consumption that resynchronises:

- No input: sentinel, `available` unchanged.
- A byte that cannot start a Vietnamese sequence (anything other than the 14
  base letters): sentinel, consume one.
- A base letter with diacritic continuation bytes: consume the base, then any
  diacritic continuation bytes, and take the **longest** sequence that maps to a
  code point. Every valid longer sequence has a valid shorter prefix, so
  recording the longest valid prefix is complete; bytes after the sequence are
  left for the next call.

Because VIQR is self-delimiting there is no fixed-length truncation case as in
the byte-oriented codecs: a cut-off input simply yields the longest valid prefix
(that is a complete, valid sequence), and the sentinel cases are the non-base
byte and the empty input above.

## Goldens

RFC 1456 examples, as in-domain sequences: `a` → U+0061, `a'` → U+00E1, `a(` →
U+0103, `a^` → U+00E2, `a^'` → U+1EA5, `o+` → U+01A1, `o+'` → U+1EDB, `e^` →
U+00EA, `e^.` → U+1EC7, `u.` → U+1EE5, `u+` → U+01B0, `dd` → U+0111, `DD` →
U+0110, `y.` → U+1EF5, `y?` → U+1EF7, `` y` `` → U+1EF3, `y~` → U+1EF9.

## Limitations

- **No ASCII passthrough.** This page maps only the 148 Vietnamese code points;
  it does not pass ordinary ASCII letters through. A full VIQR phrase (which
  mixes Vietnamese letters with plain ASCII, e.g. the RFC example
  `Nu+o+'c Vie^.t Nam`) is therefore not decoded end-to-end by this page alone —
  the plain-ASCII letters would need composition with the ASCII codec. The
  goldens above exercise the in-domain diacritic sequences taken from the RFC
  example.
- **Diacritic set.** Plan §3.10 lists `*` (tone) and `-` (bar) as example
  diacritics; RFC 1456 defines no `*` or `-` diacritic. RFC 1456 is authoritative
  (plan §4.4, §10), so the actual RFC 1456 diacritics above are used and the
  plan's `*`/`-` examples are recorded as a deviation.

The mapping is generated (`tools/codepage-tables/gen_task3_viqr.py`) from the
raw RFC fetched into `tools/codepage-tables/data/rfc1456.txt`. The table
contract is `tables/viqr.md`.