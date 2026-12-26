# iso151cuba

Mib 92 (NC_NC00-10:81), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NC_NC00-10:81), retrieved 25 Dec 2026. Matched §5 charset name: NC_NC00-10:81 (IANA Name matched directly; ISO-IR-151, the Cuban 7-bit set).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; byte 0x00 (U+0000) excluded (collides with the zero unmapped marker); the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). All 127 positions 0x01-0x7F are mapped: 119 carry their ASCII-identity code point (C0 controls at 0x01-0x1F, number sign at 0x23) and 8 carry substitutions - 0x24 currency sign (U+00A4), 0x5B inverted exclamation mark (U+00A1), 0x5C Latin capital letter N with tilde (U+00D1), 0x5E inverted question mark (U+00BF), 0x7B acute accent (U+00B4), 0x7C Latin small letter n with tilde (U+00F1), 0x7D left square bracket (U+005B) and 0x7E diaeresis (U+00A8).

Registry: name "NC_NC00-10:81", MIME "NC_NC00-10:81", aliases cuba, iso-ir-151, ISO646-CU, csISO151Cuba. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.