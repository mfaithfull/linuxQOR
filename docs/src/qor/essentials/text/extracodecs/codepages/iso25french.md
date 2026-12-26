# iso25french

Mib 46 (NF_Z_62-010_(1973)), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NF_Z_62-010_(1973)), retrieved 25 Dec 2026. Matched §5 charset name: NF_Z_62-010_(1973) (IANA Name matched directly; distinct from the ISO69French Mib 26 charset NF_Z_62-010).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Registry: name "NF_Z_62-010_(1973)", MIME "NF_Z_62-010_(1973)", aliases iso-ir-25, ISO646-FR1, csISO25French. No alias collisions with any qor_codec or earlier extracodecs registration (the ISO69French Mib 26 name NF_Z_62-010 is a distinct string); the full alias vector is retained.