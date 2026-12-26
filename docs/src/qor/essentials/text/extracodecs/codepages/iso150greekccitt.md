# iso150greekccitt

Mib 91 (greek-ccitt), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (greek-ccitt), retrieved 25 Dec 2026. Matched §5 charset name: greek-ccitt (IANA Name matched directly; ISO-IR-150, the CCITT Greek set).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 123 of 256 bytes are mapped (123 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 123.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the unmapped positions are 0x00 (U+0000 excluded, collides with the zero unmapped marker) and the ?? entries at 0x52, 0x5A, 0x60 and 0x7A; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set). The 0x00-0x7F range carries the C0 control characters at 0x01-0x1F (U+0001-U+001F), ASCII at 0x20-0x40 and 0x5B-0x7F (with the currency sign U+00A4 at 0x24 and the overline U+203E at 0x7E), the Greek capitals at 0x41-0x59 (U+0391-U+03A9, with 0x52 and 0x5A unmapped) and the Greek lowercase at 0x61-0x79 (U+03B1-U+03C9, including the final sigma U+03C2 at 0x72, with 0x60 and 0x7A unmapped).

Registry: name "greek-ccitt", MIME "greek-ccitt", aliases iso-ir-150, csISO150, csISO150GreekCCITT. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.