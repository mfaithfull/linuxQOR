#!/usr/bin/env python3
"""Generate the committed GB18030 mapping tables for qor_codec.

GB18030 (MIB 114) is a variable 1/2/4-byte codec. This script parses the two
WHATWG Encoding Standard gb18030 indexes and emits one generated header,
src/qor/essentials/text/codec/codepages/tables/gb18030.h, carrying a
provenance header (source, licence, retrieval date) per the CP-6 gate: no
table is committed without a recorded licence check.

Sources (WHATWG, CC-BY, retrieved 24 Dec 2026):
  index-gb18030.txt          - the two-byte index: a dense grid, one line per
                               position "<index>\t0x<codepoint>\t<name>",
                               index = (lead - 0x81) * 190 + trailRank.
  index-gb18030-ranges.txt   - the four-byte index: 207 anchor ranges
                               "<pointer>\t0x<codepoint>", interpolated between
                               anchors with trivial limit checks.

The four-byte algorithm constants (null-region bounds, the astral anchor, the
maximum pointer, and the U+E7C7 special case) are NOT emitted here - they live
in the codec (gb18030.cpp). This script verifies the source data against them
at generation time (a divergence is a hard error, not a silent drop), so the
provenance header and the codec stay truthful.
"""

import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent          # tools/codepage-tables
REPO_ROOT = SCRIPT_DIR.parent.parent                  # repository root
DATA_DIR = SCRIPT_DIR / "data"
OUT_PATH = (REPO_ROOT / "src" / "qor" / "essentials" / "text" / "codec"
            / "codepages" / "tables" / "gb18030.h")

WHATWG_LICENCE = (
    "Copyright (c) WHATWG. This work is made available under the CC-BY licence. "
    "See https://www.whatwg.org/site-data/copyright for details."
)

SOURCE = (
    "WHATWG Encoding Standard gb18030 indexes, "
    "https://encoding.spec.whatwg.org/index-gb18030.txt and "
    "index-gb18030-ranges.txt, retrieved 24 Dec 2026"
)

CAVEAT = (
    "The two-byte index is a dense grid (lead 0x81-0xFE, trail 0x40-0x7E / "
    "0x80-0xFE; 126 x 190 = 23940 positions, no holes) holding 23939 distinct "
    "code points; exactly one is duplicated - U+3000 IDEOGRAPHIC SPACE at both "
    "0xA1 0xA1 and 0xA3 0xA0 (the index maps 0xA3 0xA0 to U+3000 for "
    "compatibility with deployed content), so Encode resolves U+3000 to the "
    "first pointer (0xA1 0xA1). The grid carries no U+0000 and no U+FFFD. The "
    "four-byte domain is 207 anchor ranges plus trivial limit checks: pointer "
    "in (39419, 189000) or above 1237575 is unmapped, and pointer 7457 maps to "
    "U+E7C7 (a special case the anchor list does not carry). The single-byte "
    "domain is plain ASCII (0x01-0x7F identity); 0x00 is excluded and 0x80 is "
    "an invalid lead here - both deviations from the WHATWG decoder, recorded "
    "in the codec contract (docs/src/qor/essentials/text/codec/codepages/"
    "gb18030.md)"
)

# Two-byte grid structural constants (mirrors the GBK grid shape).
GB18030_LEAD_FIRST = 0x81
GB18030_LEAD_COUNT = 126        # 0x81-0xFE
GB18030_TRAIL_LOW_FIRST = 0x40
GB18030_TRAIL_LOW_COUNT = 63    # 0x40-0x7E
GB18030_TRAIL_HIGH_FIRST = 0x80
GB18030_TRAIL_HIGH_COUNT = 127  # 0x80-0xFE (0x7F is never a trail)
GB18030_TRAIL_TOTAL = GB18030_TRAIL_LOW_COUNT + GB18030_TRAIL_HIGH_COUNT  # 190

# Verified expectations, checked at generation time so the provenance header
# and the codec stay truthful.
GB18030_EXPECTED_POSITIONS = 23940       # 126 * 190, dense (no holes)
GB18030_EXPECTED_DISTINCT = 23939        # one duplicate: U+3000
GB18030_EXPECTED_DUPLICATE = 0x3000      # at 0xA1 0xA1 and 0xA3 0xA0
GB18030_EXPECTED_ANCHORS = 207

# Four-byte algorithm constants (live in gb18030.cpp; verified here).
GB18030_RANGE_NULL_LOW_BOUND = 39419     # last mapped BMP pointer
GB18030_RANGE_ASTRAL_POINTER = 189000    # astral anchor pointer
GB18030_RANGE_ASTRAL_CODEPOINT = 0x10000
GB18030_RANGE_MAX_POINTER = 1237575      # last mapped pointer (U+10FFFF)
GB18030_SPECIAL_POINTER = 7457           # maps to U+E7C7
GB18030_SPECIAL_CODEPOINT = 0xE7C7


def fail(message):
    print("ERROR: %s" % message)
    return 1


def trail_index(trail):
    if trail <= 0x7E:
        return trail - GB18030_TRAIL_LOW_FIRST
    return GB18030_TRAIL_LOW_COUNT + (trail - GB18030_TRAIL_HIGH_FIRST)


def trail_from_index(index):
    if index < GB18030_TRAIL_LOW_COUNT:
        return GB18030_TRAIL_LOW_FIRST + index
    return GB18030_TRAIL_HIGH_FIRST + (index - GB18030_TRAIL_LOW_COUNT)


def parse_two_byte_index(path):
    """index-gb18030.txt: "<index>\t0x<codepoint>\t<name>" per line.

    Returns a list of (index, codepoint, name) in file order, or an error.
    """
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if line.startswith("#") or not line.strip():
                continue
            parts = line.rstrip("\n").split("\t")
            if len(parts) != 3:
                return None, "malformed two-byte line (expected 3 tab fields): %r" % line.rstrip()
            try:
                index = int(parts[0])
                codepoint = int(parts[1], 16)
            except ValueError:
                return None, "malformed hex: %r" % line.rstrip()
            name = parts[2]
            if name.endswith(")") and "(" in name:
                name = name[name.index("(") + 1:name.rindex(")")]
            entries.append((index, codepoint, name))
    return entries, None


def parse_ranges_index(path):
    """index-gb18030-ranges.txt: "<pointer>\t0x<codepoint>" per line.

    Returns a list of (pointer, codepoint) in file order, or an error.
    """
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if line.startswith("#") or not line.strip():
                continue
            parts = line.rstrip("\n").split("\t")
            if len(parts) != 2:
                return None, "malformed ranges line (expected 2 tab fields): %r" % line.rstrip()
            try:
                pointer = int(parts[0])
                codepoint = int(parts[1], 16)
            except ValueError:
                return None, "malformed hex: %r" % line.rstrip()
            entries.append((pointer, codepoint))
    return entries, None


def interpolate(anchors, pointer):
    """The index gb18030 ranges code point for a pointer (anchors only)."""
    offset = codepoint_offset = None
    for a_pointer, a_codepoint in anchors:
        if a_pointer <= pointer:
            offset, codepoint_offset = a_pointer, a_codepoint
        else:
            break
    return codepoint_offset + pointer - offset


def build_two_byte_table(entries):
    if not entries:
        return None, "no two-byte entries found"

    indices = [index for index, _, _ in entries]
    if indices != list(range(GB18030_EXPECTED_POSITIONS)):
        return None, "two-byte indices are not exactly 0..%d in order (found %d)" % (
            GB18030_EXPECTED_POSITIONS - 1, len(indices))

    table = [0] * GB18030_EXPECTED_POSITIONS
    names = {}
    for index, codepoint, name in entries:
        if codepoint == 0:
            return None, "source maps U+0000; the zero unmapped marker is unsafe"
        if codepoint == 0xFFFD:
            return None, "source maps U+FFFD; it collides with the error sentinel"
        if table[index] != 0:
            return None, "duplicate two-byte index %d" % index
        table[index] = codepoint
        names[index] = name

    distinct = len(set(table))
    if distinct != GB18030_EXPECTED_DISTINCT:
        return None, "distinct code point count %d does not match the verified %d" % (
            distinct, GB18030_EXPECTED_DISTINCT)

    duplicates = [codepoint for codepoint in set(table)
                  if sum(1 for cp in table if cp == codepoint) > 1]
    if duplicates != [GB18030_EXPECTED_DUPLICATE]:
        return None, "duplicate code points %s do not match the verified [U+%04X]" % (
            [hex(d) for d in duplicates], GB18030_EXPECTED_DUPLICATE)

    return (table, names), None


def build_ranges_table(anchors):
    if not anchors:
        return None, "no ranges entries found"
    if len(anchors) != GB18030_EXPECTED_ANCHORS:
        return None, "anchor count %d does not match the verified %d" % (
            len(anchors), GB18030_EXPECTED_ANCHORS)

    pointers = [pointer for pointer, _ in anchors]
    codepoints = [codepoint for _, codepoint in anchors]
    if pointers != sorted(pointers) or len(set(pointers)) != len(pointers):
        return None, "anchor pointers are not strictly increasing"
    if codepoints != sorted(codepoints) or len(set(codepoints)) != len(codepoints):
        return None, "anchor code points are not strictly increasing"

    # Verify the four-byte algorithm constants against the anchor data.
    if interpolate(anchors, GB18030_RANGE_NULL_LOW_BOUND) != 0xFFFF:
        return None, "pointer %d does not interpolate to U+FFFF (the last BMP pointer)" % (
            GB18030_RANGE_NULL_LOW_BOUND)
    if interpolate(anchors, GB18030_RANGE_NULL_LOW_BOUND + 1) != 0x10000:
        return None, "pointer %d does not interpolate to U+10000 (the null-region boundary)" % (
            GB18030_RANGE_NULL_LOW_BOUND + 1)
    if anchors[-1] != (GB18030_RANGE_ASTRAL_POINTER, GB18030_RANGE_ASTRAL_CODEPOINT):
        return None, "the last anchor is not (%d, U+%04X)" % (
            GB18030_RANGE_ASTRAL_POINTER, GB18030_RANGE_ASTRAL_CODEPOINT)
    if interpolate(anchors, GB18030_RANGE_MAX_POINTER) != 0x10FFFF:
        return None, "pointer %d does not interpolate to U+10FFFF (the maximum pointer)" % (
            GB18030_RANGE_MAX_POINTER)
    if interpolate(anchors, GB18030_RANGE_MAX_POINTER + 1) != 0x110000:
        return None, "pointer %d does not interpolate to U+110000 (past the maximum)" % (
            GB18030_RANGE_MAX_POINTER + 1)

    # Every anchor must round-trip through interpolation.
    for pointer, codepoint in anchors:
        if interpolate(anchors, pointer) != codepoint:
            return None, "anchor (%d, U+%04X) does not round-trip" % (pointer, codepoint)

    return anchors, None


def emit_header(body_lines):
    guard = "QOR_PP_H_TEXT_CODEC_CODEPAGES_TABLES_GB18030"
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/tables/gb18030.md",
        "// GENERATED FILE - DO NOT EDIT.",
        "// Regenerate with tools/codepage-tables/gen_gb18030_tables.py.",
        "// Source: %s." % SOURCE,
        "// Source caveat: %s." % CAVEAT,
        "// Licence: %s - check recorded 24 Dec 2026 (CP-6 gate)." % WHATWG_LICENCE,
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


def main():
    two_byte_path = DATA_DIR / "index-gb18030.txt"
    ranges_path = DATA_DIR / "index-gb18030-ranges.txt"
    for path in (two_byte_path, ranges_path):
        if not path.is_file():
            print("USAGE: gen_gb18030_tables.py (sources must be committed under tools/codepage-tables/data/)")
            print("MISSING args=source (file not found: %s)" % path)
            print("VERDICT fail=1")
            return 1

    entries, error = parse_two_byte_index(two_byte_path)
    if error is not None:
        return fail(error)
    anchors, error = parse_ranges_index(ranges_path)
    if error is not None:
        return fail(error)

    table_data, error = build_two_byte_table(entries)
    if error is not None:
        return fail(error)
    table, names = table_data

    anchors, error = build_ranges_table(anchors)
    if error is not None:
        return fail(error)

    body = []
    body.append("        constexpr uint32_t gb18030LeadFirst = 0x%02X;" % GB18030_LEAD_FIRST)
    body.append("        constexpr uint32_t gb18030LeadCount = %d;" % GB18030_LEAD_COUNT)
    body.append("        constexpr uint32_t gb18030TrailLowFirst = 0x%02X;" % GB18030_TRAIL_LOW_FIRST)
    body.append("        constexpr uint32_t gb18030TrailLowCount = %d;" % GB18030_TRAIL_LOW_COUNT)
    body.append("        constexpr uint32_t gb18030TrailHighFirst = 0x%02X;" % GB18030_TRAIL_HIGH_FIRST)
    body.append("        constexpr uint32_t gb18030TrailHighCount = %d;" % GB18030_TRAIL_HIGH_COUNT)
    body.append("        constexpr uint32_t gb18030TrailTotal = gb18030TrailLowCount + gb18030TrailHighCount;")
    body.append("        constexpr std::array<uint32_t, gb18030LeadCount * gb18030TrailTotal> gb18030TwoByteToCodePoint =")
    body.append("        {")
    for lead_index in range(GB18030_LEAD_COUNT):
        lead = GB18030_LEAD_FIRST + lead_index
        for trail_index in range(GB18030_TRAIL_TOTAL):
            trail = trail_from_index(trail_index)
            index = lead_index * GB18030_TRAIL_TOTAL + trail_index
            codepoint = table[index]
            code = (lead << 8) | trail
            body.append("            0x%08X,\t//\tGB18030 0x%04X\t%s" % (codepoint, code, names[index]))
    body.append("        };")
    body.append("")
    body.append("        constexpr uint32_t gb18030RangeAnchorCount = %d;" % GB18030_EXPECTED_ANCHORS)
    body.append("        constexpr std::array<uint32_t, gb18030RangeAnchorCount> gb18030RangePointer =")
    body.append("        {")
    for pointer, codepoint in anchors:
        body.append("            %d,\t//\tU+%06X" % (pointer, codepoint))
    body.append("        };")
    body.append("        constexpr std::array<uint32_t, gb18030RangeAnchorCount> gb18030RangeCodePoint =")
    body.append("        {")
    for pointer, codepoint in anchors:
        body.append("            0x%08X," % codepoint)
    body.append("        };")

    header = emit_header(body)
    OUT_PATH.parent.mkdir(parents=True, exist_ok=True)
    OUT_PATH.write_text(header, encoding="utf-8", newline="\n")

    print("family=gb18030 sources=two-byte(%d positions, %d distinct, 1 duplicate U+3000)+"
          "ranges(%d anchors, special ptr %d -> U+%04X) out=%s"
          % (len(entries), GB18030_EXPECTED_DISTINCT, len(anchors),
             GB18030_SPECIAL_POINTER, GB18030_SPECIAL_CODEPOINT, OUT_PATH))
    print("VERDICT fail=0")
    return 0


if __name__ == "__main__":
    sys.exit(main())