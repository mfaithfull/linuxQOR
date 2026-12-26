# iso141jusib1002

Mib 87 (JUS_I.B1.002), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (JUS_I.B1.002), retrieved 25 Dec 2026. Matched §5 charset name: JUS_I.B1.002 (IANA Name matched directly; ISO-IR-141, Serbian Latin).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; byte 0x00 (U+0000) excluded (collides with zero unmapped marker); the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The 0x00-0x7F range is ASCII-identity except that bytes 0x40, 0x5B-0x5E, 0x60 and 0x7B-0x7E carry the Serbian Latin letters in place of the ASCII punctuation they displace: 0x40 → U+017D (Ž), 0x5B → U+0160 (Š), 0x5C → U+0110 (Đ), 0x5D → U+0106 (Ć), 0x5E → U+010C (Č), 0x60 → U+017E (ž), 0x7B → U+0161 (š), 0x7C → U+0111 (đ), 0x7D → U+0107 (ć), 0x7E → U+010D (č).

Registry: name "JUS_I.B1.002", MIME "JUS_I.B1.002", aliases iso-ir-141, ISO646-YU, js, yu, csISO141JUSIB1002. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.