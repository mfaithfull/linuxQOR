#!/usr/bin/env python3
"""Generate committed code page mapping tables for qor_codec.

Emits one generated C++ header per family under
src/qor/essentials/text/codec/codepages/tables/<family>.h, each carrying a
provenance header (source, licence, retrieval date) per the CP-6 gate: no
table is committed without a recorded licence check.

Task 0 families: isolatin15 (class S exemplar) and euckr (class D exemplar).
Task 3 CJK families: shiftjis (class D, two-byte lead/trail grid),
windows31j (class D, the CP932 superset of the Shift-JIS grid with the
NEC/IBM extension leads), big5 (class D, two-byte lead/trail grid over the
standard Big5 set) and gb2312 (class D, the DERIVED CP936 subset with lead
0xA1-0xF7 / trail 0xA1-0xFE - the GB2312 level region - shared by the
GB_2312-80 (MIB 57) and GB2312 (MIB 2025) registry twins). Later families
(remaining CJK, IBM legacy) extend FAMILY below; the skeleton's argument
parsing, vocabulary read, and provenance emission are the reusable contract.
"""

import argparse
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
TABLES_OUT_DIR = REPO_ROOT / "src" / "qor" / "essentials" / "text" / "codec" / "codepages" / "tables"

UNICODE_INC_LICENCE = (
    "Unicode, Inc. grants the right to freely use the information supplied in "
    "this file in the creation of products supporting the Unicode Standard, and "
    "to make copies in any form for internal or external distribution as long "
    "as this notice remains attached (terms of use: "
    "http://www.unicode.org/terms_of_use.html)"
)

FAMILY = {
    "isolatin15": {
        "source": (
            "ISO/IEC 8859-15:1999 to Unicode mapping (Format A), Unicode, Inc. "
            "public MAPPINGS, https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-15.TXT, "
            "retrieved 23 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 23 Dec 2026 (CP-6 gate).",
        "kind": "single-byte",
    },
    "euckr": {
        "source": (
            "Unified Hangul (KS X 1001) to Unicode table v1.1, Unicode, Inc. "
            "public MAPPINGS, https://www.unicode.org/Public/MAPPINGS/OBSOLETE/EASTASIA/KSC/KSX1001.TXT, "
            "retrieved 23 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 23 Dec 2026 (CP-6 gate).",
        "kind": "euc-kr",
    },
    "shiftjis": {
        "source": (
            "Shift-JIS to Unicode table v2.0, Unicode, Inc. "
            "public MAPPINGS, https://www.unicode.org/Public/MAPPINGS/OBSOLETE/EASTASIA/JIS/SHIFTJIS.TXT, "
            "retrieved 24 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 24 Dec 2026 (CP-6 gate).",
        "caveat": (
            "the source header states these are *possible* mappings only and may not "
            "match every product; used as-is"
        ),
        "kind": "shift-jis",
    },
    "windows31j": {
        "source": (
            "cp932 to Unicode table v2.01, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/WINDOWS), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/WINDOWS/CP932.TXT, "
            "retrieved 24 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 24 Dec 2026 (CP-6 gate).",
        "caveat": (
            "the source is not injective: 396 code points are duplicated between the "
            "base area and the NEC/IBM extension leads (0xED-0xEE vs 0xFA-0xFC), so "
            "Encode resolves a first match; the mapping is used as-is"
        ),
        "kind": "windows-31j",
    },
    "big5": {
        "source": (
            "BIG5 to Unicode table (complete) v2.0, Unicode, Inc. "
            "public MAPPINGS (OBSOLETE/EASTASIA/OTHER), "
            "https://www.unicode.org/Public/MAPPINGS/OBSOLETE/EASTASIA/OTHER/BIG5.TXT, "
            "retrieved 24 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 24 Dec 2026 (CP-6 gate).",
        "caveat": (
            "the source carries no single-byte entries, so the generator emits Big5's "
            "structural ASCII compatibility (bytes 0x01-0x7F identity; byte 0x00 is "
            "excluded because U+0000 collides with the zero unmapped marker); the "
            "source maps 7 codes (0xA15A, 0xA1C3, 0xA1C5, 0xA1FE, 0xA240, 0xA2CC, "
            "0xA2CE) to U+FFFD, so Encode resolves U+FFFD to the first match; the "
            "source header's *possible* mappings caveat applies"
        ),
        "kind": "big5",
    },
    "gb2312": {
        "source": (
            "cp936 to Unicode table v2.01, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/WINDOWS), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/WINDOWS/CP936.TXT, "
            "retrieved 24 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 24 Dec 2026 (CP-6 gate).",
        "caveat": (
            "GB_2312-80 (MIB 57) and GB2312 (MIB 2025) are registry twins sharing "
            "this one table; the table is the DERIVED CP936 subset with lead "
            "0xA1-0xF7 and trail 0xA1-0xFE (the GB2312 level region). The CP936 "
            "region holds 7478 codes versus the GB2312-80 standard count of 7445 "
            "(6763 hanzi + 682 symbols): the +33 divergence is 10 small Roman "
            "numerals (0xA2A1-0xA2AA, U+2170-U+2179), 19 vertical presentation "
            "forms (0xA6E0-0xA6F5, U+FE31-U+FE44 range) and 4 Latin letters "
            "(0xA8BB, 0xA8BD, 0xA8BE, 0xA8C0; U+0251, U+0144, U+0148, U+0261) - "
            "all GBK extensions beyond GB2312-80. The hanzi count (6763, "
            "U+4E00-U+9FA5) matches the standard exactly. Two symbol positions "
            "diverge from a strict-GB2312 reading: 0xA1A4 is U+00B7 MIDDLE DOT "
            "here (a strict reading gives U+30FB) and 0xA1AA is U+2014 EM DASH "
            "here (a strict reading gives U+2015); CP936 is the derivation source, "
            "so its values are used. Single-byte byte 0x80 (U+20AC EURO SIGN) and "
            "byte 0x00 (U+0000) are excluded - the euro sign is a GBK extension "
            "absent from GB2312-80, and U+0000 collides with the zero unmapped "
            "marker. The region is injective (7478 distinct code points, no "
            "duplicates, no U+FFFD), so no first-match asymmetry arises. The "
            "source header's *possible* mappings caveat applies"
        ),
        "kind": "gb2312",
    },
    "gbk": {
        "source": (
            "cp936 to Unicode table v2.01, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/WINDOWS), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/WINDOWS/CP936.TXT, "
            "retrieved 24 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 24 Dec 2026 (CP-6 gate).",
        "caveat": (
            "GBK (MIB 113) is the FULL CP936 table - the superset of the GB2312 "
            "subset shared by GB_2312-80 (MIB 57) and GB2312 (MIB 2025); it has "
            "its own table (tables/gbk.h) and the GB2312 region (lead 0xA1-0xF7, "
            "trail 0xA1-0xFE, 7478 codes) is a subset of it. Structure: lead "
            "0x81-0xFE, trail 0x40-0x7E / 0x80-0xFE (0x7F never a trail); "
            "single-byte 0x01-0x7F ASCII identity plus the 0x80 euro sign "
            "(U+20AC). Byte 0x00 (U+0000) is excluded - it collides with the "
            "zero unmapped marker. The two-byte table is injective (21791 "
            "distinct code points, no duplicates, no U+FFFD) and no single-byte "
            "code point overlaps a two-byte code point, so no first-match "
            "asymmetry arises. The source header's *possible* mappings caveat "
            "applies"
        ),
        "kind": "gbk",
    },
}

# Shift-JIS two-byte structural constants: the documented lead/trail shape.
# The source table is checked against these at generation time (a lead or
# trail outside the ranges is a hard error, not a silent drop).
SHIFTJIS_LEAD_LOW_FIRST = 0x81
SHIFTJIS_LEAD_LOW_COUNT = 31      # 0x81-0x9F
SHIFTJIS_LEAD_HIGH_FIRST = 0xE0
SHIFTJIS_LEAD_HIGH_COUNT = 29     # 0xE0-0xFC
SHIFTJIS_TRAIL_LOW_FIRST = 0x40
SHIFTJIS_TRAIL_LOW_COUNT = 63     # 0x40-0x7E
SHIFTJIS_TRAIL_HIGH_FIRST = 0x80
SHIFTJIS_TRAIL_HIGH_COUNT = 125   # 0x80-0xFC (0x7F is never a trail)


def shiftjis_lead_index(lead):
    if lead <= 0x9F:
        return lead - SHIFTJIS_LEAD_LOW_FIRST
    return SHIFTJIS_LEAD_LOW_COUNT + (lead - SHIFTJIS_LEAD_HIGH_FIRST)


def shiftjis_lead_from_index(index):
    if index < SHIFTJIS_LEAD_LOW_COUNT:
        return SHIFTJIS_LEAD_LOW_FIRST + index
    return SHIFTJIS_LEAD_HIGH_FIRST + (index - SHIFTJIS_LEAD_LOW_COUNT)


def shiftjis_trail_index(trail):
    if trail <= 0x7E:
        return trail - SHIFTJIS_TRAIL_LOW_FIRST
    return SHIFTJIS_TRAIL_LOW_COUNT + (trail - SHIFTJIS_TRAIL_HIGH_FIRST)


def shiftjis_trail_from_index(index):
    if index < SHIFTJIS_TRAIL_LOW_COUNT:
        return SHIFTJIS_TRAIL_LOW_FIRST + index
    return SHIFTJIS_TRAIL_HIGH_FIRST + (index - SHIFTJIS_TRAIL_LOW_COUNT)


# Windows-31J (CP932) two-byte structural constants: identical lead/trail shape
# to Shift-JIS; the difference is the content within those ranges (the
# NEC/IBM extension leads 0xED-0xEE and the user-defined 0xFA-0xFC). The
# source table is checked against these at generation time (a lead or trail
# outside the ranges is a hard error, not a silent drop).
WINDOWS31J_LEAD_LOW_FIRST = 0x81
WINDOWS31J_LEAD_LOW_COUNT = 31      # 0x81-0x9F
WINDOWS31J_LEAD_HIGH_FIRST = 0xE0
WINDOWS31J_LEAD_HIGH_COUNT = 29     # 0xE0-0xFC
WINDOWS31J_TRAIL_LOW_FIRST = 0x40
WINDOWS31J_TRAIL_LOW_COUNT = 63     # 0x40-0x7E
WINDOWS31J_TRAIL_HIGH_FIRST = 0x80
WINDOWS31J_TRAIL_HIGH_COUNT = 125   # 0x80-0xFC (0x7F is never a trail)


def windows31j_lead_index(lead):
    if lead <= 0x9F:
        return lead - WINDOWS31J_LEAD_LOW_FIRST
    return WINDOWS31J_LEAD_LOW_COUNT + (lead - WINDOWS31J_LEAD_HIGH_FIRST)


def windows31j_lead_from_index(index):
    if index < WINDOWS31J_LEAD_LOW_COUNT:
        return WINDOWS31J_LEAD_LOW_FIRST + index
    return WINDOWS31J_LEAD_HIGH_FIRST + (index - WINDOWS31J_LEAD_LOW_COUNT)


def windows31j_trail_index(trail):
    if trail <= 0x7E:
        return trail - WINDOWS31J_TRAIL_LOW_FIRST
    return WINDOWS31J_TRAIL_LOW_COUNT + (trail - WINDOWS31J_TRAIL_HIGH_FIRST)


def windows31j_trail_from_index(index):
    if index < WINDOWS31J_TRAIL_LOW_COUNT:
        return WINDOWS31J_TRAIL_LOW_FIRST + index
    return WINDOWS31J_TRAIL_HIGH_FIRST + (index - WINDOWS31J_TRAIL_LOW_COUNT)


# Big5 two-byte structural constants: a single lead range (0xA1-0xF9) and two
# trail ranges (0x40-0x7E and 0xA1-0xFE; 0x7F is never a trail). The source
# table is checked against these at generation time (a lead or trail outside
# the ranges is a hard error, not a silent drop).
BIG5_LEAD_FIRST = 0xA1
BIG5_LEAD_COUNT = 89       # 0xA1-0xF9
BIG5_TRAIL_LOW_FIRST = 0x40
BIG5_TRAIL_LOW_COUNT = 63  # 0x40-0x7E
BIG5_TRAIL_HIGH_FIRST = 0xA1
BIG5_TRAIL_HIGH_COUNT = 94 # 0xA1-0xFE (0x7F is never a trail)


def big5_lead_index(lead):
    return lead - BIG5_LEAD_FIRST


def big5_lead_from_index(index):
    return BIG5_LEAD_FIRST + index


def big5_trail_index(trail):
    if trail <= 0x7E:
        return trail - BIG5_TRAIL_LOW_FIRST
    return BIG5_TRAIL_LOW_COUNT + (trail - BIG5_TRAIL_HIGH_FIRST)


def big5_trail_from_index(index):
    if index < BIG5_TRAIL_LOW_COUNT:
        return BIG5_TRAIL_LOW_FIRST + index
    return BIG5_TRAIL_HIGH_FIRST + (index - BIG5_TRAIL_LOW_COUNT)


# GB2312 two-byte structural constants: a single lead range (0xA1-0xF7) and a
# single contiguous trail range (0xA1-0xFE). The table is the DERIVED CP936
# subset within these ranges (the GB2312 level region); the generator filters
# CP936 entries to the region and checks the verified count at generation time
# (a count divergence from the GB2312-80 standard is a hard error, not a silent
# drop - it is documented in the provenance header and the contract doc).
GB2312_LEAD_FIRST = 0xA1
GB2312_LEAD_COUNT = 87       # 0xA1-0xF7
GB2312_TRAIL_FIRST = 0xA1
GB2312_TRAIL_COUNT = 94      # 0xA1-0xFE
GB2312_EXPECTED_REGION_COUNT = 7478   # verified CP936 region count (GB2312-80 standard: 7445)
GB2312_EXPECTED_HANZI_COUNT = 6763    # verified hanzi count (U+4E00-U+9FA5)


def gb2312_lead_index(lead):
    return lead - GB2312_LEAD_FIRST


def gb2312_trail_index(trail):
    return trail - GB2312_TRAIL_FIRST


# GBK two-byte structural constants: a single contiguous lead range (0x81-0xFE)
# and two trail ranges (0x40-0x7E and 0x80-0xFE; 0x7F is never a trail). The
# table is the FULL CP936 mapping (the superset of the GB2312 subset); the
# generator checks the verified two-byte count at generation time (a divergence
# is a hard error, not a silent drop - it is documented in the provenance header
# and the contract doc).
GBK_LEAD_FIRST = 0x81
GBK_LEAD_COUNT = 126        # 0x81-0xFE
GBK_TRAIL_LOW_FIRST = 0x40
GBK_TRAIL_LOW_COUNT = 63    # 0x40-0x7E
GBK_TRAIL_HIGH_FIRST = 0x80
GBK_TRAIL_HIGH_COUNT = 127  # 0x80-0xFE (0x7F is never a trail)
GBK_EXPECTED_TWO_BYTE_COUNT = 21791   # verified full-CP936 two-byte count


def gbk_lead_index(lead):
    return lead - GBK_LEAD_FIRST


def gbk_lead_from_index(index):
    return GBK_LEAD_FIRST + index


def gbk_trail_index(trail):
    if trail <= 0x7E:
        return trail - GBK_TRAIL_LOW_FIRST
    return GBK_TRAIL_LOW_COUNT + (trail - GBK_TRAIL_HIGH_FIRST)


def gbk_trail_from_index(index):
    if index < GBK_TRAIL_LOW_COUNT:
        return GBK_TRAIL_LOW_FIRST + index
    return GBK_TRAIL_HIGH_FIRST + (index - GBK_TRAIL_LOW_COUNT)


def fail(message):
    print("ERROR: %s" % message)
    return 1


def parse_format_a(path):
    """Parse a Unicode Format A mapping file: <hex> <hex> # name per line.

    Tolerates the two comment dialects in the committed sources: SHIFTJIS.TXT
    writes the comment as "# NAME" (the '#' its own token) while CP932.TXT
    writes "#NAME" (glued to the name). It also tolerates single-byte
    placeholder lines that carry no Unicode value ("#UNDEFINED",
    "#DBCS LEAD BYTE"), which parse as a zero (unmapped) value.
    """
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("0x"):
                continue
            parts = line.split()
            if len(parts) < 1:
                return None, "malformed line: %r" % line.rstrip()
            try:
                first = int(parts[0], 16)
            except ValueError:
                return None, "malformed hex: %r" % line.rstrip()
            hashIndex = line.find("#")
            name = line[hashIndex + 1:].strip() if hashIndex != -1 else ""
            if len(parts) >= 2 and parts[1].startswith("#"):
                second = 0
            else:
                try:
                    second = int(parts[1], 16)
                except (ValueError, IndexError):
                    return None, "malformed hex: %r" % line.rstrip()
            entries.append((first, second, name))
    return entries, None


def emit_header(family, meta, body_lines):
    guard = "QOR_PP_H_TEXT_CODEC_CODEPAGES_TABLES_%s" % family.upper()
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/tables/%s.md" % family,
        "// GENERATED FILE - DO NOT EDIT.",
        "// Regenerate with tools/codepage-tables/gen_codepage_tables.py --family %s --source <source>." % family,
        "// Source: %s." % meta["source"],
    ]
    if "caveat" in meta:
        lines.append("// Source caveat: %s." % meta["caveat"])
    lines.extend([
        "// Licence: %s" % meta["licence"],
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
    ])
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


def build_isolatin15(entries):
    if len(entries) != 256:
        return None, "expected 256 entries, found %d" % len(entries), False
    positions = [byte for byte, _, _ in entries]
    if positions != list(range(256)):
        return None, "byte positions are not exactly 0x00..0xFF in order", False
    codepoints = {cp for _, cp, _ in entries}
    injective = len(codepoints) == 256
    body = [
        "        constexpr std::array<uint32_t, 0x100> isolatin15ByteToCodePoint =",
        "        {",
    ]
    for byte, cp, name in entries:
        body.append("            0x%08X,\t//\t%s" % (cp, name))
    body.append("        };")
    return emit_header("isolatin15", FAMILY["isolatin15"], body), None, injective


def build_euckr(entries):
    if not entries:
        return None, "no entries found", False
    if any(cp == 0 for _, cp, _ in entries):
        return None, "source maps U+0000; the zero unmapped marker is unsafe", False
    coordinates = [ks for ks, _, _ in entries]
    ks_min = min(coordinates)
    ks_max = max(coordinates)
    count = ks_max - ks_min + 1
    table = [0] * count
    names = {}
    for ks, cp, name in entries:
        index = ks - ks_min
        if table[index] != 0:
            return None, "duplicate KS coordinate 0x%04X" % ks, False
        table[index] = cp
        names[ks] = name
    codepoints = {cp for _, cp, _ in entries}
    injective = len(codepoints) == len(entries)
    body = [
        "        constexpr uint32_t euckrKsCoordinateMin = 0x%04X;" % ks_min,
        "        constexpr uint32_t euckrKsCoordinateCount = 0x%04X;" % count,
        "        constexpr std::array<uint32_t, 0x%04X> euckrKsToCodePoint =" % count,
        "        {",
    ]
    for index, cp in enumerate(table):
        ks = ks_min + index
        euc = ks + 0x8080
        if cp == 0:
            body.append("            0x00000000,\t//\tunmapped (EUC 0x%04X)" % euc)
        else:
            body.append("            0x%08X,\t//\tEUC 0x%04X\t%s" % (cp, euc, names[ks]))
    body.append("        };")
    return emit_header("euckr", FAMILY["euckr"], body), None, injective


def build_shiftjis(entries):
    if not entries:
        return None, "no entries found", False
    if any(cp == 0 for _, cp, _ in entries):
        return None, "source maps U+0000; the zero unmapped marker is unsafe", False

    single = {}
    double = {}
    for code, cp, name in entries:
        if code in single or code in double:
            return None, "duplicate source code 0x%04X" % code, False
        if code < 0x100:
            if not (0x20 <= code <= 0x7E or 0xA1 <= code <= 0xDF):
                return None, "single-byte 0x%02X outside the JIS X 0201 roman/katakana domain" % code, False
            single[code] = (cp, name)
        else:
            lead, trail = code >> 8, code & 0xFF
            if not (SHIFTJIS_LEAD_LOW_FIRST <= lead <= 0x9F or SHIFTJIS_LEAD_HIGH_FIRST <= lead <= 0xFC):
                return None, "lead 0x%02X outside the documented Shift-JIS lead ranges" % lead, False
            if not (SHIFTJIS_TRAIL_LOW_FIRST <= trail <= 0x7E or SHIFTJIS_TRAIL_HIGH_FIRST <= trail <= 0xFC):
                return None, "trail 0x%02X outside the documented Shift-JIS trail ranges" % trail, False
            double[code] = (cp, name)

    lead_total = SHIFTJIS_LEAD_LOW_COUNT + SHIFTJIS_LEAD_HIGH_COUNT
    trail_total = SHIFTJIS_TRAIL_LOW_COUNT + SHIFTJIS_TRAIL_HIGH_COUNT
    table = [0] * (lead_total * trail_total)
    for code, (cp, _) in double.items():
        index = shiftjis_lead_index(code >> 8) * trail_total + shiftjis_trail_index(code & 0xFF)
        if table[index] != 0:
            return None, "duplicate Shift-JIS code 0x%04X" % code, False
        table[index] = cp

    codepoints = {cp for _, cp, _ in entries}
    injective = len(codepoints) == len(entries)

    body = [
        "        constexpr uint32_t shiftjisLeadLowFirst = 0x%02X;" % SHIFTJIS_LEAD_LOW_FIRST,
        "        constexpr uint32_t shiftjisLeadLowCount = %d;" % SHIFTJIS_LEAD_LOW_COUNT,
        "        constexpr uint32_t shiftjisLeadHighFirst = 0x%02X;" % SHIFTJIS_LEAD_HIGH_FIRST,
        "        constexpr uint32_t shiftjisLeadHighCount = %d;" % SHIFTJIS_LEAD_HIGH_COUNT,
        "        constexpr uint32_t shiftjisTrailLowFirst = 0x%02X;" % SHIFTJIS_TRAIL_LOW_FIRST,
        "        constexpr uint32_t shiftjisTrailLowCount = %d;" % SHIFTJIS_TRAIL_LOW_COUNT,
        "        constexpr uint32_t shiftjisTrailHighFirst = 0x%02X;" % SHIFTJIS_TRAIL_HIGH_FIRST,
        "        constexpr uint32_t shiftjisTrailHighCount = %d;" % SHIFTJIS_TRAIL_HIGH_COUNT,
        "        constexpr uint32_t shiftjisLeadTotal = shiftjisLeadLowCount + shiftjisLeadHighCount;",
        "        constexpr uint32_t shiftjisTrailTotal = shiftjisTrailLowCount + shiftjisTrailHighCount;",
        "        constexpr std::array<uint32_t, 0x100> shiftjisByteToCodePoint =",
        "        {",
    ]
    for b in range(0x100):
        if b in single:
            cp, name = single[b]
            body.append("            0x%08X,\t//\t%s" % (cp, name))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    body.append("        constexpr std::array<uint32_t, shiftjisLeadTotal * shiftjisTrailTotal> shiftjisTwoByteToCodePoint =")
    body.append("        {")
    for lead_index in range(lead_total):
        lead = shiftjis_lead_from_index(lead_index)
        for trail_index in range(trail_total):
            trail = shiftjis_trail_from_index(trail_index)
            code = (lead << 8) | trail
            cp = table[lead_index * trail_total + trail_index]
            if cp == 0:
                body.append("            0x00000000,\t//\tunmapped (SJIS 0x%04X)" % code)
            else:
                body.append("            0x%08X,\t//\tSJIS 0x%04X\t%s" % (cp, code, double[code][1]))
    body.append("        };")
    return emit_header("shiftjis", FAMILY["shiftjis"], body), None, injective


def build_windows31j(entries):
    if not entries:
        return None, "no entries found", False

    single = {}
    double = {}
    for code, cp, name in entries:
        if code < 0x100:
            # Single-byte. Only bytes with a non-zero Unicode value are mapped.
            # U+0000 (byte 0x00) collides with the zero unmapped marker used by
            # the Shift_JIS machinery, so it is excluded (NULL is not encoded);
            # the source's undefined and DBCS-lead placeholder lines also carry
            # a zero value and are skipped here.
            if cp == 0:
                continue
            if code in single:
                return None, "duplicate source code 0x%02X" % code, False
            single[code] = (cp, name)
        else:
            lead, trail = code >> 8, code & 0xFF
            if not (WINDOWS31J_LEAD_LOW_FIRST <= lead <= 0x9F or WINDOWS31J_LEAD_HIGH_FIRST <= lead <= 0xFC):
                return None, "lead 0x%02X outside the documented Windows-31J lead ranges" % lead, False
            if not (WINDOWS31J_TRAIL_LOW_FIRST <= trail <= 0x7E or WINDOWS31J_TRAIL_HIGH_FIRST <= trail <= 0xFC):
                return None, "trail 0x%02X outside the documented Windows-31J trail ranges" % trail, False
            if code in double:
                return None, "duplicate source code 0x%04X" % code, False
            double[code] = (cp, name)

    lead_total = WINDOWS31J_LEAD_LOW_COUNT + WINDOWS31J_LEAD_HIGH_COUNT
    trail_total = WINDOWS31J_TRAIL_LOW_COUNT + WINDOWS31J_TRAIL_HIGH_COUNT
    table = [0] * (lead_total * trail_total)
    for code, (cp, _) in double.items():
        index = windows31j_lead_index(code >> 8) * trail_total + windows31j_trail_index(code & 0xFF)
        if table[index] != 0:
            return None, "duplicate Windows-31J code 0x%04X" % code, False
        table[index] = cp

    mapped = [(cp, _) for _, cp, _ in entries if cp != 0]
    codepoints = {cp for cp, _ in mapped}
    injective = len(codepoints) == len(mapped)

    body = [
        "        constexpr uint32_t windows31jLeadLowFirst = 0x%02X;" % WINDOWS31J_LEAD_LOW_FIRST,
        "        constexpr uint32_t windows31jLeadLowCount = %d;" % WINDOWS31J_LEAD_LOW_COUNT,
        "        constexpr uint32_t windows31jLeadHighFirst = 0x%02X;" % WINDOWS31J_LEAD_HIGH_FIRST,
        "        constexpr uint32_t windows31jLeadHighCount = %d;" % WINDOWS31J_LEAD_HIGH_COUNT,
        "        constexpr uint32_t windows31jTrailLowFirst = 0x%02X;" % WINDOWS31J_TRAIL_LOW_FIRST,
        "        constexpr uint32_t windows31jTrailLowCount = %d;" % WINDOWS31J_TRAIL_LOW_COUNT,
        "        constexpr uint32_t windows31jTrailHighFirst = 0x%02X;" % WINDOWS31J_TRAIL_HIGH_FIRST,
        "        constexpr uint32_t windows31jTrailHighCount = %d;" % WINDOWS31J_TRAIL_HIGH_COUNT,
        "        constexpr uint32_t windows31jLeadTotal = windows31jLeadLowCount + windows31jLeadHighCount;",
        "        constexpr uint32_t windows31jTrailTotal = windows31jTrailLowCount + windows31jTrailHighCount;",
        "        constexpr std::array<uint32_t, 0x100> windows31jByteToCodePoint =",
        "        {",
    ]
    for b in range(0x100):
        if b in single:
            cp, name = single[b]
            body.append("            0x%08X,\t//\t%s" % (cp, name))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    body.append("        constexpr std::array<uint32_t, windows31jLeadTotal * windows31jTrailTotal> windows31jTwoByteToCodePoint =")
    body.append("        {")
    for lead_index in range(lead_total):
        lead = windows31j_lead_from_index(lead_index)
        for trail_index in range(trail_total):
            trail = windows31j_trail_from_index(trail_index)
            code = (lead << 8) | trail
            cp = table[lead_index * trail_total + trail_index]
            if cp == 0:
                body.append("            0x00000000,\t//\tunmapped (W31J 0x%04X)" % code)
            else:
                body.append("            0x%08X,\t//\tW31J 0x%04X\t%s" % (cp, code, double[code][1]))
    body.append("        };")
    return emit_header("windows31j", FAMILY["windows31j"], body), None, injective


def build_big5(entries):
    if not entries:
        return None, "no entries found", False

    single = {}
    double = {}
    for code, cp, name in entries:
        if code < 0x100:
            # Single-byte. The source carries no single-byte entries; if one
            # ever appeared, only non-zero values are mapped and U+0000 is
            # excluded (it collides with the zero unmapped marker).
            if cp == 0:
                continue
            if code in single:
                return None, "duplicate source code 0x%02X" % code, False
            single[code] = (cp, name)
        else:
            lead, trail = code >> 8, code & 0xFF
            if not (BIG5_LEAD_FIRST <= lead <= BIG5_LEAD_FIRST + BIG5_LEAD_COUNT - 1):
                return None, "lead 0x%02X outside the documented Big5 lead range" % lead, False
            if not (BIG5_TRAIL_LOW_FIRST <= trail <= 0x7E or BIG5_TRAIL_HIGH_FIRST <= trail <= 0xFE):
                return None, "trail 0x%02X outside the documented Big5 trail ranges" % trail, False
            if code in double:
                return None, "duplicate source code 0x%04X" % code, False
            double[code] = (cp, name)

    # Big5 is ASCII-compatible: the generator emits the structural identity
    # mapping for bytes 0x01-0x7F (the source lists no single-byte entries).
    # Byte 0x00 (U+0000) is excluded because U+0000 collides with the zero
    # unmapped marker used by the table machinery.
    for b in range(0x01, 0x80):
        if b in single:
            return None, "source maps single-byte 0x%02X, conflicting with the structural ASCII identity" % b, False
        single[b] = (b, "ASCII 0x%02X" % b)

    lead_total = BIG5_LEAD_COUNT
    trail_total = BIG5_TRAIL_LOW_COUNT + BIG5_TRAIL_HIGH_COUNT
    table = [0] * (lead_total * trail_total)
    for code, (cp, _) in double.items():
        index = big5_lead_index(code >> 8) * trail_total + big5_trail_index(code & 0xFF)
        if table[index] != 0:
            return None, "duplicate Big5 code 0x%04X" % code, False
        table[index] = cp

    mapped = [(cp, _) for _, cp, _ in entries if cp != 0]
    codepoints = {cp for cp, _ in mapped}
    injective = len(codepoints) == len(mapped)

    body = [
        "        constexpr uint32_t big5LeadFirst = 0x%02X;" % BIG5_LEAD_FIRST,
        "        constexpr uint32_t big5LeadCount = %d;" % BIG5_LEAD_COUNT,
        "        constexpr uint32_t big5TrailLowFirst = 0x%02X;" % BIG5_TRAIL_LOW_FIRST,
        "        constexpr uint32_t big5TrailLowCount = %d;" % BIG5_TRAIL_LOW_COUNT,
        "        constexpr uint32_t big5TrailHighFirst = 0x%02X;" % BIG5_TRAIL_HIGH_FIRST,
        "        constexpr uint32_t big5TrailHighCount = %d;" % BIG5_TRAIL_HIGH_COUNT,
        "        constexpr uint32_t big5TrailTotal = big5TrailLowCount + big5TrailHighCount;",
        "        constexpr std::array<uint32_t, 0x100> big5ByteToCodePoint =",
        "        {",
    ]
    for b in range(0x100):
        if b in single:
            cp, name = single[b]
            body.append("            0x%08X,\t//\t%s" % (cp, name))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    body.append("        constexpr std::array<uint32_t, big5LeadCount * big5TrailTotal> big5TwoByteToCodePoint =")
    body.append("        {")
    for lead_index in range(lead_total):
        lead = big5_lead_from_index(lead_index)
        for trail_index in range(trail_total):
            trail = big5_trail_from_index(trail_index)
            code = (lead << 8) | trail
            cp = table[lead_index * trail_total + trail_index]
            if cp == 0:
                body.append("            0x00000000,\t//\tunmapped (BIG5 0x%04X)" % code)
            else:
                body.append("            0x%08X,\t//\tBIG5 0x%04X\t%s" % (cp, code, double[code][1]))
    body.append("        };")
    return emit_header("big5", FAMILY["big5"], body), None, injective


def build_gb2312(entries):
    if not entries:
        return None, "no entries found", False

    single = {}
    double = {}
    for code, cp, name in entries:
        if code < 0x100:
            # Single-byte. Only the ASCII identity range 0x01-0x7F is part of
            # GB2312. Byte 0x00 (U+0000) is excluded (collides with the zero
            # unmapped marker); byte 0x80 (U+20AC EURO SIGN) is a GBK extension
            # absent from GB2312-80 and is excluded; the DBCS-lead placeholder
            # lines (0x81-0xA0) and 0xFF carry a zero value and are skipped.
            if cp == 0:
                continue
            if code == 0x80:
                continue
            if not (0x01 <= code <= 0x7F):
                return None, "unexpected single-byte 0x%02X" % code, False
            if code in single:
                return None, "duplicate source code 0x%02X" % code, False
            if cp != code:
                return None, "single-byte 0x%02X maps to U+%04X, not the ASCII identity" % (code, cp), False
            single[code] = (cp, name)
        else:
            lead, trail = code >> 8, code & 0xFF
            # Derivation filter: keep only the GB2312 level region (lead
            # 0xA1-0xF7, trail 0xA1-0xFE). Everything else in CP936 belongs to
            # the GBK superset (MIB 113), not GB2312.
            if not (GB2312_LEAD_FIRST <= lead <= GB2312_LEAD_FIRST + GB2312_LEAD_COUNT - 1):
                continue
            if not (GB2312_TRAIL_FIRST <= trail <= GB2312_TRAIL_FIRST + GB2312_TRAIL_COUNT - 1):
                continue
            if code in double:
                return None, "duplicate source code 0x%04X" % code, False
            if cp == 0:
                return None, "source maps U+0000 inside the GB2312 region; the zero unmapped marker is unsafe", False
            double[code] = (cp, name)

    lead_total = GB2312_LEAD_COUNT
    trail_total = GB2312_TRAIL_COUNT
    table = [0] * (lead_total * trail_total)
    for code, (cp, _) in double.items():
        index = gb2312_lead_index(code >> 8) * trail_total + gb2312_trail_index(code & 0xFF)
        if table[index] != 0:
            return None, "duplicate GB2312 code 0x%04X" % code, False
        table[index] = cp

    # Verify the derived count against the GB2312-80 standard at generation
    # time. The CP936 region holds 7478 codes (the standard count is 7445; the
    # +33 divergence is documented, not silently accepted). A change in either
    # count is a hard error so the provenance header stays truthful.
    if len(double) != GB2312_EXPECTED_REGION_COUNT:
        return None, "GB2312 region count %d does not match the verified %d" % (len(double), GB2312_EXPECTED_REGION_COUNT), False
    hanzi = sum(1 for _, (cp, _) in double.items() if 0x4E00 <= cp <= 0x9FA5)
    if hanzi != GB2312_EXPECTED_HANZI_COUNT:
        return None, "GB2312 hanzi count %d does not match the verified %d" % (hanzi, GB2312_EXPECTED_HANZI_COUNT), False

    codepoints = {cp for _, (cp, _) in double.items()}
    injective = len(codepoints) == len(double)

    body = [
        "        constexpr uint32_t gb2312LeadFirst = 0x%02X;" % GB2312_LEAD_FIRST,
        "        constexpr uint32_t gb2312LeadCount = %d;" % GB2312_LEAD_COUNT,
        "        constexpr uint32_t gb2312TrailFirst = 0x%02X;" % GB2312_TRAIL_FIRST,
        "        constexpr uint32_t gb2312TrailCount = %d;" % GB2312_TRAIL_COUNT,
        "        constexpr std::array<uint32_t, 0x100> gb2312ByteToCodePoint =",
        "        {",
    ]
    for b in range(0x100):
        if b in single:
            cp, name = single[b]
            body.append("            0x%08X,\t//\t%s" % (cp, name))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    body.append("        constexpr std::array<uint32_t, gb2312LeadCount * gb2312TrailCount> gb2312TwoByteToCodePoint =")
    body.append("        {")
    for lead_index in range(lead_total):
        lead = GB2312_LEAD_FIRST + lead_index
        for trail_index in range(trail_total):
            trail = GB2312_TRAIL_FIRST + trail_index
            code = (lead << 8) | trail
            cp = table[lead_index * trail_total + trail_index]
            if cp == 0:
                body.append("            0x00000000,\t//\tunmapped (GB2312 0x%04X)" % code)
            else:
                body.append("            0x%08X,\t//\tGB2312 0x%04X\t%s" % (cp, code, double[code][1]))
    body.append("        };")
    return emit_header("gb2312", FAMILY["gb2312"], body), None, injective


def build_gbk(entries):
    if not entries:
        return None, "no entries found", False

    single = {}
    double = {}
    for code, cp, name in entries:
        if code < 0x100:
            # Single-byte. 0x00 (U+0000) is excluded (collides with the zero
            # unmapped marker); the DBCS-lead placeholder lines (0x81-0xFF) and
            # 0xFF carry a zero value and are skipped. 0x01-0x7F are the ASCII
            # identity; 0x80 is the euro sign (U+20AC), a GBK single-byte
            # extension absent from GB2312-80.
            if cp == 0:
                continue
            if code == 0x80:
                if cp != 0x20AC:
                    return None, "single-byte 0x80 maps to U+%04X, expected the euro sign U+20AC" % cp, False
                if code in single:
                    return None, "duplicate source code 0x80", False
                single[code] = (cp, name)
                continue
            if not (0x01 <= code <= 0x7F):
                return None, "unexpected single-byte 0x%02X" % code, False
            if code in single:
                return None, "duplicate source code 0x%02X" % code, False
            if cp != code:
                return None, "single-byte 0x%02X maps to U+%04X, not the ASCII identity" % (code, cp), False
            single[code] = (cp, name)
        else:
            lead, trail = code >> 8, code & 0xFF
            if not (GBK_LEAD_FIRST <= lead <= GBK_LEAD_FIRST + GBK_LEAD_COUNT - 1):
                return None, "lead 0x%02X outside the documented GBK lead range" % lead, False
            if not (GBK_TRAIL_LOW_FIRST <= trail <= 0x7E or GBK_TRAIL_HIGH_FIRST <= trail <= 0xFE):
                return None, "trail 0x%02X outside the documented GBK trail ranges" % trail, False
            if code in double:
                return None, "duplicate source code 0x%04X" % code, False
            if cp == 0:
                return None, "source maps U+0000 inside the GBK two-byte table; the zero unmapped marker is unsafe", False
            double[code] = (cp, name)

    lead_total = GBK_LEAD_COUNT
    trail_total = GBK_TRAIL_LOW_COUNT + GBK_TRAIL_HIGH_COUNT
    table = [0] * (lead_total * trail_total)
    for code, (cp, _) in double.items():
        index = gbk_lead_index(code >> 8) * trail_total + gbk_trail_index(code & 0xFF)
        if table[index] != 0:
            return None, "duplicate GBK code 0x%04X" % code, False
        table[index] = cp

    # Verify the full-CP936 two-byte count at generation time so the provenance
    # header stays truthful.
    if len(double) != GBK_EXPECTED_TWO_BYTE_COUNT:
        return None, "GBK two-byte count %d does not match the verified %d" % (len(double), GBK_EXPECTED_TWO_BYTE_COUNT), False

    codepoints = {cp for _, (cp, _) in double.items()}
    injective = len(codepoints) == len(double)

    body = [
        "        constexpr uint32_t gbkLeadFirst = 0x%02X;" % GBK_LEAD_FIRST,
        "        constexpr uint32_t gbkLeadCount = %d;" % GBK_LEAD_COUNT,
        "        constexpr uint32_t gbkTrailLowFirst = 0x%02X;" % GBK_TRAIL_LOW_FIRST,
        "        constexpr uint32_t gbkTrailLowCount = %d;" % GBK_TRAIL_LOW_COUNT,
        "        constexpr uint32_t gbkTrailHighFirst = 0x%02X;" % GBK_TRAIL_HIGH_FIRST,
        "        constexpr uint32_t gbkTrailHighCount = %d;" % GBK_TRAIL_HIGH_COUNT,
        "        constexpr uint32_t gbkTrailTotal = gbkTrailLowCount + gbkTrailHighCount;",
        "        constexpr std::array<uint32_t, 0x100> gbkByteToCodePoint =",
        "        {",
    ]
    for b in range(0x100):
        if b in single:
            cp, name = single[b]
            body.append("            0x%08X,\t//\t%s" % (cp, name))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    body.append("        constexpr std::array<uint32_t, gbkLeadCount * gbkTrailTotal> gbkTwoByteToCodePoint =")
    body.append("        {")
    for lead_index in range(lead_total):
        lead = gbk_lead_from_index(lead_index)
        for trail_index in range(trail_total):
            trail = gbk_trail_from_index(trail_index)
            code = (lead << 8) | trail
            cp = table[lead_index * trail_total + trail_index]
            if cp == 0:
                body.append("            0x00000000,\t//\tunmapped (GBK 0x%04X)" % code)
            else:
                body.append("            0x%08X,\t//\tGBK 0x%04X\t%s" % (cp, code, double[code][1]))
    body.append("        };")
    return emit_header("gbk", FAMILY["gbk"], body), None, injective


BUILDERS = {
    "isolatin15": build_isolatin15,
    "euckr": build_euckr,
    "shiftjis": build_shiftjis,
    "windows31j": build_windows31j,
    "big5": build_big5,
    "gb2312": build_gb2312,
    "gbk": build_gbk,
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", required=True, help="family table source file (e.g. tools/codepage-tables/data/8859-15.TXT)")
    parser.add_argument("--family", required=True, choices=sorted(FAMILY), help="table family to generate")
    parser.add_argument("--out", required=True, help="generated header destination (normally src/qor/essentials/text/codec/codepages/tables/<family>.h)")
    args = parser.parse_args()

    meta = FAMILY[args.family]
    source = Path(args.source)
    if not source.is_file():
        print("USAGE: gen_codepage_tables.py --source <file> --family <family> --out <header>")
        print("MISSING args=source (file not found: %s)" % source)
        print("VERDICT fail=1")
        return 1

    entries, error = parse_format_a(source)
    if error is not None:
        return fail(error)

    result = BUILDERS[args.family](entries)
    if result[0] is None:
        return fail(result[1])

    header, _, injective = result
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(header, encoding="utf-8", newline="\n")

    print("family=%s source=%s entries=%d injective=%s out=%s" % (
        args.family, meta["source"].split(",")[0], len(entries), injective, out))
    print("VERDICT fail=0")
    return 0


if __name__ == "__main__":
    sys.exit(main())