# iso14jisc6220ro

Mib 42 (JIS_C6220-1969-ro), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (JIS_C6220-1969-ro), retrieved 25 Dec 2026.

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Aliases: registered as jp, ISO646-JP and csISO14JISC6220ro. IANA additionally lists iso-ir-14 for Mib 42, but it is deliberately omitted: the pre-existing ISOLatinCyrillicCodePage (qor_codec, Mib 144 / ISO-8859-5) already claims iso-ir-14 - an IANA alias error, since ISO-8859-5's registered alias is iso-ir-144 - and CodePageRegistry is last-registrant-wins, so registering iso-ir-14 here would evict it from ISO-8859-5 and fail that page's registry test. isolatincyrillic.cpp sits outside this task's edit scope (qor_codec source), so the deviation is recorded here instead of corrected at the source.