# iso147macedonian

Mib 90 (JUS_I.B1.003-mac), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (JUS_I.B1.003-mac), retrieved 25 Dec 2026. Matched §5 charset name: JUS_I.B1.003-mac (IANA Name matched directly; ISO-IR-147, Macedonian Cyrillic).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; byte 0x00 (U+0000) excluded (collides with zero unmapped marker); the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The 0x00-0x7F range is the Macedonian Cyrillic layout: 0x01-0x3F are ASCII-identity (U+0001-U+003F), 0x40-0x5E carry the Cyrillic capital letters (e.g. 0x41 → U+0410 А, 0x5C → U+0403 Ѓ Gje, 0x5D → U+040C Ќ Kje), 0x5F remains the ASCII underscore (U+005F), and 0x60-0x7E carry the Cyrillic small letters (e.g. 0x61 → U+0430 а, 0x7C → U+0453 ѓ, 0x7D → U+045C ќ). Consequently the ASCII letters A-Z (U+0041-U+005A) and a-z (U+0061-U+007A) are not mapped, because those byte positions carry Cyrillic glyphs instead. This layout matches ISO146Serbian (JUS_I.B1.003-serb) except at 0x5C/0x5D/0x7C/0x7D, which carry the Macedonian-specific letters Gje/Kje (ѓ/ќ) rather than the Serbian Djekje/Njе.

Registry: name "JUS_I.B1.003-mac", MIME "JUS_I.B1.003-mac", aliases macedonian, iso-ir-147, csISO147Macedonian. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.