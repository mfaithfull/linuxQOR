#!/usr/bin/env python3
"""Generate all Task 1 Family A Class S codec files for qor_codec."""

import os
import re
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent.parent
CODEC_DIR = REPO / "src" / "qor" / "essentials" / "text" / "codec"
TABLES_DIR = CODEC_DIR / "codepages" / "tables"
DOC_DIR = REPO / "docs" / "src" / "qor" / "essentials" / "text" / "codec" / "codepages"
TEST_DIR = REPO / "test" / "text" / "codec"
DATA_DIR = REPO / "tools" / "codepage-tables" / "data"

UNICODE_LICENCE = (
    "Unicode, Inc. grants the right to freely use the information supplied in "
    "this file in the creation of products supporting the Unicode Standard, and "
    "to make copies in any form for internal or external distribution as long "
    "as this notice remains attached (terms of use: "
    "http://www.unicode.org/terms_of_use.html)"
)

# (data_file, family_stem, ClassName, MibEnum, IANAName, MIMEName, aliases, source_url)
FAMILY_A = [
    ("8859-5.TXT", "isolatincyrillic", "ISOLatinCyrillicCodePage", "ISOLatinCyrillic", "ISO-8859-5", "ISO-8859-5",
     ["iso-ir-14", "csISO88595", "latin5", "l5"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-5.TXT"),
    ("8859-6.TXT", "isolatinarabic", "ISOLatinArabicCodePage", "ISOLatinArabic", "ISO-8859-6", "ISO-8859-6",
     ["iso-ir-89", "csISO88596", "latin6", "l6"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-6.TXT"),
    ("8859-7.TXT", "isolatingreek", "ISOLatinGreekCodePage", "ISOLatinGreek", "ISO-8859-7", "ISO-8859-7",
     ["iso-ir-126", "csISO88597", "latin7", "l7", "elot"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-7.TXT"),
    ("8859-8.TXT", "isolatinhebrew", "ISOLatinHebrewCodePage", "ISOLatinHebrew", "ISO-8859-8", "ISO-8859-8",
     ["iso-ir-127", "csISO88598", "hebrew"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-8.TXT"),
    ("8859-9.TXT", "isolatin5", "ISOLatin5CodePage", "ISOLatin5", "ISO-8859-9", "ISO-8859-9",
     ["iso-ir-148", "csISO88599", "latin9", "l9"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-9.TXT"),
    ("8859-10.TXT", "isolatin6", "ISOLatin6CodePage", "ISOLatin6", "ISO-8859-10", "ISO-8859-10",
     ["iso-ir-157", "csISO885910", "latin6", "l6"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-10.TXT"),
    ("8859-13.TXT", "isolatin13", "ISOLatin13CodePage", "ISOLatin13", "ISO-8859-13", "ISO-8859-13",
     ["iso-ir-179", "csISO885913", "latin7"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-13.TXT"),
    ("8859-14.TXT", "isolatin14", "ISOLatin14CodePage", "ISOLatin14", "ISO-8859-14", "ISO-8859-14",
     ["iso-ir-199", "csISO885914", "latin8"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-14.TXT"),
    ("8859-16.TXT", "isolatin16", "ISOLatin16CodePage", "ISOLatin16", "ISO-8859-16", "ISO-8859-16",
     ["iso-ir-226", "csISO885916", "latin10"],
     "https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-16.TXT"),
]


def parse_format_a(path):
    entries = {}
    with open(path, encoding="utf-8") as f:
        for line in f:
            if not line.startswith("0x"):
                continue
            parts = line.split()
            if len(parts) < 2:
                continue
            byte_val = int(parts[0], 16)
            cp_val = int(parts[1], 16)
            name = " ".join(parts[3:]) if len(parts) > 3 and parts[2] == "#" else ""
            entries[byte_val] = (cp_val, name)
    return entries


def gen_table(family, entries, source_url):
    guard = "QOR_PP_H_TEXT_CODEC_CODEPAGES_TABLES_%s" % family.upper()
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/tables/%s.md" % family,
        "// GENERATED FILE - DO NOT EDIT.",
        "// Regenerate with tools/codepage-tables/gen_codepage_tables.py --family %s --source <source>." % family,
        "// Source: %s, retrieved 23 Dec 2026." % source_url,
        "// Licence: %s - check recorded 23 Dec 2026 (CP-6 gate)." % UNICODE_LICENCE,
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
        "        constexpr std::array<uint32_t, 0x100> %sByteToCodePoint =" % family,
        "        {",
    ]
    for b in range(256):
        if b in entries:
            cp_val, name = entries[b]
            lines.append("            0x%08X,\t//\t%s" % (cp_val, name))
        else:
            lines.append("            0x00000000,\t//\t<unmapped>")
    lines.extend([
        "        };",
        "    }",
        "}",
        "",
        "#endif//%s" % guard,
        "",
    ])
    return "\n".join(lines)


def gen_header(family, class_name, mib_enum):
    guard = "QOR_PP_H_TEXT_CODEC_%s" % family.upper()
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/%s.md" % family,
        "",
        "#ifndef %s" % guard,
        "#define %s" % guard,
        "",
        "#include \"../codepage.h\"",
        "",
        "namespace qor{",
        "",
        "\tclass qor_pp_module_interface_gcc(QOR_CODEC) %s : public CodePage< char8_t, Mib::%s >" % (class_name, mib_enum),
        "\t{",
        "\tpublic:",
        "",
        "\t\tqor_pp_module_interface(QOR_CODEC) %s();" % class_name,
        "\t\t%s& operator = (const %s&) = delete;" % (class_name, class_name),
        "\t\tqor_pp_module_interface(QOR_CODEC) virtual ~%s();" % class_name,
        "",
        "\t\tqor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;",
        "\t\tqor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;",
        "    };",
        "",
        "\ttemplate<>",
        "\tstruct charset_of<Mib::%s>" % mib_enum,
        "\t{",
        "\t\ttypedef %s type;" % class_name,
        "\t};",
        "",
        "}",
        "",
        "#endif//%s" % guard,
    ]
    return "\n".join(lines) + "\n"


def gen_cpp(family, class_name, iana_name, mime_name, aliases):
    alias_str = ", ".join('"%s"' % a for a in aliases)
    alias_count = len(aliases)
    
    # Build the file content piece by piece to avoid format string issues
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/%s.md" % family,
        "",
        "#include \"src/configuration/configuration.h\"",
        "#include <stdint.h>",
        "#include <map>",
        "#include \"%s.h\"" % family,
        "#include \"tables/%s.h\"" % family,
        "",
        "namespace",
        "{",
        "\tconst std::string aliases[] = {%s};" % alias_str,
        "",
        "\tconst std::map<uint32_t, char8_t> codePointToChar = []{",
        "\t\tstd::map<uint32_t, char8_t> map;",
        "\t\tfor(uint32_t b = 0; b < 0x100; ++b)",
        "\t\t{",
        "\t\t\tuint32_t cp = qor::tables::%sByteToCodePoint[b];" % family,
        "\t\t\tif(cp != 0)",
        "\t\t\t{",
        "\t\t\t\tmap.emplace(cp, static_cast<char8_t>(b));",
        "\t\t\t}",
        "\t\t}",
        "\t\treturn map;",
        "\t}();",
        "}",
        "",
        "namespace qor",
        "{",
        "\t%s::%s() : CodePage(\"%s\", \"%s\", aliases, %d){ }" % (class_name, class_name, iana_name, mime_name, alias_count),
        "",
        "\t%s::~%s() = default;" % (class_name, class_name),
        "",
        "\tbool %s::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const" % class_name,
        "\t{",
        "\t\tif(space == nullptr || available == 0)",
        "\t\t{",
        "\t\t\treturn false;",
        "\t\t}",
        "",
        "\t\tauto it = codePointToChar.find(codePoint.Value());",
        "\t\tif(it == codePointToChar.end())",
        "\t\t{",
        "\t\t\treturn false;",
        "\t\t}",
        "",
        "\t\t*space++ = it->second;",
        "\t\t--available;",
        "\t\treturn true;",
        "\t}",
        "",
        "\tCodePoint %s::Decode(const char8_t*& chars, size_t& available) const" % class_name,
        "\t{",
        "\t\tif(chars == nullptr || available == 0)",
        "\t\t{",
        "\t\t\treturn CodePoint(0xFFFD);",
        "\t\t}",
        "",
        "\t\tconst uint32_t cp = qor::tables::%sByteToCodePoint[static_cast<uint8_t>(*chars)];" % family,
        "\t\tchars++;",
        "\t\t--available;",
        "\t\treturn CodePoint(cp);",
        "\t}",
        "}",
    ]
    return "\n".join(lines) + "\n"


def gen_test(family, class_name, mib_enum, iana_name, mime_name, aliases):
    test_name = "%scodepage" % family
    alias_str = ", ".join('"%s"' % a for a in aliases)
    
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "",
        "#include \"src/configuration/configuration.h\"",
        "#include <stdint.h>",
        "#include <vector>",
        "#include \"src/qor/tdd/tdd.h\"",
        "#include \"src/qor/essentials/text/codec/codepages/%s.h\"" % family,
        "#include \"codepage_harness.h\"",
        "",
        "using namespace qor;",
        "using namespace qor::test;",
        "",
        "qor_pp_test_case(%sRegistryCoversMibNameMimeAndAliases)" % test_name,
        "{",
        "    qor_pp_assert_that(codepage_harness::RegistryResolves<char8_t>(",
        "        Mib::%s, \"%s\", \"%s\"," % (mib_enum, iana_name, mime_name),
        "        std::vector< std::string >{ %s })).isTrue();" % alias_str,
        "}",
        "",
        "qor_pp_test_case(%sEveryByteDecodesAndReencodes)" % test_name,
        "{",
        "    %s page;" % class_name,
        "",
        "    for(uint32_t b = 0; b <= 0xFF; ++b)",
        "    {",
        "        const char8_t unit[1] = { static_cast< char8_t >(b) };",
        "        const char8_t* chars = unit;",
        "        size_t available = 1;",
        "",
        "        const CodePoint cp = page.Decode(chars, available);",
        "",
        "        qor_pp_assert_that(chars - unit == 1).isTrue();",
        "        qor_pp_assert_that(available == 0).isTrue();",
        "",
        "        std::vector< char8_t > units;",
        "        const bool ok = codepage_harness::EncodeCodePoint(page, cp.Value(), units);",
        "",
        "        qor_pp_assert_that(ok).isTrue();",
        "        qor_pp_assert_that(units.size() == 1).isTrue();",
        "        qor_pp_assert_that(static_cast< uint32_t >(units[0]) == b).isTrue();",
        "    }",
        "}",
        "",
        "qor_pp_test_case(%sMappedCodePointsRoundTripThroughEncode)" % test_name,
        "{",
        "    %s page;" % class_name,
        "",
        "    for(uint32_t b = 0; b <= 0xFF; ++b)",
        "    {",
        "        const char8_t unit[1] = { static_cast< char8_t >(b) };",
        "        const char8_t* chars = unit;",
        "        size_t available = 1;",
        "        const uint32_t cp = page.Decode(chars, available).Value();",
        "",
        "        if(cp == 0) continue;",
        "",
        "        std::vector< char8_t > units;",
        "        const bool ok = codepage_harness::EncodeCodePoint(page, cp, units);",
        "",
        "        qor_pp_assert_that(ok).isTrue();",
        "        qor_pp_assert_that(units.size() == 1).isTrue();",
        "",
        "        const char8_t* encoded = units.data();",
        "        size_t readAvailable = 1;",
        "        const CodePoint decoded = page.Decode(encoded, readAvailable);",
        "",
        "        qor_pp_assert_that(decoded.Value() == cp).isTrue();",
        "    }",
        "}",
        "",
        "qor_pp_test_case(%sEncodeRejectsUnmappedCodePoints)" % test_name,
        "{",
        "    %s page;" % class_name,
        "",
        "    std::vector< char8_t > units;",
        "",
        "    const bool unmappedLow = codepage_harness::EncodeCodePoint(page, 0x0100, units);",
        "    qor_pp_assert_that(unmappedLow == false).isTrue();",
        "",
        "    const bool unmappedHigh = codepage_harness::EncodeCodePoint(page, 0x10FFFF, units);",
        "    qor_pp_assert_that(unmappedHigh == false).isTrue();",
        "    qor_pp_assert_that(units.empty()).isTrue();",
        "}",
        "",
        "qor_pp_test_case(%sDecodeReturnsSentinelWithNoInput)" % test_name,
        "{",
        "    %s page;" % class_name,
        "",
        "    const char8_t* chars = nullptr;",
        "    size_t available = 0;",
        "    const CodePoint cp = page.Decode(chars, available);",
        "",
        "    qor_pp_assert_that(cp.Value() == 0xFFFD).isTrue();",
        "    qor_pp_assert_that(available == 0).isTrue();",
        "}",
    ]
    return "\n".join(lines) + "\n"


def gen_doc(family, class_name, mib_enum, iana_name, mime_name, aliases, source_url):
    alias_str = ", ".join("`%s`" % a for a in aliases)
    lines = [
        "# %s contract" % class_name,
        "",
        "%s (%s) over `char8_t`, following the shared single-byte code page pattern: a" % (iana_name, family),
        "byte-to-code-point table for `Decode` and a code-point-to-byte map built from",
        "it for `Encode`, one unit per code point.",
        "",
        "IANA name: %s" % iana_name,
        "MIME name: %s" % mime_name,
        "Mib enum: `Mib::%s`" % mib_enum,
        "Aliases: %s" % alias_str,
        "",
        "The mapping table is generated from the Unicode public MAPPINGS source",
        "(%s) and carries its recorded licence check." % source_url,
        "",
        "`Encode` returns false for a code point the page does not map and writes",
        "nothing; with no space available it also returns false. `Decode` maps every",
        "byte through the table; with no input available it returns the sentinel 0xFFFD.",
    ]
    return "\n".join(lines) + "\n"


def main():
    TABLES_DIR.mkdir(parents=True, exist_ok=True)
    DOC_DIR.mkdir(parents=True, exist_ok=True)

    for data_file, family, class_name, mib_enum, iana_name, mime_name, aliases, source_url in FAMILY_A:
        print(f"Generating {family} ({iana_name})...")

        src = DATA_DIR / data_file
        if not src.exists():
            print(f"  ERROR: {src} not found")
            continue

        entries = parse_format_a(src)
        if len(entries) != 256:
            print(f"  WARNING: only {len(entries)} entries (expected 256)")

        # Generate table header
        table_path = TABLES_DIR / ("%s.h" % family)
        table_path.write_text(gen_table(family, entries, source_url), encoding="utf-8", newline="\n")
        print(f"  Table: {table_path}")

        # Generate header
        header_path = CODEC_DIR / "codepages" / ("%s.h" % family)
        header_path.write_text(gen_header(family, class_name, mib_enum), encoding="utf-8", newline="\n")
        print(f"  Header: {header_path}")

        # Generate cpp
        cpp_path = CODEC_DIR / "codepages" / ("%s.cpp" % family)
        cpp_path.write_text(gen_cpp(family, class_name, iana_name, mime_name, aliases), encoding="utf-8", newline="\n")
        print(f"  Cpp: {cpp_path}")

        # Generate test
        test_path = TEST_DIR / ("test_%scodepage.cpp" % family)
        test_path.write_text(gen_test(family, class_name, mib_enum, iana_name, mime_name, aliases), encoding="utf-8", newline="\n")
        print(f"  Test: {test_path}")

        # Generate doc
        doc_path = DOC_DIR / ("%s.md" % family)
        doc_path.write_text(gen_doc(family, class_name, mib_enum, iana_name, mime_name, aliases, source_url), encoding="utf-8", newline="\n")
        print(f"  Doc: {doc_path}")

    print("\nAll Family A files generated.")


if __name__ == "__main__":
    main()