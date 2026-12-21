# ISOLatin1CodePage contract

ISO 8859-1 over `char8_t`. The mapping is the identity over the full byte
range: every code point 0x00-0xFF is exactly byte 0x00-0xFF in both
directions, so the page is a total bijection and every byte decodes.

`Encode` falls back to byte 0xFF for a code point outside the map; `Decode`
maps every byte through the decode table. With no input available, `Decode`
returns the sentinel 255 and leaves `available` unchanged.

The tables are the authoritative character set for the page. Because
`char8_t` is unsigned and the decode table covers the whole byte range, a
decode index is always in range.