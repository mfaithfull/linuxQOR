# iso51iniscyrillic

Mib 53 (INIS-cyrillic), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (INIS-cyrillic), retrieved 25 Dec 2026. Matched §5 charset name: INIS-cyrillic (IANA Name matched directly).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 115 of 256 bytes are mapped (115 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 115.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Registry: name "INIS-cyrillic", MIME "INIS-cyrillic", aliases iso-ir-51, csISO51INISCyrillic. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.