# CESU8CodePage contract

CESU-8 (Mib 1016, IANA names `csCESU8` and `csCESU-8`; Unicode TR #26, Toby
Phipps): UTF-8 applied to each UTF-16 **code unit** rather than to each scalar
value. BMP non-surrogate values use standard 1–3-byte UTF-8 arithmetic; each
surrogate **half** becomes its own 3-byte sequence (high D800–DBFF →
`ED A0 80`–`ED AF BF`, low DC00–DFFF → `ED B0 80`–`ED BF BF`). There are **no
4-byte sequences**. The page is stateless, over `char8_t`, with a hand-written
range dispatch (no generated table).

`Encode` validates the Unicode scalar value (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF):

- invalid scalar values — lone surrogate code points and values above
  0x10FFFF — encode as the replacement character U+FFFD (`EF BF BD`), not as
  a failure (CP-5);
- astral scalar values split into a high half then a low half, each written
  as a 3-byte UTF-8 sequence (6 bytes total): U+12345 → `ED A0 88 ED BD 85`;
- BMP values use standard UTF-8: U+00A9 → `C2 A9`, U+0041 → `41`.

`Encode` returns false when `space` is null or fewer bytes than the sequence
need remain (the widest CESU-8 sequence is 6 bytes).

`Decode` dispatches on the lead byte:

- `0x00–0x7F` → one-byte scalar;
- `0xC0–0xDF` → two-byte sequence (continuation bytes validated, overlong
  rejected by the minimum-value comparison, the `utf8.cpp` shape);
- `0xE0–0xEF` → three-byte sequence (continuations and overlong validated,
  then: a high half followed by a low-half CESU-8 sequence `ED B0–BF xx`
  composes the pair and consumes 6 bytes; a lone high half or lone low half
  yields the sentinel 0xFFFD consuming 3 bytes; any other three-byte value is
  a BMP scalar);
- `0x80–0xBF` (stray continuation) or `0xF0–0xFF` (a four-byte lead, which
  CESU-8 never produces) → invalid, sentinel 0xFFFD consuming one byte.

Malformed multi-byte sequences (bad continuation, overlong, or truncated)
consume the offending lead byte and yield the sentinel, resynchronising on the
next byte. With no input (`chars` null or `available` zero) `Decode` returns
0xFFFD and leaves `available` unchanged.

Registered as Mib::CESU8 with name and MIME name `CESU-8` and aliases
`csCESU8`, `csCESU-8`; `CESU8String` is the `LocalString` typedef for it.
CESU-8 differs from UTF-8 (Mib 106) only for astral values: UTF-8 emits a
single 4-byte sequence, CESU-8 emits two 3-byte surrogate-half sequences.