# UCS2CodePage contract

ISO-10646-UCS-2 (Mib 1000, IANA name `csUnicode`): a fixed 16-bit unit per
code point over the Basic Multilingual Plane, with **no pair composition** —
this is the pre-RFC 2781 BMP core. The page is stateless.

`C` stays a code unit and units are stored natively. ISO 10646 defines the
network form as big-endian 16-bit integers; the page does not byte-swap, so
the byte-level wire order of a code-unit buffer is host-ordered — the BE
serialization is documented only (a §8 execution open item: revisit if a
consumer needs the swap). The code-point round-trip is exact within the BMP.

`Encode` validates the Unicode scalar value (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF):

- invalid scalar values — lone surrogate code points and values above
  0x10FFFF — encode as the replacement character 0xFFFD, not as a failure;
- valid astral scalars (above 0xFFFF) cannot be represented in 16 bits and
  `Encode` returns false (CP-5). This is the observable difference from
  UTF16BECodePage (Mib 1013), which carries astral values as surrogate
  pairs;
- BMP non-surrogate code points store their own unit (U+0041 → `0x0041`).

`Decode` reads one native unit: a unit in the surrogate range is not a scalar
value and yields the sentinel 0xFFFD consuming one unit — a high surrogate is
never paired with a following low surrogate. With no input (`chars` null or
`available` zero) `Decode` returns 0xFFFD and leaves `available` unchanged.

Registered as Mib::Unicode with name and MIME name `ISO-10646-UCS-2` and
alias `csUnicode`. RFC 1641 states Unicode 1.1 "is identical with the
character repertoire and coding of ISO/IEC 10646-1:1993 … Coded
Representation Form=UCS-2", so Unicode11CodePage (Mib 1010, `UNICODE-1-1`)
registers the same transform under a second vocabulary name (CP-4); both
contract docs record the twin relationship. No `LocalString` typedef is
provided for this Mib: the `UCS2String` name at `strings.h:12` is already
taken by the UTF-16-backed `SimpleString` typedef, and adding a second
definition in namespace `qor` would not compile.