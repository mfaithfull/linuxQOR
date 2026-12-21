# CCodePage contract

The C page over `char`, Mib::C — the permissive single-byte page in which
every byte is taken as-is within the 7-bit range. One unit per code point.

`Encode` maps a code point above 0x7F to '?' and otherwise writes the low
byte, consuming one unit of `available`; with no space it returns false
without writing. `Decode` maps the next byte to its code point and consumes
one unit; with a null pointer or no available input it returns the sentinel
255, which is not the Unicode replacement character. The byte is widened
through `unsigned char` before the cast, so 0x80 decodes to 0x80 on platforms
where `char` is signed.

The C page serves as the default Mib stamped on `EncodedBuffer` instances
(`defaultMib = Mib::C`); char-based strings resolve through `encoding_of` to
the ASCII page instead. Like ASCII, it does not give bytes above 0x7F a
meaningful decode — they are encoded as '?'.