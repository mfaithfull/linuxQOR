#!/usr/bin/env python3
"""Generate the committed Extended_UNIX_Code_Fixed_Width_for_Japanese tables.

Extended_UNIX_Code_Fixed_Width_for_Japanese (MIB 19) is a derived (framed)
codec: the mapping is built from JIS coordinate tables plus the IANA
registry's fixed-width byte definition, not a direct byte->Unicode table. This
script parses the three Unicode public MAPPINGS JIS sources (already committed
under tools/codepage-tables/data/ by the EUC-JP step) and emits one generated
header,
src/qor/essentials/text/codec/codepages/tables/eucfixwidjapanese.h, carrying a
provenance header (source, byte definition, licence, retrieval date) per the
CP-6 gate: no table is committed without a recorded licence check.

Sources (all Unicode Terms of Use, retrieved 24 Dec 2026):
  JIS0208.TXT - three hex columns (Shift-JIS code, JIS X 0208 coordinate,
                Unicode). The generator parses column 2 (coordinate) ->
                column 3 (Unicode); column 1 is ignored.
  JIS0212.TXT - two columns (coordinate -> Unicode). Coordinates span
                0x222F-0x6D63; all coordinate bytes lie within 0x21-0x7E.
  JIS0201.TXT - half-width katakana / JIS X 0201. The contiguous katakana
                block (bytes 0xA1-0xDF -> U+FF61-U+FF9F) is verified here and
                decoded arithmetically by the codec (no table is emitted for
                it); the roman part of JIS X 0201 is NOT used (this codec keeps
                plain US-ASCII, no yen-sign/overline substitution).

Byte definition (IANA Character Sets registry, MIB 19, character-sets-1.csv
rows 111-123, CC0): each character is 2 octets -
  ASCII (US-ASCII):          1st byte 0x00, 2nd byte 0x20-0x7E.
  Half-width katakana:       1st byte 0x00, 2nd byte 0xA0-0xFF (the mapping
                             source defines only the contiguous block
                             0xA1-0xDF, so the codec narrows the trail range).
  JIS X 0208:                restricted to A0-FF in both bytes; encoded as
                             coordinate + 0x8080.
  JIS X 0212:                1st byte A0-FF (coord_hi + 0x80), 2nd byte
                             21-7E (coord_lo used raw).
"""

import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent          # tools/codepage-tables
REPO_ROOT = SCRIPT_DIR.parent.parent                  # repository root
DATA_DIR = SCRIPT_DIR / "data"
OUT_PATH = (REPO_ROOT / "src" / "qor" / "essentials" / "text" / "codec"
            / "codepages" / "tables" / "eucfixwidjapanese.h")

UNICODE_INC_LICENCE = (
    "Unicode, Inc. grants the right to freely use the information supplied in "
    "this file in the creation of products supporting the Unicode Standard, and "
    "to make copies in any form for internal or external distribution as long "
    "as this notice remains attached (terms of use: "
    "http://www.unicode.org/terms_of_use.html)"
)

SOURCE = (
    "JIS X 0208 / JIS X 0212 / JIS X 0201 to Unicode mapping tables (Format A), "
    "Unicode, Inc. public MAPPINGS, "
    "https://www.unicode.org/Public/MAPPINGS/OBSOLETE/EASTASIA/JIS/JIS0208.TXT, "
    "JIS0212.TXT and JIS0201.TXT, retrieved 24 Dec 2026"
)

BYTE_DEFINITION = (
    "IANA Character Sets registry, Extended_UNIX_Code_Fixed_Width_for_Japanese "
    "(MIB 19), "
    "https://www.iana.org/assignments/character-sets/character-sets-1.csv "
    "rows 111-123 (committed copy tools/codepage-tables/data/character-sets-1.csv), "
    "retrieved 24 Dec 2026"
)

CAVEAT = (
    "the source headers state these are *possible* mappings only and may not "
    "match every product; used as-is. JIS0208 column 1 (the Shift-JIS code) is "
    "ignored - only the encoding-independent coordinate -> Unicode mapping is "
    "taken"
)

# MIB 19 fixed-width framing constants (baked into the codec, recorded here for
# the header and used by the framing validation below).
FIXED_WIDTH_OFFSET = 0x8080          # JIS X 0208: coordinate + 0x8080
KATAKANA_LEAD = 0x00                 # ASCII/katakana share the 0x00 lead
KATAKANA_BYTE_MIN = 0xA1             # mapping-source katakana block (narrowed
KATAKANA_BYTE_MAX = 0xDF             # from the registry's coarse A0-FF range)
KATAKANA_CP_MIN = 0xFF61
KATAKANA_CP_MAX = 0xFF9F
X0212_TRAIL_MIN = 0x21               # JIS X 0212 second byte, used raw
X0212_TRAIL_MAX = 0x7E
X0212_FIRST_BYTE_MIN = 0xA0          # JIS X 0212 first byte = coord_hi + 0x80
X0212_FIRST_BYTE_MAX = 0xFF


def fail(message):
    print("ERROR: %s" % message)
    return 1


def data_line_values(line):
    """Split a data line into its leading hex tokens and trailing name.

    Returns (hex_tokens, name) where hex_tokens are the int values of the
    leading 0x-prefixed tokens and name is the text after the first '#'.
    """
    parts = line.split()
    tokens = []
    for part in parts:
        if not part.startswith("0x"):
            break
        tokens.append(int(part, 16))
    hash_index = line.find("#")
    name = line[hash_index + 1:].strip() if hash_index != -1 else ""
    return tokens, name


def parse_jis0208(path):
    """JIS0208.TXT: column 2 (coordinate) -> column 3 (Unicode).

    Returns a list of (coordinate, codepoint, name). Column 1 (the Shift-JIS
    code) is parsed only to validate the line shape, then discarded.
    """
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("0x"):
                continue
            tokens, name = data_line_values(line)
            if len(tokens) < 3:
                return None, "malformed JIS0208 line (expected 3 hex columns): %r" % line.rstrip()
            coordinate, codepoint = tokens[1], tokens[2]
            entries.append((coordinate, codepoint, name))
    return entries, None


def parse_jis0212(path):
    """JIS0212.TXT: column 1 (coordinate) -> column 2 (Unicode)."""
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("0x"):
                continue
            tokens, name = data_line_values(line)
            if len(tokens) < 2:
                return None, "malformed JIS0212 line (expected 2 hex columns): %r" % line.rstrip()
            entries.append((tokens[0], tokens[1], name))
    return entries, None


def parse_jis0201(path):
    """JIS0201.TXT: byte -> Unicode (Format A). Returns (byte, codepoint, name)."""
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("0x"):
                continue
            tokens, name = data_line_values(line)
            if len(tokens) < 2:
                return None, "malformed JIS0201 line (expected 2 hex columns): %r" % line.rstrip()
            entries.append((tokens[0], tokens[1], name))
    return entries, None


def fixed_width_frame_ok(coordinate):
    """Validate the MIB 19 fixed-width framing for this coordinate against the
    registry byte definition.

    Both JIS forms require the coordinate bytes to lie within 0x21-0x7E (the
    verified JIS range). On top of that, the framed bytes must fall within the
    registry's declared ranges:
      JIS X 0208 (coordinate + 0x8080): both bytes land in A1-FE, inside A0-FF.
      JIS X 0212 (coord_hi + 0x80 / coord_lo raw): first byte lands in A1-FE
      (inside A0-FF), second byte stays in 21-7E.
    """
    high = (coordinate >> 8) & 0xFF
    low = coordinate & 0xFF
    if not (0x21 <= high <= 0x7E and 0x21 <= low <= 0x7E):
        return False
    if not (0xA0 <= high + 0x80 <= 0xFF and 0xA0 <= low + 0x80 <= 0xFF):
        return False
    if not (X0212_FIRST_BYTE_MIN <= high + 0x80 <= X0212_FIRST_BYTE_MAX
            and X0212_TRAIL_MIN <= low <= X0212_TRAIL_MAX):
        return False
    return True


def build_coordinate_table(entries, label):
    """Build a dense coordinate -> codepoint table with zero unmapped markers.

    Validates: no U+0000, no duplicate coordinates, no duplicate codepoints,
    coordinate bytes within 0x21-0x7E and the MIB 19 framed bytes within the
    registry ranges. Returns (min, max, count, table, codepoint_set, names) or
    an error string.
    """
    if not entries:
        return None, "no %s entries found" % label
    for coordinate, codepoint, _ in entries:
        if codepoint == 0:
            return None, "%s maps U+0000; the zero unmapped marker is unsafe" % label
        if not fixed_width_frame_ok(coordinate):
            return None, "%s coordinate 0x%04X does not fit the MIB 19 fixed-width framing" % (label, coordinate)
    coordinates = [coordinate for coordinate, _, _ in entries]
    if len(set(coordinates)) != len(coordinates):
        return None, "%s has duplicate coordinates" % label
    codepoints = [codepoint for _, codepoint, _ in entries]
    if len(set(codepoints)) != len(codepoints):
        return None, "%s has duplicate codepoints; first-match policy would be required" % label
    coordinate_min = min(coordinates)
    coordinate_max = max(coordinates)
    count = coordinate_max - coordinate_min + 1
    table = [0] * count
    names = {}
    for coordinate, codepoint, name in entries:
        index = coordinate - coordinate_min
        table[index] = codepoint
        names[coordinate] = name
    codepoint_set = {codepoint for _, codepoint, _ in entries}
    return (coordinate_min, coordinate_max, count, table, codepoint_set, names), None


def emit_header(body_lines):
    guard = "QOR_PP_H_TEXT_CODEC_CODEPAGES_TABLES_EUCFIXWIDJAPANESE"
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/tables/eucfixwidjapanese.md",
        "// GENERATED FILE - DO NOT EDIT.",
        "// Regenerate with tools/codepage-tables/gen_eucfixwidjapanese_tables.py.",
        "// Source: %s." % SOURCE,
        "// Byte definition: %s." % BYTE_DEFINITION,
        "// Source caveat: %s." % CAVEAT,
        "// Licence: %s - check recorded 24 Dec 2026 (CP-6 gate). The IANA "
        "registry byte definition is CC0 (IANA/IETF joint statement)." % UNICODE_INC_LICENCE,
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
    ]
    lines.extend(body_lines)
    lines.extend(
        [
            "    }",
            "}",
            "",
            "#endif//%s" % guard,
            "",
        ]
    )
    return "\n".join(lines)


def emit_coordinate_table(prefix, label, data, comment):
    coordinate_min, coordinate_max, count, table, _, names = data
    body = [
        "        constexpr uint32_t %sCoordinateMin = 0x%04X;" % (prefix, coordinate_min),
        "        constexpr uint32_t %sCoordinateMax = 0x%04X;" % (prefix, coordinate_max),
        "        constexpr uint32_t %sCoordinateCount = 0x%04X;" % (prefix, count),
        "        constexpr std::array<uint32_t, 0x%04X> %sToCodePoint =" % (count, prefix),
        "        {",
    ]
    for index, codepoint in enumerate(table):
        coordinate = coordinate_min + index
        if codepoint == 0:
            body.append("            0x00000000,\t//\tunmapped (%s 0x%04X)" % (comment, coordinate))
        else:
            body.append("            0x%08X,\t//\t%s 0x%04X\t%s" % (codepoint, comment, coordinate, names[coordinate]))
    body.append("        };")
    return body


def main():
    jis0208_path = DATA_DIR / "JIS0208.TXT"
    jis0212_path = DATA_DIR / "JIS0212.TXT"
    jis0201_path = DATA_DIR / "JIS0201.TXT"
    for path in (jis0208_path, jis0212_path, jis0201_path):
        if not path.is_file():
            print("USAGE: gen_eucfixwidjapanese_tables.py (sources must be committed under tools/codepage-tables/data/)")
            print("MISSING args=source (file not found: %s)" % path)
            print("VERDICT fail=1")
            return 1

    entries0208, error = parse_jis0208(jis0208_path)
    if error is not None:
        return fail(error)
    entries0212, error = parse_jis0212(jis0212_path)
    if error is not None:
        return fail(error)
    entries0201, error = parse_jis0201(jis0201_path)
    if error is not None:
        return fail(error)

    data0208, error = build_coordinate_table(entries0208, "JIS0208")
    if error is not None:
        return fail(error)
    data0212, error = build_coordinate_table(entries0212, "JIS0212")
    if error is not None:
        return fail(error)

    # Cross-checks: disjoint code-point sets (no first-match asymmetry between
    # the two JIS tables), and the contiguous katakana block the codec decodes
    # arithmetically over the narrowed 0xA1-0xDF trail range.
    set0208 = data0208[4]
    set0212 = data0212[4]
    overlap = set0208 & set0212
    if overlap:
        return fail("JIS0208 and JIS0212 share %d code points; first-match policy would be required" % len(overlap))

    katakana = {byte: codepoint for byte, codepoint, _ in entries0201
                if KATAKANA_BYTE_MIN <= byte <= KATAKANA_BYTE_MAX}
    if len(katakana) != KATAKANA_BYTE_MAX - KATAKANA_BYTE_MIN + 1:
        return fail("JIS0201 katakana block is not fully covered (found %d of %d bytes)"
                    % (len(katakana), KATAKANA_BYTE_MAX - KATAKANA_BYTE_MIN + 1))
    for byte in range(KATAKANA_BYTE_MIN, KATAKANA_BYTE_MAX + 1):
        expected = KATAKANA_CP_MIN + (byte - KATAKANA_BYTE_MIN)
        if katakana[byte] != expected:
            return fail("JIS0201 byte 0x%02X maps to U+%04X, expected contiguous U+%04X"
                        % (byte, katakana[byte], expected))

    body = []
    body.extend(emit_coordinate_table("eucfixwidJis0208", "JIS0208", data0208, "JIS0208"))
    body.append("")
    body.extend(emit_coordinate_table("eucfixwidJis0212", "JIS0212", data0212, "JIS0212"))

    header = emit_header(body)
    OUT_PATH.parent.mkdir(parents=True, exist_ok=True)
    OUT_PATH.write_text(header, encoding="utf-8", newline="\n")

    print("family=eucfixwidjapanese sources=JIS0208(%d)+JIS0212(%d)+JIS0201(katakana verified) "
          "jis0208=%d mapped jis0212=%d mapped overlap=0 out=%s"
          % (len(entries0208), len(entries0212), len(set0208), len(set0212), OUT_PATH))
    print("VERDICT fail=0")
    return 0


if __name__ == "__main__":
    sys.exit(main())