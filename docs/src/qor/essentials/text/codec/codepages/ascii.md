# ASCIICodePage contract

The 7-bit ASCII page over `char`, Mib::ASCII. One unit per code point.

`Encode` maps a code point above 0x7F to '?' and otherwise writes the low
byte, consuming one unit of `available`; with no space it returns false
without writing. `Decode` maps the next byte to its code point and consumes
one unit; with a null pointer or no available input it returns the sentinel
255, which is not the Unicode replacement character. The byte is widened
through `unsigned char` before the cast, so 0x80 decodes to 0x80 on platforms
where `char` is signed.

This page, like C, treats bytes above 0x7F as outside the page: they are
encoded as '?'. Consumers that need all 256 byte values should use a full
single-byte page such as ISO 8859-1. `AbstractString`'s `encoding_of` trait
maps `char` to this page, so char-based strings resolve their codec here.