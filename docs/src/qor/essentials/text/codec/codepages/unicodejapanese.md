# UnicodeJapaneseCodePage contract

ISO-10646-J-1 (Mib 1004, RFC 1815 "ISO 10646 Japanese"): implemented as the
**full BMP transform** — the same domain rules as UCS2CodePage (Mib 1000):
astral input → `false`, surrogate input → 0xFFFD, no pair composition. The
page is a fixed 16-bit unit form over `char16_t`, stateless.

RFC 1815 profiles J-1 to a **non-contiguous** repertoire: Basic Latin,
Latin-1 Supplement, Greek, Cyrillic, punctuation, Hiragana, Katakana, CJK
restricted to JIS X 0208, and half/fullwidth forms. Enforcing repertoire
membership would need a JIS X 0208 lookup table, which contradicts the
algorithmic (no-table) classification of this family; the profile is
therefore **documented, not enforced** (open item in the plan §9). Any BMP
non-surrogate code point encodes and round-trips, including units outside the
RFC 1815 collections.

`C` stays a code unit and units are stored natively; the big-endian network
serialization is documented only, not applied.

`Encode` validates the Unicode scalar value (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF):

- invalid scalar values — lone surrogate code points and values above
  0x10FFFF — encode as the replacement character 0xFFFD, not as a failure
  (CP-5);
- valid astral scalars (above 0xFFFF) cannot be represented in 16 bits and
  `Encode` returns false (CP-5);
- BMP non-surrogate code points store their own unit (U+0041 → `0x0041`,
  U+0391 → `0x0391`, U+0410 → `0x0410` — three of the profiled collections).

`Decode` reads one native unit: a unit in the surrogate range is not a scalar
value and yields the sentinel 0xFFFD consuming one unit. With no input
(`chars` null or `available` zero) `Decode` returns 0xFFFD and leaves
`available` unchanged.

Registered as Mib::UnicodeJapanese with name and MIME name `ISO-10646-J-1`
and alias `csUnicodeJapanese`; `UnicodeJapaneseString` is the `LocalString`
typedef for it. The profiled siblings are UnicodeASCIICodePage (Mib 1002,
Basic Latin) and UnicodeLatin1CodePage (Mib 1003, Latin-1).