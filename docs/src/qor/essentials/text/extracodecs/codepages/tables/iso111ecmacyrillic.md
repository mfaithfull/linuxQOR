# iso111ecmacyrillic table

Generated table for iso111ecmacyrillic (Mib 77, ECMA-cyrillic).

Source: RFC 1345 §5 CHARSET TABLES (ECMA-cyrillic) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 255 of 256 bytes are mapped (127 in 0x00-0x7F, 128 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is an 8-bit set: 0x80-0x9F carry the C1 control characters and 0xA0-0xFF carry the Cyrillic block (U+0400-U+04FF).

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; positions above 0xFF are out of range for a single-byte table.