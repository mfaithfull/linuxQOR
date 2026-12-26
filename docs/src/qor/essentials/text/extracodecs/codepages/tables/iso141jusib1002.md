# iso141jusib1002 table

Generated table for iso141jusib1002 (Mib 87, JUS_I.B1.002).

Source: RFC 1345 §5 CHARSET TABLES (JUS_I.B1.002) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped. The source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The 0x00-0x7F range is ASCII-identity except bytes 0x40, 0x5B-0x5E, 0x60 and 0x7B-0x7E, which carry the Serbian Latin letters (Ž U+017D, Š U+0160, Đ U+0110, Ć U+0106, Č U+010C and lowercase ž U+017E, š U+0161, đ U+0111, ć U+0107, č U+010D) in place of the ASCII punctuation they displace; byte 0x00 is excluded.