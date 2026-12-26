# isotextcomm table

Generated table for isotextcomm (Mib 14, ISO_6937-2-add).

Source: RFC 1345 §5 CHARSET TABLES (ISO_6937-2-add) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 246 of 256 bytes are mapped (127 in 0x00-0x7F, 119 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; 119 positions in 0x80-0xFF are mapped (ISO 6937 C1 control characters and combining marks); positions above 0xFF are out of range for a single-byte table.
