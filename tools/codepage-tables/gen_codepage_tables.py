#!/usr/bin/env python3
"""Generate committed code page mapping tables for qor_codec.

Emits one generated C++ header per family under
src/qor/essentials/text/codec/codepages/tables/<family>.h, each carrying a
provenance header (source, licence, retrieval date) per the CP-6 gate: no
table is committed without a recorded licence check.

Task 0 families: isolatin15 (class S exemplar) and euckr (class D exemplar).
Later families (WHATWG single-byte, CJK, IBM legacy) extend FAMILY below;
the skeleton's argument parsing, vocabulary read, and provenance emission
are the reusable contract.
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
}


def fail(message):
    print("ERROR: %s" % message)
    return 1


def parse_format_a(path):
    """Parse a Unicode Format A mapping file: <hex> <hex> # name per line."""
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("0x"):
                continue
            parts = line.split()
            if len(parts) < 2:
                return None, "malformed line: %r" % line.rstrip()
            try:
                first = int(parts[0], 16)
                second = int(parts[1], 16)
            except ValueError:
                return None, "malformed hex: %r" % line.rstrip()
            name = " ".join(parts[3:]) if len(parts) > 3 and parts[2] == "#" else ""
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


BUILDERS = {
    "isolatin15": build_isolatin15,
    "euckr": build_euckr,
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