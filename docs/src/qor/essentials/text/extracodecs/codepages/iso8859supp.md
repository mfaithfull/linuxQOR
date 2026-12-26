# iso8859supp

Mib 95 (ISO_8859-supp), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_8859-supp), retrieved 25 Dec 2026. Matched §5 charset name: ISO_8859-supp (the ISO 8859 Latin-1 supplementary set, ISO-IR-154; IANA MIB 95).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 249 of 256 bytes are mapped (127 in 0x00-0x7F, 122 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; byte 0x00 (U+0000) excluded (collides with the zero unmapped marker). The 0x00-0x7F range carries the C0 control characters at 0x01-0x1F and ASCII at 0x20-0x7F as an identity mapping (no substitutions). The 122 positions in 0x80-0xFF carry the C1 control characters at 0x80-0x9F (U+0080-U+009F, identity) and the Latin-1 supplementary graphic characters: Latin extended letters with macrons, diaereses and carons across the U+0100-U+0178 range (plus U+00F0 eth, U+00DE/U+00FE thorn, U+00DD/U+00FD Y-acute and U+0149 n-with-left-hook), the single and double quotation marks (U+2018, U+2019, U+201C, U+201D), the trade mark sign (U+2122), the arrows U+2190-U+2193, the quarter note (U+2669), the vulgar fractions one-eighth through seven-eighths (U+215B-U+215E), the em dash (U+2014) and the Ohm sign (U+2126). The positions 0xA0, 0xA1, 0xA5, 0xB0, 0xB1 and 0xC0 carry ?? entries and stay unmapped.

Registry: name "ISO_8859-supp", MIME "ISO_8859-supp", aliases iso-ir-154, latin1-2-5, csISO8859Supp. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.