# iso121canadian1

Mib 78 (CSA_Z243.4-1985-1), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (CSA_Z243.4-1985-1), retrieved 25 Dec 2026. Matched §5 charset name: CSA_Z243.4-1985-1 (IANA Name matched directly).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Registry: name "CSA_Z243.4-1985-1", MIME "CSA_Z243.4-1985-1", aliases iso-ir-121, ISO646-CA, csa7-1, csa71, ca, csISO121Canadian1. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.