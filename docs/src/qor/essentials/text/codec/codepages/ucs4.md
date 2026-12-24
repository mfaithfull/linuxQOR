# UCS4CodePage contract

ISO-10646-UCS-4 (Mib 1001, IANA name `csUCS4`): one 32-bit unit per code
point over the full Unicode scalar space, algorithmically identical to the
platform-default UTF32CodePage (Mib 1017) — UTF-32 is the RFC 2781 name,
UCS-4 the ISO 10646 name. Separate class, same arithmetic (accepted family
duplication, plan §3). The page is stateless, with **no pair composition**:
a 32-bit unit carries one scalar value directly.

`C` stays a code unit and units are stored natively (U+12345 →
`0x00012345`, U+0000 → `0x00000000`). The IANA "31-bit numbers" note is a
historical artefact of ISO/IEC 10646-1:1993's UCS-4 code space; the codec
implements the modern full scalar space (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF), as UTF-32 does.

`Encode` validates the Unicode scalar value: invalid scalar values — lone
surrogate code points and values above 0x10FFFF — encode as the replacement
character 0xFFFD, not as a failure (CP-5). Valid scalar values of any plane
store their own unit. `Encode` returns false when `space` is null or no space
remains.

`Decode` reads one native unit: a unit that is a surrogate or above 0x10FFFF
is not a scalar value and yields the sentinel 0xFFFD consuming one unit. With
no input (`chars` null or `available` zero) `Decode` returns 0xFFFD and leaves
`available` unchanged.

Registered as Mib::UCS4 with name and MIME name `ISO-10646-UCS-4` and alias
`csUCS4`. No `LocalString` typedef is provided for this Mib: the `UCS4String`
name at `strings.h:12` is already taken by the UTF-32-backed `SimpleString`
typedef, and adding a second definition in namespace `qor` would not compile.
The 16-bit historical siblings are UCS2CodePage (Mib 1000) and
Unicode11CodePage (Mib 1010); the byte-swapped 32-bit siblings are
UTF32BECodePage (Mib 1018) and UTF32LECodePage (Mib 1019).