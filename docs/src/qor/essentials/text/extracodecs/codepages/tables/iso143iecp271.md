# iso143iecp271 table

Generated table for iso143iecp271 (Mib 88, IEC_P27-1).

Source: RFC 1345 §5 CHARSET TABLES (IEC_P27-1) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 255 of 256 bytes are mapped (127 in 0x00-0x7F, 128 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped. The 0x00-0x7F range is ASCII-identity (0x01-0x7F → U+0001-U+007F, 0x00 excluded); the 0x80-0xFF range carries C1 control characters at 0x80-0x9F (identity), the Greek letter block, mathematical and logic symbols, arrows, the Hebrew letter alef (U+05D0), box-drawing (U+25A1), and the ISO-IR-143 component characters in the Private Use Area (U+E01D, U+E025).