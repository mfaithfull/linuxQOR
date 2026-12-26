# iso111ecmacyrillic

Mib 77 (ECMA-cyrillic), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ECMA-cyrillic), retrieved 25 Dec 2026. Matched §5 charset name: ECMA-cyrillic (IANA Name matched directly).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 255 of 256 bytes are mapped (127 in 0x00-0x7F, 128 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is an 8-bit set: 0x80-0x9F carry the C1 control characters and 0xA0-0xFF carry the Cyrillic block (U+0400-U+04FF), so every byte except 0x00 is mapped.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; 128 positions in 0x80-0xFF are mapped (C1 control characters and the Cyrillic block); positions above 0xFF are out of range for a single-byte table; byte 0x00 (U+0000) excluded (collides with zero unmapped marker) - the only unmapped byte.

Registry: name "ECMA-cyrillic", MIME "ECMA-cyrillic", aliases iso-ir-111, KOI8-E, csISO111ECMACyrillic. No alias collisions with any qor_codec or earlier extracodecs registration (KOI8-E is distinct from the KOI8R/KOI8U registrations); the full alias vector is retained.