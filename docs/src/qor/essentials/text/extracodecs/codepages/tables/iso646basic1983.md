# iso646basic1983 table

Generated table for iso646basic1983 (Mib 28, ISO_646.basic:1983).

Source: RFC 1345 §5 CHARSET TABLES (ISO_646.basic:1983) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 83 of 256 bytes are mapped (83 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 83.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; the §5 block starts at byte 32 (no C0 control positions), so 0x00-0x1F stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set).