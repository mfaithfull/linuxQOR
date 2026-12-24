# Unicode11CodePage contract

UNICODE-1-1 (Mib 1010, IANA name `csUnicode11`): RFC 1641 codes Unicode 1.1
as "identical with the character repertoire and coding of ISO/IEC 10646-1:1993
… Coded Representation Form=UCS-2" — so this page is the same 16-bit BMP
transform as UCS2CodePage (Mib 1000, `ISO-10646-UCS-2`), registered under a
second vocabulary name (CP-4). Two registry registrations of one transform;
the algorithm is intentionally duplicated per the family convention of
self-contained codecs. The page is stateless.

`C` stays a code unit and units are stored natively; the big-endian network
serialization of ISO 10646 is documented only, not applied. The code-point
round-trip is exact within the BMP.

`Encode` validates the Unicode scalar value (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF):

- invalid scalar values — lone surrogate code points and values above
  0x10FFFF — encode as the replacement character 0xFFFD, not as a failure;
- valid astral scalars (above 0xFFFF) cannot be represented in 16 bits and
  `Encode` returns false (CP-5);
- BMP non-surrogate code points store their own unit. The RFC 1641 example
  sequence U+0041, U+2262, U+0391, U+002E serialises as the units
  0041, 2262, 0391, 002E.

`Decode` reads one native unit: a unit in the surrogate range is not a scalar
value and yields the sentinel 0xFFFD consuming one unit — there is no pair
composition. With no input (`chars` null or `available` zero) `Decode`
returns 0xFFFD and leaves `available` unchanged.

Registered as Mib::Unicode11 with name and MIME name `UNICODE-1-1` and alias
`csUnicode11`; `Unicode11String` is the `LocalString` typedef for it (the
`UCS2String` name is taken by the pre-existing `SimpleString` typedef at
`strings.h:12`, so UCS-2 has no typedef of its own).