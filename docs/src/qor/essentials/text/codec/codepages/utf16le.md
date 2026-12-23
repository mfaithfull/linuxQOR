# UTF16LECodePage contract

UTF-16LE (RFC 2781) over `char16_t`, surrogate-aware like UTF16CodePage:
code points below U+10000 encode as a single code unit; U+10000..U+10FFFF
encode as a high/low surrogate pair; `Decode` composes a pair when the next
unit is a valid low surrogate.

The `C` type stays the code unit, never the octet: endianness is a
serialization concern below this interface. The LE page emits units whose
little-endian byte order is the RFC 2781 UTF-16LE stream (RFC 2781 §5 golden:
U+12345 → units D808 DF45, serialised 08 D8 45 DF). The BE variant byte-swaps
each unit internally (Task 2).

Out-of-range and bare surrogate code points encode as the replacement
character 0xFFFD (the UTF-16 family behaviour), not as a failure. `Decode`
returns 0xFFFD for a lone surrogate or a truncated pair, consuming the
offending unit; with no input available it returns 0xFFFD and leaves
`available` unchanged.