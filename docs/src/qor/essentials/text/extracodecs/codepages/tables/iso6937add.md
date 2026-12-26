# iso6937add table

Generated table for iso6937add (Mib 93, ISO_6937-2-25).

Source: RFC 1345 §5 CHARSET TABLES (ISO_6937-2-25) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 185 of 256 bytes are mapped (127 in 0x00-0x7F, 58 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; byte 0x00 excluded. The 0x00-0x7F range is ASCII-identity with the currency sign U+00A4 at 0x24; the 0x80-0xFF range carries the C1 controls (identity), the no-break space, quotation marks, arrows U+2190-U+2193, the trade mark sign, the quarter note, the vulgar fractions U+215B-U+215E, the Ohm sign, and the Latin extended letters IJ/L./OE/W>/Y>/Y:/'n and lowercase.