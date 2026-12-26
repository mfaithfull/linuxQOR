# iso88greek7 table

Generated table for iso88greek7 (Mib 64, greek7).

Source: RFC 1345 §5 CHARSET TABLES (greek7) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 124 of 256 bytes are mapped (124 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 124.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set).