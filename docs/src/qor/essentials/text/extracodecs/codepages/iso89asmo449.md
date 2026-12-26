# iso89asmo449

Mib 65 (ASMO_449), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ASMO_449), retrieved 25 Dec 2026. Matched §5 charset name: ASMO_449 (IANA Name matched directly).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 119 of 256 bytes are mapped (119 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 119.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Registry: name "ASMO_449", MIME "ASMO_449", aliases ISO_9036, arabic7, csISO89ASMO449. The IANA CSV alias vector is iso-ir-89, ISO_9036, arabic7, csISO89ASMO449; iso-ir-89 is DROPPED because it collides with the existing qor_codec ISOLatinArabic registration (isolatinarabic.cpp), which already owns that alias — the registry alias index is last-writer-wins, so re-registering it would rebind ISOLatinArabic's alias. The existing codec and its tests are not edited; the remaining three aliases are retained.