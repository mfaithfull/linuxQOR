# iso147macedonian table

Generated table for iso147macedonian (Mib 90, JUS_I.B1.003-mac).

Source: RFC 1345 §5 CHARSET TABLES (JUS_I.B1.003-mac) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped. The source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The 0x00-0x7F range is the Macedonian Cyrillic layout: 0x01-0x3F ASCII-identity (U+0001-U+003F), 0x40-0x5E Cyrillic capitals (including the Macedonian-specific Gje U+0403 at 0x5C and Kje U+040C at 0x5D), 0x5F ASCII underscore (U+005F), 0x60-0x7E Cyrillic small letters (including ѓ U+0453 at 0x7C and ќ U+045C at 0x7D); byte 0x00 is excluded. The ASCII letters A-Z and a-z are not mapped (their byte positions carry Cyrillic glyphs).