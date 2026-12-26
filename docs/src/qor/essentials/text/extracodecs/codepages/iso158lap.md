# iso158lap

Mib 97 (latin-lap), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (latin-lap), retrieved 25 Dec 2026. Matched §5 charset name: latin-lap (IANA Name matched directly; aliases lap, iso-ir-158 per the §5 block).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 201 of 256 bytes are mapped (127 in 0x00-0x7F, 74 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is an 8-bit set: unlike the 7-bit national variants, it also maps 74 positions in 0x80-0xFF — the C1 control characters U+0080-U+009F at 0x80-0x9F, the acute accent U+00B4 at 0xA0, the modifier letter low left arrow U+02BF at 0xB0, the Latin extended capitals at 0xC0-0xD3 (U+0102, U+00C2, U+00C0, U+0100, U+01DE, U+01E0, U+01E2, U+0114, U+00C8, U+0112, U+01E4, U+01E6, U+01E8, U+014E, U+00D2, U+01EA, U+01EC, U+016A, U+01B7, U+01EE), their lowercase counterparts at 0xE0-0xF3 (U+0103, U+00E2, U+00E0, U+0101, U+01DF, U+01E1, U+01E3, U+0115, U+00E8, U+0113, U+01E5, U+01E7, U+01E9, U+014F, U+00F2, U+01EB, U+01ED, U+016B, U+E01E, U+01EF), and the private-use character U+E01E at 0xF2 (a source fact: the "ed" mnemonic resolves to U+E01E in §3).

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped (0xA1-0xAF, 0xB1-0xBF, 0xD4-0xDF and 0xF4-0xFF are ?? in the source); positions above 0xFF are out of range for a single-byte table; byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Registry: name "latin-lap", MIME "latin-lap", aliases lap, iso-ir-158, csISO158Lap. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.