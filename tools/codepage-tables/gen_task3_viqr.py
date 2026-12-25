#!/usr/bin/env python3
"""Generate the VIQR (MIB 2083) codec table for qor_codec (Task 3, step 10).

VIQR is a mnemonic 7-bit ASCII encoding of Vietnamese (RFC 1456). Every
Vietnamese letter is one Unicode code point; its VIQR form is the base letter
followed by ASCII diacritic characters (base + shape + tone, at most three
bytes; the d-bar is "dd"/"DD").

Derivation is from RFC 1456 alone:
  - RFC 1456 Table 1 gives the VIQR mnemonic for every Vietnamese letter:
    128 in the 0x80-0xFF half of the table plus 6 letters placed in C0 control
    positions (RFC 1456 section 3).
  - RFC 1456 Table 2 gives the diacritic -> ASCII equivalents.
  - Each mnemonic is converted to its Unicode code point by applying the
    diacritic mapping and canonical composition (NFC); the mnemonic itself is
    the VIQR ASCII sequence for that code point.

The GPLv2 Viet-Std tabviscii[256] table is verification-only: the derived code
point set is cross-checked against the committed RFC-1456-derived VISCII table
(codepages/tables/viscii.h). No Viet-Std data is imported into the artefact.

Emits: src/qor/essentials/text/codec/codepages/tables/viqr.h
"""

import re
import unicodedata
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent.parent
RFC = REPO / "tools" / "codepage-tables" / "data" / "rfc1456.txt"
VISCII_TABLE = REPO / "src" / "qor" / "essentials" / "text" / "codec" / "codepages" / "tables" / "viscii.h"
TABLE_OUT = REPO / "src" / "qor" / "essentials" / "text" / "codec" / "codepages" / "tables" / "viqr.h"

# RFC 1456 Table 2 diacritics: VIQR ASCII char -> Unicode combining mark.
SHAPE = {'^': 0x0302, '(': 0x0306, '+': 0x031B}
TONE = {'`': 0x0300, "'": 0x0301, '?': 0x0309, '~': 0x0303, '.': 0x0323}
DIACRITIC = {}
DIACRITIC.update(SHAPE)
DIACRITIC.update(TONE)

# The 14 VIQR base letters (identity, one-byte sequences).
BASES = {'a': 0x0061, 'e': 0x0065, 'i': 0x0069, 'o': 0x006F, 'u': 0x0075,
         'y': 0x0079, 'd': 0x0064, 'A': 0x0041, 'E': 0x0045, 'I': 0x0049,
         'O': 0x004F, 'U': 0x0055, 'Y': 0x0059, 'D': 0x0044}

# The 6 Vietnamese letters RFC 1456 places in C0 control positions (section 3).
C0_MNEMONICS = {0x02: "A(?", 0x05: "A(~", 0x06: "A^~",
                0x14: "Y?", 0x19: "Y~", 0x1E: "Y."}

# RFC 1456 golden vectors (section 4 examples and Table 1/2).
GOLDENS = {
    0x0061: "a", 0x00E1: "a'", 0x0103: "a(", 0x00E2: "a^",
    0x1EA5: "a^'", 0x01A1: "o+", 0x1EDB: "o+'", 0x00EA: "e^",
    0x1EC7: "e^.", 0x1EE5: "u.", 0x01B0: "u+", 0x0111: "dd",
    0x0110: "DD", 0x1EF5: "y.", 0x1EF7: "y?", 0x1EF3: "y`", 0x1EF9: "y~",
}


def mnemonic_to_codepoint(mnemonic):
    if mnemonic == "dd":
        return 0x0111
    if mnemonic == "DD":
        return 0x0110
    composed = mnemonic[0]
    for ch in mnemonic[1:]:
        composed += chr(DIACRITIC[ch])
    return ord(unicodedata.normalize('NFC', composed))


def parse_rfc_table1_right_half(text):
    """Return {byte: mnemonic} for the 0x80-0xFF half of RFC 1456 Table 1.

    Row label xN is the low nibble; the eight right-half columns are the high
    nibbles 0x8..0xF. The right half is the last non-empty '|'-separated field.
    """
    mnemonics = {}
    for line in text.splitlines():
        match = re.match(r'^\|\s*x([0-9A-F])\s*\|', line)
        if not match:
            continue
        low = int(match.group(1), 16)
        fields = [f.strip() for f in line.split('|') if f.strip()]
        right = fields[-1].split()
        if len(right) != 8:
            continue
        for column, mnemonic in enumerate(right):
            high = 8 + column
            mnemonics[high * 16 + low] = mnemonic
    return mnemonics


def parse_viscii_codepoints(text):
    body = text.split('visciiByteToCodePoint')[1].split('{', 1)[1].split('}', 1)[0]
    return [int(value, 16) for value in re.findall(r'0x[0-9A-Fa-f]{8}', body)]


def main():
    rfc_text = RFC.read_text(encoding='utf-8')
    right_half = parse_rfc_table1_right_half(rfc_text)
    assert len(right_half) == 128, "RFC 1456 Table 1 right half: expected 128, got %d" % len(right_half)

    # 134 VIQR mnemonics: 128 in 0x80-0xFF plus the 6 C0-position letters.
    all_mnemonics = dict(right_half)
    all_mnemonics.update(C0_MNEMONICS)
    assert len(all_mnemonics) == 134, "expected 134 mnemonics, got %d" % len(all_mnemonics)

    # code point -> VIQR sequence (the mnemonic itself).
    accented = {}
    for byte, mnemonic in all_mnemonics.items():
        code_point = mnemonic_to_codepoint(mnemonic)
        assert code_point not in accented, "duplicate code point U+%04X" % code_point
        accented[code_point] = mnemonic

    # Cross-check (verification-only) against the committed RFC-derived VISCII table.
    viscii_cps = parse_viscii_codepoints(VISCII_TABLE.read_text(encoding='utf-8'))
    viscii_set = {cp for cp in viscii_cps if cp >= 0x80}
    assert viscii_set == set(accented), "derived code point set != VISCII non-ASCII set"

    # Full domain: 14 base letters (identity) + 134 accented.
    domain = {cp: chr(cp) for cp in BASES.values()}
    domain.update(accented)
    assert len(domain) == 148, "expected 148 domain entries, got %d" % len(domain)

    # Injectivity: every sequence distinct.
    sequences = {}
    for cp, seq in domain.items():
        assert seq not in sequences, "sequence collision %r (U+%04X / U+%04X)" % (seq, sequences[seq], cp)
        sequences[seq] = cp
    assert len(sequences) == 148, "expected 148 distinct sequences"

    # NFC round-trip: each accented sequence re-composes to its code point.
    for cp, seq in accented.items():
        if seq in ("dd", "DD"):
            continue
        composed = seq[0]
        for ch in seq[1:]:
            composed += chr(DIACRITIC[ch])
        assert ord(unicodedata.normalize('NFC', composed)) == cp, "NFC round-trip failed U+%04X %r" % (cp, seq)

    # Golden vectors.
    for cp, want in GOLDENS.items():
        assert domain.get(cp) == want, "golden U+%04X: want %r got %r" % (cp, want, domain.get(cp))

    # Emit the table, sorted by code point.
    guard = "QOR_PP_H_TEXT_CODEC_CODEPAGES_TABLES_VIQR"
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/tables/viqr.md",
        "// GENERATED FILE - DO NOT EDIT.",
        "// Regenerate with tools/codepage-tables/gen_task3_viqr.py.",
        "// Source: https://www.rfc-editor.org/rfc/rfc1456.txt, retrieved 25 Dec 2026.",
        "// Licence: RFC 1456 (IETF informational, unlimited distribution). Derived code-point to",
        "// VIQR ASCII-sequence map (base letter + diacritic mnemonics). The GPLv2 Viet-Std",
        "// tabviscii[256] table is verification-only and contributes nothing to this artefact.",
        "// Check recorded 25 Dec 2026 (CP-6 gate).",
        "",
        "#ifndef %s" % guard,
        "#define %s" % guard,
        "",
        "#include <stdint.h>",
        "#include <array>",
        "",
        "namespace qor",
        "{",
        "    namespace tables",
        "    {",
        "        struct VIQRSequence",
        "        {",
        "            uint32_t codePoint;",
        "            uint8_t sequence[4];",
        "            uint8_t length;",
        "        };",
        "",
        "        constexpr std::array<VIQRSequence, 148> viqrSequences =",
        "        {",
        "        {",
    ]
    for cp in sorted(domain):
        seq = domain[cp]
        bytes_ = [ord(ch) for ch in seq]
        assert len(bytes_) <= 4, "sequence too long: %r" % seq
        padded = bytes_ + [0] * (4 - len(bytes_))
        lines.append("            { 0x%08X, { %s }, %d }," % (
            cp,
            ", ".join("0x%02X" % b for b in padded),
            len(bytes_),
        ))
    lines.extend([
        "        }",
        "        };",
        "    }",
        "}",
        "",
        "#endif//%s" % guard,
        "",
    ])
    TABLE_OUT.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    print("VIQR table generated: %d code points, %d distinct sequences." % (len(domain), len(sequences)))
    print("Verification: 134 accented (RFC 1456 Table 1), VISCII set match, NFC round-trip, goldens, injectivity - all OK.")


if __name__ == "__main__":
    main()