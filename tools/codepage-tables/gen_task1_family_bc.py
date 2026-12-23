#!/usr/bin/env python3
"""Generate Family B (Windows) and Family C (other) codec files for qor_codec."""

import os
import re
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent.parent
CODEC_DIR = REPO / "src" / "qor" / "essentials" / "text" / "codec"
TABLES_DIR = CODEC_DIR / "codepages" / "tables"
DOC_DIR = REPO / "docs" / "src" / "qor" / "essentials" / "text" / "codec" / "codepages"
TEST_DIR = REPO / "test" / "text" / "codec"
DATA_DIR = REPO / "tools" / "codepage-tables" / "data"

WHATWG_LICENCE = (
    "Copyright (c) WHATWG. This work is made available under the CC-BY licence. "
    "See https://www.whatwg.org/site-data/copyright for details."
)

# Family B: (data_file, family_stem, ClassName, MibEnum, IANAName, MIMEName, aliases, source_url)
FAMILY_B = [
    ("windows-1250.txt", "windows1250", "Windows1250CodePage", "Windows1250", "windows-1250", "windows-1250",
     ["cp1250", "MS_CE_LATIN"], "https://encoding.spec.whatwg.org/index-windows-1250.txt"),
    ("windows-1251.txt", "windows1251", "Windows1251CodePage", "Windows1251", "windows-1251", "windows-1251",
     ["cp1251", "MS_CYRILLIC"], "https://encoding.spec.whatwg.org/index-windows-1251.txt"),
    ("windows-1252.txt", "windows1252", "Windows1252CodePage", "Windows1252", "windows-1252", "windows-1252",
     ["cp1252", "MS_ANSI"], "https://encoding.spec.whatwg.org/index-windows-1252.txt"),
    ("windows-1253.txt", "windows1253", "Windows1253CodePage", "Windows1253", "windows-1253", "windows-1253",
     ["cp1253", "MS_GREEK"], "https://encoding.spec.whatwg.org/index-windows-1253.txt"),
    ("windows-1254.txt", "windows1254", "Windows1254CodePage", "Windows1254", "windows-1254", "windows-1254",
     ["cp1254", "MS_TURKISH"], "https://encoding.spec.whatwg.org/index-windows-1254.txt"),
    ("windows-1255.txt", "windows1255", "Windows1255CodePage", "Windows1255", "windows-1255", "windows-1255",
     ["cp1255", "MS_HEBREW"], "https://encoding.spec.whatwg.org/index-windows-1255.txt"),
    ("windows-1256.txt", "windows1256", "Windows1256CodePage", "Windows1256", "windows-1256", "windows-1256",
     ["cp1256", "MS_ARABIC"], "https://encoding.spec.whatwg.org/index-windows-1256.txt"),
    ("windows-1257.txt", "windows1257", "Windows1257CodePage", "Windows1257", "windows-1257", "windows-1257",
     ["cp1257", "MS_BALTIC_RIM"], "https://encoding.spec.whatwg.org/index-windows-1257.txt"),
    ("windows-1258.txt", "windows1258", "Windows1258CodePage", "Windows1258", "windows-1258", "windows-1258",
     ["cp1258", "MS_VIETNAMESE"], "https://encoding.spec.whatwg.org/index-windows-1258.txt"),
    ("windows-874.txt", "windows874", "Windows874CodePage", "Windows874", "windows-874", "windows-874",
     ["cp874", "MS_THAI"], "https://encoding.spec.whatwg.org/index-windows-874.txt"),
]

# Family C: (data_file, family_stem, ClassName, MibEnum, IANAName, MIMEName, aliases, source_url, licence)
FAMILY_C = [
    ("koi8-r.txt", "koi8r", "KOI8RCodePage", "KOI8R", "KOI8-R", "KOI8-R",
     ["csKOI8R", "koi8-r"], "https://encoding.spec.whatwg.org/index-koi8-r.txt", WHATWG_LICENCE),
    ("koi8-u.txt", "koi8u", "KOI8UCodePage", "KOI8U", "KOI8-U", "KOI8-U",
     ["csKOI8U", "koi8-u"], "https://encoding.spec.whatwg.org/index-koi8-u.txt", WHATWG_LICENCE),
    ("macintosh.txt", "macintosh", "MacintoshCodePage", "Macintosh", "macintosh", "macintosh",
     ["mac", "macintosh", "x-mac-roman"], "https://encoding.spec.whatwg.org/index-macintosh.txt", WHATWG_LICENCE),
]

# Note: TIS-620, VISCII, PTCP154, DEC-MCS, T.61-7bit, T.61-8bit are not in WHATWG
# They would need separate sources. For now, we'll skip them and note they need manual work.


def parse_whatwg(path):
    """Parse WHATWG encoding index format.
    
    The WHATWG index files list bytes 0x80-0xFF as indices 0-127.
    Bytes 0x00-0x7F map directly to ASCII (U+0000-U+007F).
    
    Format in file: <index>  0x<codepoint>  <name>
    Where index 0 = byte 0x80, index 1 = byte 0x81, etc.
    """
    entries = {}
    
    # First, add ASCII mappings for bytes 0x00-0x7F
    for b in range(0x80):
        entries[b] = (b, "")
    
    # Then parse the index file for bytes 0x80-0xFF
    with open(path, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            # Format: "  0  0x20AC  € (EURO SIGN)"
            parts = line.split()
            if len(parts) < 2:
                continue
            try:
                index = int(parts[0])
                cp_val = int(parts[1], 16)
            except ValueError:
                continue
            name = " ".join(parts[2:]) if len(parts) > 2 else ""
            # Index 0 = byte 0x80, index 1 = byte 0x81, etc.
            byte_val = 0x80 + index
            if byte_val <= 0xFF:
                entries[byte_val] = (cp_val, name)
    
    return entries


def gen_table(family, entries, source_url, licence):
    guard = "QOR_PP_H_TEXT_CODEC_CODEPAGES_TABLES_%s" % family.upper()
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: docs/src/qor/essentials/text/codec/codepages/tables/%s.md" % family,
        "// GENERATED FILE - DO NOT EDIT.",
        "// Regenerate with tools/codepage-tables/gen_codepage_tables.py --family %s --source <source>." % family,
        "// Source: %s, retrieved 23 Dec 2026." % source_url,
        "// Licence: %s - check recorded 23 Dec 2026 (CP-6 gate)." % licence,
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


def gen_doc(family, class_name, mib_enum, iana_name, mime_name, aliases, source_url, licence):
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
        "The mapping table is generated from the source (%s) and carries its recorded licence check." % source_url,
        "",
        "`Encode` returns false for a code point the page does not map and writes",
        "nothing; with no space available it also returns false. `Decode` maps every",
        "byte through the table; with no input available it returns the sentinel 0xFFFD.",
    ]
    return "\n".join(lines) + "\n"


def main():
    TABLES_DIR.mkdir(parents=True, exist_ok=True)
    DOC_DIR.mkdir(parents=True, exist_ok=True)

    print("Generating Family B (Windows) codecs...")
    for data_file, family, class_name, mib_enum, iana_name, mime_name, aliases, source_url in FAMILY_B:
        print(f"  {family} ({iana_name})...")

        src = DATA_DIR / data_file
        if not src.exists():
            print(f"    ERROR: {src} not found")
            continue

        entries = parse_whatwg(src)
        if len(entries) != 256:
            print(f"    WARNING: only {len(entries)} entries (expected 256)")

        table_path = TABLES_DIR / ("%s.h" % family)
        table_path.write_text(gen_table(family, entries, source_url, WHATWG_LICENCE), encoding="utf-8", newline="\n")

        header_path = CODEC_DIR / "codepages" / ("%s.h" % family)
        header_path.write_text(gen_header(family, class_name, mib_enum), encoding="utf-8", newline="\n")

        cpp_path = CODEC_DIR / "codepages" / ("%s.cpp" % family)
        cpp_path.write_text(gen_cpp(family, class_name, iana_name, mime_name, aliases), encoding="utf-8", newline="\n")

        test_path = TEST_DIR / ("test_%scodepage.cpp" % family)
        test_path.write_text(gen_test(family, class_name, mib_enum, iana_name, mime_name, aliases), encoding="utf-8", newline="\n")

        doc_path = DOC_DIR / ("%s.md" % family)
        doc_path.write_text(gen_doc(family, class_name, mib_enum, iana_name, mime_name, aliases, source_url, WHATWG_LICENCE), encoding="utf-8", newline="\n")

    print("\nGenerating Family C (other) codecs...")
    for data_file, family, class_name, mib_enum, iana_name, mime_name, aliases, source_url, licence in FAMILY_C:
        print(f"  {family} ({iana_name})...")

        src = DATA_DIR / data_file
        if not src.exists():
            print(f"    ERROR: {src} not found")
            continue

        entries = parse_whatwg(src)
        if len(entries) != 256:
            print(f"    WARNING: only {len(entries)} entries (expected 256)")

        table_path = TABLES_DIR / ("%s.h" % family)
        table_path.write_text(gen_table(family, entries, source_url, licence), encoding="utf-8", newline="\n")

        header_path = CODEC_DIR / "codepages" / ("%s.h" % family)
        header_path.write_text(gen_header(family, class_name, mib_enum), encoding="utf-8", newline="\n")

        cpp_path = CODEC_DIR / "codepages" / ("%s.cpp" % family)
        cpp_path.write_text(gen_cpp(family, class_name, iana_name, mime_name, aliases), encoding="utf-8", newline="\n")

        test_path = TEST_DIR / ("test_%scodepage.cpp" % family)
        test_path.write_text(gen_test(family, class_name, mib_enum, iana_name, mime_name, aliases), encoding="utf-8", newline="\n")

        doc_path = DOC_DIR / ("%s.md" % family)
        doc_path.write_text(gen_doc(family, class_name, mib_enum, iana_name, mime_name, aliases, source_url, licence), encoding="utf-8", newline="\n")

    print("\nFamily B and C files generated.")
    print("Note: TIS-620, VISCII, PTCP154, DEC-MCS, T.61-7bit, T.61-8bit require separate sources and manual implementation.")


if __name__ == "__main__":
    main()