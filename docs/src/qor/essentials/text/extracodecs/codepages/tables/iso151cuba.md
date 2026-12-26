# iso151cuba table

Generated table for iso151cuba (Mib 92, NC_NC00-10:81).

Source: RFC 1345 §5 CHARSET TABLES (NC_NC00-10:81) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; byte 0x00 excluded; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The 0x01-0x7F range is ASCII-identity at 119 positions with 8 substitutions: 0x24→U+00A4 (currency sign), 0x5B→U+00A1 (inverted exclamation), 0x5C→U+00D1 (Ñ), 0x5E→U+00BF (¿), 0x7B→U+00B4 (acute), 0x7C→U+00F1 (ñ), 0x7D→U+005B (left bracket), 0x7E→U+00A8 (diaeresis).