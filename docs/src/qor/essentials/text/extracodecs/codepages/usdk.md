# usdk

Mib 100 (us-dk), Tier 3 RFC 1345 derivation (family F7, obsolete ISO-IR national single-byte codecs).

Source: RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), §3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (us-dk), retrieved 25 Dec 2026. Matched §5 charset name: us-dk (IANA Name matched directly; the §5 block carries &rem "for compatibility with ASCII" and no &alias lines; the CSV registration gives the single alias csUSDK and no preferred MIME, so name and MIME are both "us-dk").

Licence: IETF RFC (BCP 78/79), "Distribution of this memo is unlimited" - check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3).

Derivation: derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); ?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed). &duplicate lines are not encoded: each duplicated byte position keeps its row mnemonic (the RFC's own "ugly convention" for ASCII-compatible US/DK use, §5 explanation); the alternate Danish mnemonics at 91-93/123-125 (AE, O/, AA, ae, o/, aa and A:, O:, a:, o:) are documented here but not mapped, so Encode of those Danish code points at those positions returns false.

Resolvable mappings: 127 of 256 bytes are mapped (127 in 0x00-0x7F, 0 in 0x80-0xFF); the mapped entries are injective (distinct code points, no duplicates). Sanity threshold: at least 64 of the 128 positions in 0x00-0x7F must resolve (50%); this charset resolves 127. This is a 7-bit character set: bytes 0x80-0xFF are unmapped. Every mapped position is the ASCII identity (byte b → code point b); the US-DK compatibility conventions <( → U+005B at 0x5B, // → U+005C at 0x5C, )> → U+005D at 0x5D, (! → U+007B at 0x7B, !! → U+007C at 0x7C and !) → U+007D at 0x7D are plain ASCII here.

Unmapped policy: bytes with ?? entries or mnemonics lacking a §3 entry stay unmapped; the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped (7-bit character set); byte 0x00 (U+0000) excluded (collides with zero unmapped marker).

Registry: name "us-dk", MIME "us-dk", alias csUSDK. No alias collisions with any qor_codec or earlier extracodecs registration; the full alias vector is retained.