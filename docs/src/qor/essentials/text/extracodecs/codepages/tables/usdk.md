# usdk table

Generated table for usdk (Mib 100, us-dk).

Source: RFC 1345 §5 CHARSET TABLES (us-dk) joined with §3 CHARACTER MNEMONIC TABLE.

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is a 7-bit character set: bytes 0x80-0xFF are unmapped. Every mapped position is the ASCII identity (byte b → code point b).

Derivation: byte position → mnemonic (§5) joined with mnemonic → ISO 2DIS 10646 code point (§3); ?? entries and missing §3 mnemonics stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The &duplicate lines (91-93, 123-125) are not encoded: each duplicated position keeps its row mnemonic per the RFC's "ugly convention"; the alternate Danish mnemonics are documented in the codec doc, not mapped.