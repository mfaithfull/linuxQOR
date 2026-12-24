# UnicodeLatin1CodePage contract

ISO-10646-Unicode-Latin1 (Mib 1003, RFC 1815): Basic Latin + Latin-1
Supplement — collections 1–2, the contiguous range U+0000–U+00FF, implemented
as an algorithmic range check with no table. The page is a fixed 16-bit unit
form over `char16_t`, stateless, with **no pair composition**.

`C` stays a code unit and units are stored natively; the big-endian network
serialization is documented only, not applied. The code-point round-trip is
exact within the profile.

`Encode` validates the Unicode scalar value (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF) and then applies the profile:

- invalid scalar values — lone surrogate code points and values above
  0x10FFFF — encode as the replacement character 0xFFFD, not as a failure
  (CP-5); the replacement is an error marker, not profile data;
- valid code points above U+00FF — including astral scalar values — cannot
  be represented and `Encode` returns false (CP-5);
- U+0000–U+00FF store their own unit (U+00E9 → `0x00E9`, the Latin-1
  Supplement exemplar).

`Decode` maps **any** BMP unit to its scalar value: a unit in the surrogate
range yields the sentinel 0xFFFD consuming one unit (no pair composition);
any other unit is returned as-is. The profile restriction is an Encode-side
domain rule — Decode does not reject out-of-profile units. With no input
(`chars` null or `available` zero) `Decode` returns 0xFFFD and leaves
`available` unchanged.

Registered as Mib::UnicodeLatin1 with name and MIME name
`ISO-10646-Unicode-Latin1` and aliases `csUnicodeLatin1` and `ISO-10646`
(RFC 1815's own character-set identifier); `UnicodeLatin1String` is the
`LocalString` typedef for it. The full-BMP sibling registrations are
UCS2CodePage (Mib 1000) and Unicode11CodePage (Mib 1010); the ASCII-profile
sibling is UnicodeASCIICodePage (Mib 1002).