# iso150greekccitt table

Generated table for iso150greekccitt (Mib 91, greek-ccitt).

Source: RFC 1345 §5 CHARSET TABLES (greek-ccitt) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 123 of 256 bytes are mapped (123 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 123.

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped (0x00 excluded, and the ?? entries at 0x52, 0x5A, 0x60 and 0x7A); the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The 0x00-0x7F range carries the C0 controls, ASCII (currency sign U+00A4 at 0x24, overline U+203E at 0x7E), the Greek capitals U+0391-U+03A9 and the Greek lowercase U+03B1-U+03C9 (including the final sigma U+03C2).