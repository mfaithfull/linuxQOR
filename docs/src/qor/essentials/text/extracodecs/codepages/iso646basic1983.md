# iso646basic1983

Mib 28 (ISO_646.basic:1983), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_646.basic:1983), retrieved 25 Dec 2026.

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 83 of 256 bytes are mapped (83 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 83.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the §5 block starts at byte 32 (no C0 control positions), so 0x00-0x1F stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).