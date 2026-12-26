# iso646danish table

Generated table for iso646danish (Mib 99, DS_2089).

Source: RFC 1345 §5 CHARSET TABLES (DS_2089) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is a 7-bit character set: bytes 0x80-0xFF are unmapped. The six non-ASCII positions carry the Danish letters U+00C6, U+00D8, U+00C5, U+00E6, U+00F8 and U+00E5.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set).