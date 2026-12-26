# iso646danish

Mib 99 (DS_2089), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (DS_2089), retrieved 25 Dec 2026. Matched §5 charset name: DS_2089 (IANA Name matched directly; the §5 block carries &alias DS2089, ISO646-DK, dk and &rem "Danish Standard, DS 2089, February 1974").

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is a 7-bit character set: bytes 0x80-0xFF are unmapped. The six non-ASCII positions are the Danish letters AE → U+00C6 at 0x5B, O/ → U+00D8 at 0x5C, AA → U+00C5 at 0x5D, ae → U+00E6 at 0x7B, o/ → U+00F8 at 0x7C and aa → U+00E5 at 0x7D; the remaining 0x01-0x7F positions are the ASCII identity.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Registry: name "DS_2089", MIME "DS_2089", aliases DS2089, ISO646-DK, dk, csISO646Danish. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.