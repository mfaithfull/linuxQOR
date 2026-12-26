# iso143iecp271

Mib 88 (IEC_P27-1), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (IEC_P27-1), retrieved 25 Dec 2026. Matched §5 charset name: IEC_P27-1 (IANA Name matched directly; ISO-IR-143, Greek/mathematical/technical).

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed).

Resolvable mappings: 255 of 256 bytes are mapped (127 in 0x00-0x7F, 128 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; byte 0x00 (U+0000) excluded (collides with zero unmapped marker). The 0x00-0x7F range is ASCII-identity (0x01-0x7F map to U+0001-U+007F). The 128 positions in 0x80-0xFF carry C1 control characters at 0x80-0x9F (U+0080-U+009F, identity), the Greek letter block (capitals e.g. U+0393 Γ, U+0394 Δ, U+0398 Θ, U+039B Λ, U+03A0 Π, U+03A3 Σ, U+03A6 Φ, U+03A9 Ω and lowercase U+03B1-U+03C9), mathematical and logic symbols (e.g. U+2200 ∀, U+2203 ∃, U+2205 ∅, U+221A √, U+221D ∝, U+2220 ∠, U+2260 ≠, U+2265 ≥), arrows (U+2190-U+2193), the Hebrew letter alef (U+05D0), box-drawing (U+25A1), and the ISO-IR-143 component characters in the Private Use Area (U+E01D, U+E025).

Registry: name "IEC_P27-1", MIME "IEC_P27-1", aliases iso-ir-143, csISO143IECP271. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.