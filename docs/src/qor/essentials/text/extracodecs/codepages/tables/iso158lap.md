# iso158lap table

Generated table for iso158lap (Mib 97, latin-lap).

Source: RFC 1345 §5 CHARSET TABLES (latin-lap) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 201 of 256 bytes are mapped (127 in 0x00-0x7F, 74 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is an 8-bit set: it also maps 74 positions in 0x80-0xFF (C1 control characters U+0080-U+009F, the acute accent U+00B4, the modifier letter U+02BF, and the Latin extended capitals and lowercase letters, including the private-use character U+E01E at 0xF2).

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; positions above 0xFF are out of range for a single-byte table.