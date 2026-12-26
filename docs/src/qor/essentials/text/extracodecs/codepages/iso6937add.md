# iso6937add

Mib 93 (ISO_6937-2-25), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_6937-2-25), retrieved 25 Dec 2026. Matched §5 charset name: ISO_6937-2-25 (IANA Name matched directly; ISO-IR-152, the ISO 6937 text-communication add; distinct from the ISOTextComm Mib 14 charset ISO_6937-2-add).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 185 of 256 bytes are mapped (127 in 0x00-0x7F, 58 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; byte 0x00 (U+0000) excluded (collides with the zero unmapped marker). The 0x00-0x7F range carries the C0 control characters at 0x01-0x1F and ASCII at 0x20-0x7F, with the currency sign (U+00A4) at 0x24 in place of the dollar sign. The 58 positions in 0x80-0xFF carry the C1 control characters at 0x80-0x9F (U+0080-U+009F, identity), the no-break space at 0xA0 (U+00A0), the left and right double quotation marks (U+201C at 0xAA, U+201D at 0xBA), the arrows U+2190-U+2193 at 0xAC-0xAF, the trade mark sign (U+2122 at 0xD4), the quarter note (U+2669 at 0xD5), the vulgar fractions one-eighth through seven-eighths (U+215B-U+215E at 0xDC-0xDF), the Ohm sign (U+2126 at 0xE0), and the Latin extended letters IJ/L./OE/W>/Y>/Y:/'n and their lowercase ij/l./oe/w>/y> (U+0132, U+013F, U+0152, U+0174, U+0176, U+0178, U+0149, U+0133, U+0140, U+0153, U+0175, U+0177).

Registry: name "ISO_6937-2-25", MIME "ISO_6937-2-25", aliases iso-ir-152, csISO6937Add. No alias collisions with any qor_codec or earlier extracodecs registration (the ISOTextComm Mib 14 name ISO_6937-2-add is a distinct string); the full alias vector is retained.