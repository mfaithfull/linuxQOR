# iso90 table

Generated table for iso90 (Mib 66, iso-ir-90).

Source: RFC 1345 §5 CHARSET TABLES (iso-ir-90) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 243 of 256 bytes are mapped (127 in 0x00-0x7F, 116 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is an 8-bit set: it also maps 116 positions in 0x80-0xFF (C1 control characters and the additional graphic characters of the set).

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; positions above 0xFF are out of range for a single-byte table.