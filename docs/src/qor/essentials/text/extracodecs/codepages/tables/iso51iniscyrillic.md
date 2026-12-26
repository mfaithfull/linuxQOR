# iso51iniscyrillic table

Generated table for iso51iniscyrillic (Mib 53, INIS-cyrillic).

Source: RFC 1345 §5 CHARSET TABLES (INIS-cyrillic) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 115 of 256 bytes are mapped (115 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 115.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set).