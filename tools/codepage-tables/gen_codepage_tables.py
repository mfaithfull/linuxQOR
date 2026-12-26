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
import re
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

# The Adobe VENDORS/ADOBE tables carry the older Unicode terms (1991-2011);
# the notice is recorded verbatim from the fetched files (CP-6 gate).
ADOBE_OLD_LICENCE = (
    "Unicode, Inc. (1991-2011) hereby grants the right to freely use the "
    "information supplied in this file in the creation of products supporting "
    "the Unicode Standard, and to make copies of this file in any form for "
    "internal or external distribution as long as this notice remains attached"
)

# The icu-data repository (unicode-org/icu-data) is released under Unicode-3.0;
# the gate check is recorded in
# docs/src/qor/essentials/text/extracodecs/icu-data-licence-gate.md.
UNICODE_3_LICENCE = (
    "Unicode-3.0 (UNICODE LICENSE V3), Copyright (c) 2016-2024 Unicode, Inc., "
    "SPDX-License-Identifier: Unicode-3.0 - grants the rights to use, copy, "
    "modify, merge, publish, distribute and sell the Data Files without "
    "restriction, conditioned on the copyright and permission notice appearing "
    "with all copies or in associated documentation"
)

ICU_DERIVATION_NOTE = (
    "derived from the glibc/IBM character-set conversion data; the fetched file "
    "carries an IBM copyright notice (All Rights Reserved) with no additional "
    "licence or redistribution terms - recorded as a courtesy provenance note, "
    "not a licence barrier"
)

AIX_DERIVATION_NOTE = (
    "derived from the AIX character-set conversion data (the aix-IBM_858 source "
    "is AIX-derived); the fetched file carries no licence or redistribution terms "
    "of its own beyond the repository Unicode-3.0 licence - recorded as a courtesy "
    "provenance note, not a licence barrier"
)

HP_ROMAN8_DERIVATION_NOTE = (
    "derived from the glibc character-set conversion data (the glibc-HP_ROMAN8 "
    "source is glibc-derived); icu-data also carries an hpux-roma8 (HP-UX-derived) "
    "alternative for this character set - recorded, not used; the fetched file "
    "carries no licence or redistribution terms of its own beyond the repository "
    "Unicode-3.0 licence - recorded as a courtesy provenance note, not a licence "
    "barrier"
)

ICU_POLICY_NOTE = (
    "only the <a u=\"XXXX\" b=\"XX\"/> one-to-one assignments are used; fallback "
    "(<f/>) and substitution entries are excluded; byte 0x00 (U+0000) is excluded "
    "because U+0000 collides with the zero unmapped marker used by the table "
    "machinery"
)

ICU_UCM_DERIVATION_NOTE = (
    "derived from the IBM/HP character-set conversion data; the fetched file "
    "carries an IBM copyright notice (All Rights Reserved) with no additional "
    "licence or redistribution terms - recorded as a courtesy provenance note, "
    "not a licence barrier"
)

ICU_UCM_POLICY_NOTE = (
    "only the CHARMAP <Uxxxx> \\xNN |0 exact one-to-one roundtrip lines are used; "
    "|1 fallback, |2 substitution and |3 reverse-fallback lines are excluded; "
    "byte 0x00 (U+0000) is excluded because U+0000 collides with the zero unmapped "
    "marker used by the table machinery"
)

ICU_XML_BASE = "https://raw.githubusercontent.com/unicode-org/icu-data/main/charset/data/xml/"
ICU_UCM_BASE = "https://raw.githubusercontent.com/unicode-org/icu-data/main/charset/data/ucm/"


def icu_family(source_name, derivation=ICU_DERIVATION_NOTE):
    """FAMILY entry for a UTR #22 characterMapping XML source (family F3)."""
    url = ICU_XML_BASE + source_name
    return {
        "source": (
            "icu-data UTR #22 characterMapping, charset/data/xml/%s, %s, "
            "retrieved 25 Dec 2026" % (source_name, url)
        ),
        "licence": UNICODE_3_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate; icu-data-licence-gate.md).",
        "derivation": derivation,
        "policy": ICU_POLICY_NOTE,
        "kind": "icu-xml",
        "extracodecs": True,
    }


def icu_ucm_family(source_name):
    """FAMILY entry for an icu-data UCM conversion source (family F3)."""
    url = ICU_UCM_BASE + source_name
    return {
        "source": (
            "icu-data conversion table (UCM), charset/data/ucm/%s, %s, "
            "retrieved 25 Dec 2026" % (source_name, url)
        ),
        "licence": UNICODE_3_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate; icu-data-licence-gate.md).",
        "derivation": ICU_UCM_DERIVATION_NOTE,
        "policy": ICU_UCM_POLICY_NOTE,
        "kind": "icu-ucm",
        "extracodecs": True,
    }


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
    "ibm437": {
        "source": (
            "cp437_DOSLatinUS to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP437.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm850": {
        "source": (
            "cp850_DOSLatin1 to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP850.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm852": {
        "source": (
            "cp852_DOSLatin2 to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP852.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm855": {
        "source": (
            "cp855_DOSCyrillic to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP855.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm857": {
        "source": (
            "cp857_DOSTurkish to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP857.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; bytes 0xD5, 0xE7 and 0xF2 are "
            "UNDEFINED in the source and stay unmapped; the remaining 252 "
            "entries are injective. IBM857 (MIB 2047) and PC8-Turkish (MIB "
            "2014) are registry twins sharing this one table"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm860": {
        "source": (
            "cp860_DOSPortuguese to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP860.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm861": {
        "source": (
            "cp861_DOSIcelandic to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP861.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm862": {
        "source": (
            "cp862_DOSHebrew to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP862.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm863": {
        "source": (
            "cp863_DOSCanadaF to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP863.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm866": {
        "source": (
            "cp866_DOSCyrillicRussian to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP866.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm864": {
        "source": (
            "cp864_DOSArabic to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP864.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; bytes 0x9B, 0x9C, 0x9F, 0xA6, 0xA7 "
            "and 0xFF are UNDEFINED in the source and stay unmapped; the "
            "remaining 249 entries are injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm865": {
        "source": (
            "cp865_DOSNordic to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP865.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective. IBM865 (MIB 2052) and PC8-Danish-Norwegian (MIB 2012) "
            "are registry twins sharing this one table"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm869": {
        "source": (
            "cp869_DOSGreek2 to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP869.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; bytes 0x80-0x85, 0x87, 0x93 and 0x94 "
            "are UNDEFINED in the source and stay unmapped; the remaining 246 "
            "entries are injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm775": {
        "source": (
            "cp775_DOSBaltRim to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/PC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP775.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm037": {
        "source": (
            "cp037_IBMUSCanada to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/EBCDIC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/EBCDIC/CP037.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm424": {
        "source": (
            "IBM EBCDIC CP424 (Hebrew) to Unicode table v1.0, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MISC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MISC/CP424.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; bytes 0x70, 0x72, 0x73, 0x75, 0x76, "
            "0x77, 0x80, 0x8C, 0x8D, 0x8E, 0x9A, 0x9B, 0x9C, 0x9E, 0xAA-0xAE, "
            "0xCB-0xCF, 0xDB-0xDF, 0xEB-0xEF and 0xFB-0xFE are UNDEFINED in the "
            "source and stay unmapped; the remaining 217 entries are injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm500": {
        "source": (
            "cp500_IBMInternational to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/EBCDIC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/EBCDIC/CP500.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "ibm1026": {
        "source": (
            "cp1026_IBMLatin5Turkish to Unicode table v2.00, Unicode, Inc. "
            "public MAPPINGS (VENDORS/MICSFT/EBCDIC), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/EBCDIC/CP1026.TXT, "
            "retrieved 25 Dec 2026"
        ),
        "licence": UNICODE_INC_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate).",
        "caveat": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it; the remaining 255 entries are "
            "injective"
        ),
        "kind": "single-byte",
        "extracodecs": True,
    },
    "adobestandardencoding": {
        "source": (
            "Adobe Standard Encoding to Unicode mapping (reversed Format A), "
            "table v1.0 (2011 July 12), Unicode, Inc. public MAPPINGS "
            "(VENDORS/ADOBE), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/ADOBE/stdenc.txt, "
            "retrieved 25 Dec 2026"
        ),
        "licence": ADOBE_OLD_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate); notice verified verbatim in the fetched file.",
        "caveat": (
            "reversed format (field 1 is the Unicode value, field 2 the Adobe "
            "code); non-injective - bytes 0x20, 0x2D, 0xA4, 0xB4 and 0xC5 each "
            "carry two Unicode values, so Decode resolves the first match while "
            "Encode accepts either value and yields the same byte; byte 0x00 has "
            "no source entry and stays unmapped; 149 of 256 bytes are mapped "
            "from 154 source rows (no duplicate Unicode values)"
        ),
        "kind": "adobe-reversed",
        "extracodecs": True,
        "expectedRows": 154,
        "expectedMappedBytes": 149,
        "multiValuedBytes": [0x20, 0x2D, 0xA4, 0xB4, 0xC5],
    },
    "adobesymbolencoding": {
        "source": (
            "Adobe Symbol Encoding to Unicode mapping (reversed Format A), "
            "table v1.0 (2011 July 12), Unicode, Inc. public MAPPINGS "
            "(VENDORS/ADOBE), "
            "https://www.unicode.org/Public/MAPPINGS/VENDORS/ADOBE/symbol.txt, "
            "retrieved 25 Dec 2026"
        ),
        "licence": ADOBE_OLD_LICENCE + " - check recorded 25 Dec 2026 (CP-6 gate); notice verified verbatim in the fetched file.",
        "caveat": (
            "reversed format (field 1 is the Unicode value, field 2 the Adobe "
            "code); non-injective - bytes 0x20, 0x44, 0x57, 0x6D and 0xA4 each "
            "carry two Unicode values, so Decode resolves the first match while "
            "Encode accepts either value and yields the same byte; byte 0x00 has "
            "no source entry and stays unmapped; 189 of 256 bytes are mapped "
            "from 194 source rows (no duplicate Unicode values)"
        ),
        "kind": "adobe-reversed",
        "extracodecs": True,
        "expectedRows": 194,
        "expectedMappedBytes": 189,
        "multiValuedBytes": [0x20, 0x44, 0x57, 0x6D, 0xA4],
    },
    "ibm038": icu_family("glibc-IBM038-2.1.2.xml"),
    "ibm273": icu_family("glibc-IBM273-2.1.2.xml"),
    "ibm274": icu_family("glibc-IBM274-2.1.2.xml"),
    "ibm275": icu_family("glibc-IBM275-2.1.2.xml"),
    "ibm277": icu_family("glibc-IBM277-2.1.2.xml"),
    "ibm278": icu_family("glibc-IBM278-2.1.2.xml"),
    "ibm280": icu_family("glibc-IBM280-2.1.2.xml"),
    "ibm281": icu_family("glibc-IBM281-2.1.2.xml"),
    "ibm284": icu_family("glibc-IBM284-2.1.2.xml"),
    "ibm285": icu_family("glibc-IBM285-2.1.2.xml"),
    "ibm290": icu_family("glibc-IBM290-2.1.2.xml"),
    "ibm297": icu_family("glibc-IBM297-2.1.2.xml"),
    "ibm420": icu_family("glibc-IBM420-2.1.2.xml"),
    "ibm423": icu_family("glibc-IBM423-2.1.2.xml"),
    "ibm851": icu_family("glibc-IBM851-2.1.2.xml"),
    "ibm868": icu_family("glibc-IBM868-2.1.2.xml"),
    "ibm870": icu_family("glibc-IBM870-2.1.2.xml"),
    "ibm871": icu_family("glibc-IBM871-2.1.2.xml"),
    "ibm880": icu_family("glibc-IBM880-2.1.2.xml"),
    "ibm891": icu_family("glibc-IBM891-2.1.2.xml"),
    "ibm903": icu_family("glibc-IBM903-2.1.2.xml"),
    "ibm904": icu_family("glibc-IBM904-2.1.2.xml"),
    "ibm905": icu_family("glibc-IBM905-2.1.2.xml"),
    "ibm918": icu_family("glibc-IBM918-2.1.2.xml"),
    "ebcdicatde": icu_family("glibc-EBCDIC_AT_DE-2.1.2.xml"),
    "ebcdicatdea": icu_family("glibc-EBCDIC_AT_DE_A-2.1.2.xml"),
    "ebcdiccafr": icu_family("glibc-EBCDIC_CA_FR-2.1.2.xml"),
    "ebcdicdkno": icu_family("glibc-EBCDIC_DK_NO-2.1.2.xml"),
    "ebcdicdknoa": icu_family("glibc-EBCDIC_DK_NO_A-2.1.2.xml"),
    "ebcdicfise": icu_family("glibc-EBCDIC_FI_SE-2.1.2.xml"),
    "ebcdicfisea": icu_family("glibc-EBCDIC_FI_SE_A-2.1.2.xml"),
    "ebcdicfr": icu_family("glibc-EBCDIC_FR-2.1.2.xml"),
    "ebcdicit": icu_family("glibc-EBCDIC_IT-2.1.2.xml"),
    "ebcdicpt": icu_family("glibc-EBCDIC_PT-2.1.2.xml"),
    "ebcdices": icu_family("glibc-EBCDIC_ES-2.1.2.xml"),
    "ebcdicesa": icu_family("glibc-EBCDIC_ES_A-2.1.2.xml"),
    "ebcdicess": icu_family("glibc-EBCDIC_ES_S-2.1.2.xml"),
    "ebcdicuk": icu_family("glibc-EBCDIC_UK-2.1.2.xml"),
    "ebcdicus": icu_family("glibc-EBCDIC_US-2.1.2.xml"),
    "ibm00924": icu_ucm_family("ibm-924_P100-1998.ucm"),
    "ibm01140": icu_ucm_family("hpux-cp1140-11.11.ucm"),
    "ibm01141": icu_ucm_family("hpux-cp1141-11.11.ucm"),
    "ibm01142": icu_ucm_family("hpux-cp1142-11.11.ucm"),
    "ibm01143": icu_ucm_family("hpux-cp1143-11.11.ucm"),
    "ibm01144": icu_ucm_family("hpux-cp1144-11.11.ucm"),
    "ibm01145": icu_ucm_family("hpux-cp1145-11.11.ucm"),
    "ibm01146": icu_ucm_family("hpux-cp1146-11.11.ucm"),
    "ibm01147": icu_ucm_family("hpux-cp1147-11.11.ucm"),
    "ibm01148": icu_ucm_family("hpux-cp1148-11.11.ucm"),
    "ibm01149": icu_ucm_family("hpux-cp1149-11.11.ucm"),
    "ibm1047": icu_family("glibc-IBM1047-2.1.2.xml"),
    "ibm00858": icu_family("aix-IBM_858-4.3.6.xml", AIX_DERIVATION_NOTE),
    "hproroman8": icu_family("glibc-HP_ROMAN8-2.1.2.xml", HP_ROMAN8_DERIVATION_NOTE),
    # Task 4 Step 7 F7 — obsolete ISO-IR national single-byte codecs (RFC 1345 derivation).
    # RFC 1345 is the sole source (IETF, unlimited distribution); icu-data glibc national
    # files are cross-checks only, never the source (plan §3.3, §4.4).
    "isotextcomm": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_6937-2-add), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_6937-2-add",
        "mib": 14,
    },
    "iso4unitedkingdom": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (BS_4730), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "BS_4730",
        "mib": 20,
    },
    "iso11swedishfonames": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (SEN_850200_C), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "SEN_850200_C",
        "mib": 21,
    },
    "iso15italian": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (IT), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "IT",
        "mib": 22,
    },
    "iso17spanish": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ES), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ES",
        "mib": 23,
    },
    "iso21german": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (DIN_66003), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "DIN_66003",
        "mib": 24,
    },
    "iso60norwegian1": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NS_4551-1), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "NS_4551-1",
        "mib": 25,
    },
    "iso69french": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NF_Z_62-010), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "NF_Z_62-010",
        "mib": 26,
    },
    "iso646basic1983": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_646.basic:1983), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_646.basic:1983",
        "mib": 28,
    },
    "iso2intlrefversion": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_646.irv:1983), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_646.irv:1983",
        "mib": 30,
    },
    "natssefi": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NATS-SEFI), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "NATS-SEFI",
        "mib": 31,
    },
    "natsdano": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NATS-DANO), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "NATS-DANO",
        "mib": 33,
    },
    "iso10swedish": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (SEN_850200_B), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "SEN_850200_B",
        "mib": 35,
    },
    "iso14jisc6220ro": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (JIS_C6220-1969-ro), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "JIS_C6220-1969-ro",
        "mib": 42,
    },
    "iso16portuguese": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (PT), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "PT",
        "mib": 43,
    },
    "iso18greek7old": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (greek7-old), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "greek7-old",
        "mib": 44,
    },
    "iso19latingreek": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (latin-greek), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "latin-greek",
        "mib": 45,
    },
    "iso25french": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NF_Z_62-010_(1973)), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "NF_Z_62-010_(1973)",
        "mib": 46,
    },
    "iso27latingreek1": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (Latin-greek-1), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "Latin-greek-1",
        "mib": 47,
    },
    "iso5427cyrillic": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_5427), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_5427",
        "mib": 48,
    },
    "iso49inis": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (INIS), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "INIS",
        "mib": 51,
    },
    "iso50inis8": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (INIS-8), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "INIS-8",
        "mib": 52,
    },
    "iso51iniscyrillic": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (INIS-cyrillic), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "INIS-cyrillic",
        "mib": 53,
    },
    "iso54271981": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_5427:1981), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_5427:1981",
        "mib": 54,
    },
    "iso5428greek": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_5428:1980), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_5428:1980",
        "mib": 55,
    },
    "iso57gb1988": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (GB_1988-80), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "GB_1988-80",
        "mib": 56,
    },
    "iso61norwegian2": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NS_4551-2), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "NS_4551-2",
        "mib": 58,
    },
    "iso84portuguese2": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (PT2), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "PT2",
        "mib": 60,
    },
    "iso85spanish2": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ES2), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ES2",
        "mib": 61,
    },
    "iso86hungarian": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (MSZ_7795.3), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "MSZ_7795.3",
        "mib": 62,
    },
    "iso88greek7": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (greek7), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "greek7",
        "mib": 64,
    },
    "iso89asmo449": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ASMO_449), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ASMO_449",
        "mib": 65,
    },
    "iso90": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (iso-ir-90), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "iso-ir-90",
        "mib": 66,
    },
    "iso111ecmacyrillic": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ECMA-cyrillic), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ECMA-cyrillic",
        "mib": 77,
    },
    "iso121canadian1": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (CSA_Z243.4-1985-1), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "CSA_Z243.4-1985-1",
        "mib": 78,
    },
    "iso122canadian2": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (CSA_Z243.4-1985-2), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "CSA_Z243.4-1985-2",
        "mib": 79,
    },
    "iso123csaz24341985gr": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (CSA_Z243.4-1985-gr), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "CSA_Z243.4-1985-gr",
        "mib": 80,
    },
    "iso128t101g2": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (T.101-G2), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "T.101-G2",
        "mib": 83,
    },
    "iso139csn369103": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (CSN_369103), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "CSN_369103",
        "mib": 86,
    },
    "iso141jusib1002": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (JUS_I.B1.002), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "JUS_I.B1.002",
        "mib": 87,
    },
    "iso143iecp271": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (IEC_P27-1), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "IEC_P27-1",
        "mib": 88,
    },
    "iso146serbian": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (JUS_I.B1.003-serb), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "JUS_I.B1.003-serb",
        "mib": 89,
    },
    "iso147macedonian": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (JUS_I.B1.003-mac), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "JUS_I.B1.003-mac",
        "mib": 90,
    },
    "iso150greekccitt": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (greek-ccitt), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "greek-ccitt",
        "mib": 91,
    },
    "iso151cuba": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (NC_NC00-10:81), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "NC_NC00-10:81",
        "mib": 92,
    },
    "iso6937add": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_6937-2-25), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_6937-2-25",
        "mib": 93,
    },
    "iso153gost1976874": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (GOST_19768-74), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "GOST_19768-74",
        "mib": 94,
    },
    "iso8859supp": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (ISO_8859-supp), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "ISO_8859-supp",
        "mib": 95,
    },
    # F7 runs 7-8 — the final INCLUDE Mibs (97, 99-102).
    "iso158lap": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (latin-lap), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "latin-lap",
        "mib": 97,
    },
    "iso646danish": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (DS_2089), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "DS_2089",
        "mib": 99,
    },
    "usdk": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (us-dk), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed); "
            "&duplicate lines are not encoded - each duplicated byte position keeps its "
            "row mnemonic (the RFC's own 'ugly convention' for ASCII-compatible US/DK use), "
            "the alternate Danish mnemonics at 91-93/123-125 are documented but not mapped"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "us-dk",
        "mib": 100,
    },
    "dkus": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (dk-us), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed); "
            "&duplicate lines are not encoded - each duplicated byte position keeps its "
            "row mnemonic (the RFC's own 'ugly convention' for ASCII-compatible DK/US use), "
            "the alternate ASCII mnemonics at 91-93/123-125 are documented but not mapped"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "dk-us",
        "mib": 101,
    },
    "ksc5636": {
        "source": (
            "RFC 1345 Character Mnemonics & Character Sets (Keld Simonsen, June 1992), "
            "§3 CHARACTER MNEMONIC TABLE + §5 CHARSET TABLES (KSC5636), "
            "https://www.rfc-editor.org/rfc/rfc1345.txt, retrieved 25 Dec 2026"
        ),
        "licence": (
            "IETF RFC (BCP 78/79), 'Distribution of this memo is unlimited' - "
            "check recorded 25 Dec 2026 (CP-6 gate; RFC 1456 / VISCII precedent, plan §3.3)"
        ),
        "derivation": (
            "derived by joining RFC 1345 §5 CHARSET TABLES (byte position → mnemonic) "
            "with §3 CHARACTER MNEMONIC TABLE (mnemonic → ISO 2DIS 10646 code point); "
            "?? entries and mnemonics with no §3 entry stay unmapped (documented, never guessed)"
        ),
        "policy": (
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used "
            "by the table machinery, so NUL stays unmapped even though the source defines it"
        ),
        "kind": "rfc1345",
        "extracodecs": True,
        "charsetName": "KSC5636",
        "mib": 102,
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


def parse_adobe_reversed(path):
    """Parse a Unicode reverse (Adobe) mapping file: the stdenc/symbol shape.

    These tables are reversed relative to Format A and use four tab-delimited
    fields: (1) the Unicode value in hex, (2) the single-byte Adobe code in
    hex, (3) "# Unicode name", (4) "# PostScript character name". Comment lines
    start with '#'; data lines start directly with a hex digit (no leading
    whitespace, no 0x prefix). Returns (unicode, adobe_byte, name) triples in
    source order.
    """
    entries = []
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            s = line.rstrip("\n")
            if not s or s.startswith("#"):
                continue
            parts = s.split("\t")
            if len(parts) < 2:
                return None, "malformed line: %r" % s
            try:
                unicode_value = int(parts[0], 16)
                adobe = int(parts[1], 16)
            except ValueError:
                return None, "malformed hex: %r" % s
            name = parts[2].lstrip("#").strip() if len(parts) >= 3 else ""
            entries.append((unicode_value, adobe, name))
    return entries, None


def parse_icu_xml(path):
    """Parse a UTR #22 characterMapping XML file (icu-data charset/data/xml).

    The one-to-one assignments are <a u="XXXX" b="XX"/> elements: attribute u is
    the Unicode code point, attribute b the single byte. Only those elements are
    taken; any other self-closing mapping element (fallback <f/>, substitution)
    inside <assignments> is excluded and counted. Returns a dict with the
    one-to-one pairs in source order, the excluded-element count and the
    <validity> <state> s/e attributes, or (None, message) on a malformed file.
    """
    text = Path(path).read_text(encoding="utf-8")
    pairs = []
    excluded = 0
    state = None
    for line in text.splitlines():
        stripped = line.strip()
        if not stripped.startswith("<") or stripped.startswith("<!"):
            continue
        tag_match = re.match(r"<(/?)([A-Za-z][A-Za-z0-9]*)", stripped)
        if tag_match is None:
            continue
        closing, tag = tag_match.group(1), tag_match.group(2)
        if tag == "assignments":
            continue
        if closing:
            continue
        attrs = dict(re.findall(r'([A-Za-z_]+)="([^"]*)"', stripped))
        if tag == "state":
            state = (attrs.get("s"), attrs.get("e"))
            continue
        if not stripped.endswith("/>"):
            continue
        if tag == "a":
            if "u" not in attrs or "b" not in attrs:
                return None, "malformed one-to-one assignment: %r" % stripped
            try:
                pairs.append((int(attrs["u"], 16), int(attrs["b"], 16)))
            except ValueError:
                return None, "malformed hex in assignment: %r" % stripped
        elif tag in ("f", "s"):
            excluded += 1
    return {"pairs": pairs, "excluded": excluded, "state": state}, None


def parse_icu_ucm(path):
    """Parse an icu-data UCM conversion table (charset/data/ucm).

    CHARMAP lines have the shape <Uxxxx> \\xNN |F: a Unicode scalar, a byte
    sequence and a fallback indicator. Only |0 (exact 1-1 roundtrip) lines are
    taken; |1 fallback, |2 substitution and |3 reverse-fallback lines are
    excluded and counted separately. Hard checks: the byte sequence must be a
    SINGLE byte (\\xNN, exactly two hex digits) - a multi-byte sequence is a
    hard error; if <mb_cur_max> or <uconv_class> is present it must be 1 /
    "SBCS" (absence is noted, not failed, since hpux genucm files may omit
    them). Returns a dict with the |0 pairs in source order, the excluded-line
    counts and the SBCS declaration note, or (None, message) on a malformed or
    non-single-byte file.
    """
    text = Path(path).read_text(encoding="utf-8")
    pairs = []
    excluded = {"fallback": 0, "substitution": 0, "reverseFallback": 0}
    mb_cur_max = None
    uconv_class = None
    for line in text.splitlines():
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        mb_match = re.match(r"<mb_cur_max>\s+(\d+)", stripped)
        if mb_match is not None:
            mb_cur_max = mb_match.group(1)
            continue
        uconv_match = re.match(r'<uconv_class>\s+"([^"]*)"', stripped)
        if uconv_match is not None:
            uconv_class = uconv_match.group(1)
            continue
        cm_match = re.match(
            r"<U([0-9A-Fa-f]{4,6})>\s+((?:\\x[0-9A-Fa-f]{2})+)(?:\s+\|([0-3]))?\s*$",
            stripped,
        )
        if cm_match is None:
            continue
        byte_parts = re.findall(r"\\x([0-9A-Fa-f]{2})", cm_match.group(2))
        if len(byte_parts) != 1:
            return None, "multi-byte sequence in CHARMAP line: %r" % stripped
        flag = cm_match.group(3)
        if flag is None:
            return None, "CHARMAP line without a fallback indicator: %r" % stripped
        try:
            u = int(cm_match.group(1), 16)
            b = int(byte_parts[0], 16)
        except ValueError:
            return None, "malformed hex in CHARMAP line: %r" % stripped
        if flag == "0":
            pairs.append((u, b))
        elif flag == "1":
            excluded["fallback"] += 1
        elif flag == "2":
            excluded["substitution"] += 1
        elif flag == "3":
            excluded["reverseFallback"] += 1

    if mb_cur_max is not None and mb_cur_max != "1":
        return None, "mb_cur_max %s is not 1 (not single-byte)" % mb_cur_max
    if uconv_class is not None and uconv_class != "SBCS":
        return None, 'uconv_class "%s" is not "SBCS" (not single-byte)' % uconv_class

    declared = []
    if mb_cur_max is not None:
        declared.append("<mb_cur_max> %s" % mb_cur_max)
    if uconv_class is not None:
        declared.append('<uconv_class> "%s"' % uconv_class)
    if declared:
        sbcs_note = "the source declares %s (single-byte)" % " and ".join(declared)
    else:
        sbcs_note = (
            "the source omits <mb_cur_max> and <uconv_class> (hpux genucm files "
            "may omit them); the CHARMAP byte sequences are single-byte by check"
        )

    total_excluded = sum(excluded.values())
    breakdown = "fallback (|1): %d, substitution (|2): %d, reverse-fallback (|3): %d" % (
        excluded["fallback"], excluded["substitution"], excluded["reverseFallback"])

    return {
        "pairs": pairs,
        "excluded": total_excluded,
        "excludedBreakdown": breakdown,
        "state": None,
        "kind": "icu-ucm",
        "sbcNote": sbcs_note,
    }, None


def parse_rfc1345(path):
    """Parse RFC 1345 (Character Mnemonics & Character Sets).

    Parses §3 (CHARACTER MNEMONIC TABLE: mnemonic → ISO 2DIS 10646 hex code → name)
    and §5 (CHARSET TABLES: &charset <name> blocks with &code N and rows of mnemonics).
    Returns a dict with:
      - mnemonicToCodePoint: dict mapping mnemonic string to int code point
      - charsets: dict mapping charset name to dict with 'code' (base code) and 'rows' (list of mnemonic lists)
      - aliases: dict mapping alias to charset name
    Or (None, message) on parse error.
    """
    text = Path(path).read_text(encoding="utf-8")
    lines = text.splitlines()

    mnemonicToCodePoint = {}
    charsets = {}
    aliases = {}

    inSection3 = False
    inSection5 = False
    currentCharset = None
    currentCode = 0
    currentMnemonics = []

    for line in lines:
        stripped = line.strip()

        # Skip blank lines, form-feed-only lines, and the running page header/footer.
        # The running header is "RFC 1345   Character Mnemonics & Character Sets  June 1992"
        # and the footer is "Simonsen   [Page NN]". Left in, they would be tokenised as
        # mnemonic rows in §5 (shifting every later position) and, because "1345" is a
        # valid 4-hex string, parsed as a §3 entry ("RFC" -> U+1345) inside §4.
        if not stripped:
            continue
        if stripped.startswith("RFC 1345") or stripped.startswith("Simonsen") or "[Page " in stripped:
            continue

        # Detect section boundaries
        if stripped.startswith("3.  CHARACTER MNEMONIC TABLE"):
            inSection3 = True
            inSection5 = False
            continue
        if stripped.startswith("4.  CHARSETS"):
            # §3 (the mnemonic table) ends here. §4 is the charset list; its prose must
            # not contribute §3-format entries.
            inSection3 = False
            continue
        if stripped.startswith("5.  CHARSET TABLES"):
            inSection3 = False
            inSection5 = True
            continue
        if inSection5 and stripped.startswith("ACKNOWLEDGEMENTS"):
            # The charset tables end here; trailing prose must not be tokenised as rows.
            inSection5 = False
            continue

        # Parse §3 mnemonic table
        if inSection3 and stripped:
            # Format: mnemonic  hexcode  name
            # Example: "Pd     00a3    POUND SIGN"
            parts = stripped.split()
            if len(parts) >= 2:
                mnemonic = parts[0]
                hexStr = parts[1]
                # Validate hex format (4 hex digits)
                if re.match(r"^[0-9a-fA-F]{4}$", hexStr):
                    try:
                        codePoint = int(hexStr, 16)
                        mnemonicToCodePoint[mnemonic] = codePoint
                    except ValueError:
                        pass  # Skip malformed lines

        # Parse §5 charset tables
        if inSection5 and stripped:
            # Charset declaration
            charsetMatch = re.match(r"^&charset\s+(\S+)", stripped)
            if charsetMatch:
                # Save previous charset if exists
                if currentCharset is not None:
                    charsets[currentCharset] = {
                        "code": currentCode,
                        "mnemonics": currentMnemonics,
                    }
                currentCharset = charsetMatch.group(1)
                currentCode = 0
                currentMnemonics = []
                continue

            # Alias declaration
            aliasMatch = re.match(r"^&alias\s+(\S+)", stripped)
            if aliasMatch and currentCharset is not None:
                alias = aliasMatch.group(1)
                aliases[alias] = currentCharset
                continue

            # Code directive
            codeMatch = re.match(r"^&code\s+(\d+)", stripped)
            if codeMatch and currentCharset is not None:
                # Save current charset's mnemonics up to this point
                if currentMnemonics:
                    charsets.setdefault(currentCharset, {"code": currentCode, "mnemonics": []})
                    # Extend the existing mnemonics list
                    charsets[currentCharset]["mnemonics"].extend(currentMnemonics)
                    currentMnemonics = []
                currentCode = int(codeMatch.group(1))
                continue

            # Row of mnemonics (typically 16 per line, but can vary)
            if currentCharset is not None and not stripped.startswith("&"):
                mnemonics = stripped.split()
                if mnemonics:
                    currentMnemonics.extend(mnemonics)

    # Save last charset
    if currentCharset is not None:
        charsets[currentCharset] = {
            "code": currentCode,
            "mnemonics": currentMnemonics,
        }

    return {
        "mnemonicToCodePoint": mnemonicToCodePoint,
        "charsets": charsets,
        "aliases": aliases,
    }, None


def build_rfc1345(family, parsed, charsetName):
    """Build a byte→codepoint table from RFC 1345 parsed data.

    Joins §5 charset rows (byte position → mnemonic) with §3 (mnemonic → code point).
    Returns (header, None, injective) on success, or (None, error, False) on failure.
    """
    mnemonicToCodePoint = parsed["mnemonicToCodePoint"]
    charsets = parsed["charsets"]

    if charsetName not in charsets:
        return None, "charset %r not found in RFC 1345 §5" % charsetName, False

    charset = charsets[charsetName]
    baseCode = charset["code"]
    mnemonics = charset["mnemonics"]

    # Join §5 (byte position → mnemonic) with §3 (mnemonic → code point).
    # Only the single-byte range 0x00-0xFF is retained; positions above 0xFF are
    # out of range for a single-byte table and are dropped.
    byteToCodePoint = {}
    missingMnemonics = set()
    for index, mnemonic in enumerate(mnemonics):
        byte = baseCode + index
        if byte > 0xFF:
            continue
        if mnemonic == "??":
            continue  # Unmapped
        if mnemonic in mnemonicToCodePoint:
            codePoint = mnemonicToCodePoint[mnemonic]
            if codePoint != 0:  # Exclude U+0000 (collides with the unmapped marker)
                byteToCodePoint[byte] = codePoint
        else:
            missingMnemonics.add(mnemonic)

    lowCount = sum(1 for b in byteToCodePoint if b <= 0x7F)
    highCount = len(byteToCodePoint) - lowCount

    # Sanity gate: at least half of the 128 positions in 0x00-0x7F must resolve.
    threshold = 64  # 50% of 128
    if lowCount < threshold:
        return None, "charset %r has only %d resolvable mappings in 0x00-0x7F (< %d threshold)" % (
            charsetName, lowCount, threshold), False

    # Check injectivity over every mapped byte (0x00-0xFF).
    codepoints = list(byteToCodePoint.values())
    injective = len(set(codepoints)) == len(codepoints)

    # Build table body
    meta = dict(FAMILY[family])
    if highCount > 0:
        highNote = (
            "%d positions in 0x80-0xFF are mapped (ISO 6937 C1 control characters and "
            "combining marks); positions above 0xFF are out of range for a single-byte table"
            % highCount)
    else:
        highNote = (
            "the source defines no glyphs above 0x7F, so 0x80-0xFF are unmapped "
            "(7-bit character set)")
    meta["caveat"] = (
        "%d of 256 bytes are mapped (%d in 0x00-0x7F, %d in 0x80-0xFF); %s. "
        "%d mnemonics in the charset have no §3 entry and stay unmapped. %s."
        % (len(byteToCodePoint), lowCount, highCount,
           "the mapped entries are injective (distinct code points, no duplicates), so no "
           "first-match asymmetry arises" if injective else
           "the mapped entries are NOT injective",
           len(missingMnemonics), highNote)
    )

    body = [
        "        constexpr std::array<uint32_t, 0x100> %sByteToCodePoint =" % family,
        "        {",
    ]
    for b in range(0x100):
        if b in byteToCodePoint:
            body.append("            0x%08X,\t//\tU+%04X" % (byteToCodePoint[b], byteToCodePoint[b]))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")

    return emit_header(family, meta, body), None, injective


def emit_header(family, meta, body_lines):
    if meta.get("extracodecs"):
        guard = "QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_%s" % family.upper()
        docPath = "docs/src/qor/essentials/text/extracodecs/codepages/tables/%s.md" % family
    else:
        guard = "QOR_PP_H_TEXT_CODEC_CODEPAGES_TABLES_%s" % family.upper()
        docPath = "docs/src/qor/essentials/text/codec/codepages/tables/%s.md" % family
    lines = [
        "// Copyright Querysoft Limited 2008 - Present",
        "// SPDX-License-Identifier: BSL-1.0",
        "// doc: %s" % docPath,
        "// GENERATED FILE - DO NOT EDIT.",
        "// Regenerate with tools/codepage-tables/gen_codepage_tables.py --family %s --source <source>." % family,
        "// Source: %s." % meta["source"],
    ]
    if "caveat" in meta:
        lines.append("// Source caveat: %s." % meta["caveat"])
    if "derivation" in meta:
        lines.append("// Derivation: %s." % meta["derivation"])
    if "policy" in meta:
        lines.append("// Mapping policy: %s." % meta["policy"])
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


def build_pc_single_byte(family, entries):
    if len(entries) != 256:
        return None, "expected 256 entries, found %d" % len(entries), False
    positions = [byte for byte, _, _ in entries]
    if positions != list(range(256)):
        return None, "byte positions are not exactly 0x00..0xFF in order", False
    single = {}
    for code, cp, name in entries:
        # Byte 0x00 (U+0000) collides with the zero unmapped marker used by the
        # table machinery, so it is excluded; NUL stays unmapped.
        if cp == 0:
            continue
        if code in single:
            return None, "duplicate source code 0x%02X" % code, False
        single[code] = (cp, name)
    codepoints = {cp for cp, _ in single.values()}
    injective = len(codepoints) == len(single)
    body = [
        "        constexpr std::array<uint32_t, 0x100> %sByteToCodePoint =" % family,
        "        {",
    ]
    for b in range(0x100):
        if b in single:
            cp, name = single[b]
            body.append("            0x%08X,\t//\t%s" % (cp, name))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    return emit_header(family, FAMILY[family], body), None, injective


def build_ibm437(entries):
    return build_pc_single_byte("ibm437", entries)


def build_ibm850(entries):
    return build_pc_single_byte("ibm850", entries)


def build_ibm852(entries):
    return build_pc_single_byte("ibm852", entries)


def build_ibm855(entries):
    return build_pc_single_byte("ibm855", entries)


def build_ibm857(entries):
    return build_pc_single_byte("ibm857", entries)


def build_ibm860(entries):
    return build_pc_single_byte("ibm860", entries)


def build_ibm861(entries):
    return build_pc_single_byte("ibm861", entries)


def build_ibm862(entries):
    return build_pc_single_byte("ibm862", entries)


def build_ibm863(entries):
    return build_pc_single_byte("ibm863", entries)


def build_ibm866(entries):
    return build_pc_single_byte("ibm866", entries)


def build_ibm864(entries):
    return build_pc_single_byte("ibm864", entries)


def build_ibm865(entries):
    return build_pc_single_byte("ibm865", entries)


def build_ibm869(entries):
    return build_pc_single_byte("ibm869", entries)


def build_ibm775(entries):
    return build_pc_single_byte("ibm775", entries)


def build_ibm037(entries):
    return build_pc_single_byte("ibm037", entries)


def build_ibm424(entries):
    return build_pc_single_byte("ibm424", entries)


def build_ibm500(entries):
    return build_pc_single_byte("ibm500", entries)


def build_ibm1026(entries):
    return build_pc_single_byte("ibm1026", entries)


def build_adobe_reversed(family, entries):
    """Build the Adobe reversed-family tables (stdenc / symbol).

    The source is reversed (Unicode value -> Adobe code) and non-injective (some
    Adobe bytes carry two Unicode values). The generator inverts it into two
    arrays:

    - <family>ByteToCodePoint[0x100]: the Decode direction. One entry per byte,
      holding the FIRST Unicode value seen for that byte in source order (the
      first-match Decode policy); zero marks an unmapped byte.
    - <family>CodePointToByte: the Encode direction. A list of (code point,
      byte) pairs covering EVERY source row, sorted by code point, so Encode
      accepts either value of a non-injective byte and yields the same byte.

    The verified row count, mapped-byte count, multi-valued byte set and the
    no-duplicate-Unicode-value property are checked at generation time (a
    divergence is a hard error, not a silent drop), keeping the provenance
    header truthful.
    """
    meta = FAMILY[family]
    if not entries:
        return None, "no entries found", False

    if any(u == 0 for u, _, _ in entries):
        return None, "source maps U+0000; the zero unmapped marker is unsafe", False

    if len(entries) != meta["expectedRows"]:
        return None, "%s row count %d does not match the verified %d" % (family, len(entries), meta["expectedRows"]), False

    unicode_seen = set()
    for u, _, _ in entries:
        if u in unicode_seen:
            return None, "%s has duplicate Unicode value U+%04X; the Encode map is ambiguous" % (family, u), False
        unicode_seen.add(u)

    # Decode direction: first match per byte, in source order.
    byte_to_cp = {}
    multi = {}
    for u, a, _ in entries:
        if a in byte_to_cp:
            multi.setdefault(a, []).append(u)
        else:
            byte_to_cp[a] = u

    if len(byte_to_cp) != meta["expectedMappedBytes"]:
        return None, "%s mapped-byte count %d does not match the verified %d" % (family, len(byte_to_cp), meta["expectedMappedBytes"]), False

    observed_multi = sorted(multi.keys())
    expected_multi = sorted(meta["multiValuedBytes"])
    if observed_multi != expected_multi:
        return None, "%s multi-valued bytes %s do not match the verified %s" % (
            family,
            [hex(b) for b in observed_multi],
            [hex(b) for b in expected_multi],
        ), False

    names = {u: name for u, _, name in entries}
    pairs = sorted((u, a) for u, a, _ in entries)

    body = [
        "        constexpr std::array<uint32_t, 0x100> %sByteToCodePoint =" % family,
        "        {",
    ]
    for b in range(0x100):
        if b in byte_to_cp:
            cp = byte_to_cp[b]
            comment = names[cp]
            if b in multi:
                comment += " [also " + ", ".join("U+%04X" % alt for alt in multi[b]) + "]"
            body.append("            0x%08X,\t//\t%s" % (cp, comment))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    # Encode direction: the inverted table (code point -> byte), emitted as two
    # parallel arrays sorted by code point so Encode accepts every source value
    # (both values of a non-injective byte map to the same byte). std::pair is
    # deliberately avoided: its user-provided constructors make brace-init in a
    # constexpr std::array fail to compile under MSVC.
    body.append("        constexpr std::array<uint32_t, %d> %sEncodeCodePoint =" % (len(pairs), family))
    body.append("        {")
    for u, a in pairs:
        body.append("            0x%08X,\t//\tbyte 0x%02X\t%s" % (u, a, names[u]))
    body.append("        };")
    body.append("        constexpr std::array<uint8_t, %d> %sEncodeByte =" % (len(pairs), family))
    body.append("        {")
    for u, a in pairs:
        body.append("            0x%02X,\t//\tU+%04X" % (a, u))
    body.append("        };")
    return emit_header(family, meta, body), None, False


def build_adobestandardencoding(entries):
    return build_adobe_reversed("adobestandardencoding", entries)


def build_adobesymbolencoding(entries):
    return build_adobe_reversed("adobesymbolencoding", entries)


def build_icu_single_byte(family, parsed):
    """Build an icu-data single-byte table (family F3), shared by icu-xml and
    icu-ucm sources.

    The source is a UTR #22 characterMapping XML file of one-to-one assignments
    <a u="XXXX" b="XX"/> (Unicode code point, single byte), or a UCM
    conversion table of |0 CHARMAP lines. The generator inverts them into the
    256-entry byteToCodePoint array, excludes U+0000 (the zero unmapped marker),
    and records the mapped count, the injectivity verdict and any duplicate or
    exclusion surprises in the provenance header. Hard checks: for icu-xml the
    <validity> state must cover s="00" e="FF" (single byte); for icu-ucm the
    single-byte property is established in parse_icu_ucm (single-byte sequences,
    mb_cur_max/uconv_class when declared); every b must be one byte 0x00-0xFF;
    a duplicate b resolves to the first match in source order and is reported,
    a duplicate u is reported.
    """
    pairs = parsed["pairs"]
    if not pairs:
        return None, "no one-to-one assignments found", False

    kind = parsed.get("kind", "icu-xml")
    sbcs_note = None

    if kind == "icu-ucm":
        # Single-byte sanity is established in parse_icu_ucm: the CHARMAP byte
        # sequences are single bytes by check, and mb_cur_max/uconv_class are
        # validated there when declared. The note is recorded in the caveat.
        sbcs_note = parsed.get("sbcNote")
    else:
        # Single-byte sanity: the source must declare a single validity state that
        # starts at byte 0x00 and ends at a byte value (end <= 0xFF). end="FF" is the
        # full-range single-byte charset; a smaller end (e.g. "7F") is a sparse
        # single-byte charset whose upper bytes are simply unused - both are single
        # byte. A state that does not start at 0x00, or whose end is not a byte
        # value, indicates a multi-byte or stateful source and is rejected.
        state = parsed["state"]
        if state is None or state[0] != "00":
            return None, "validity state %r does not start at s=00 (single-byte)" % (state,), False
        try:
            state_end = int(state[1], 16)
        except (TypeError, ValueError):
            return None, "validity state end %r is not a hex byte value" % (state[1],), False
        if state_end > 0xFF:
            return None, "validity state %r is not a single-byte range (end 0x%02X)" % (state, state_end), False

    single = {}
    duplicate_bytes = []
    seen_unicode = set()
    duplicate_unicode = []
    for u, b in pairs:
        if not (0x00 <= b <= 0xFF):
            return None, "byte 0x%02X is outside the single-byte range" % b, False
        if u in seen_unicode:
            duplicate_unicode.append(u)
        seen_unicode.add(u)
        if b in single:
            duplicate_bytes.append(b)
            continue
        single[b] = u

    mapped = {b: u for b, u in single.items() if u != 0}
    codepoints = list(mapped.values())
    injective = len(set(codepoints)) == len(codepoints)
    unmapped = 0x100 - len(mapped)

    caveat_parts = []
    if sbcs_note:
        caveat_parts.append(sbcs_note)
    if 0x00 in single:
        caveat_parts.append(
            "byte 0x00 (U+0000) is excluded - it collides with the zero unmapped "
            "marker used by the table machinery, so NUL stays unmapped even "
            "though the source defines it")
    if duplicate_bytes:
        caveat_parts.append(
            "the one-to-one section carries duplicate byte values (%s), so Decode "
            "resolves the first match in source order"
            % ", ".join("0x%02X" % b for b in sorted(duplicate_bytes)))
    if duplicate_unicode:
        caveat_parts.append(
            "the one-to-one section carries duplicate code points (%s), so Encode "
            "resolves the first match in source order"
            % ", ".join("U+%04X" % u for u in sorted(duplicate_unicode)))
    if unmapped:
        caveat_parts.append(
            "%d of the 256 bytes carry no source entry and stay unmapped" % unmapped)
    caveat_parts.append(
        "%d of 256 bytes are mapped; %s"
        % (len(mapped),
           "the mapped entries are injective (distinct code points, no duplicates), so no first-match asymmetry arises"
           if injective else
           "the mapped entries are NOT injective"))
    if parsed["excluded"]:
        if kind == "icu-ucm":
            caveat_parts.append(
                "%d excluded CHARMAP lines (%s)" % (parsed["excluded"], parsed["excludedBreakdown"]))
        else:
            caveat_parts.append(
                "%d non-one-to-one mapping elements (fallback or substitution) are excluded"
                % parsed["excluded"])

    meta = dict(FAMILY[family])
    meta["caveat"] = "; ".join(caveat_parts)

    body = [
        "        constexpr std::array<uint32_t, 0x100> %sByteToCodePoint =" % family,
        "        {",
    ]
    for b in range(0x100):
        if b in mapped:
            body.append("            0x%08X,\t//\tU+%04X" % (mapped[b], mapped[b]))
        else:
            body.append("            0x00000000,\t//\t<unmapped>")
    body.append("        };")
    return emit_header(family, meta, body), None, injective


BUILDERS = {
    "isolatin15": build_isolatin15,
    "euckr": build_euckr,
    "shiftjis": build_shiftjis,
    "windows31j": build_windows31j,
    "big5": build_big5,
    "gb2312": build_gb2312,
    "gbk": build_gbk,
    "ibm437": build_ibm437,
    "ibm850": build_ibm850,
    "ibm852": build_ibm852,
    "ibm855": build_ibm855,
    "ibm857": build_ibm857,
    "ibm860": build_ibm860,
    "ibm861": build_ibm861,
    "ibm862": build_ibm862,
    "ibm863": build_ibm863,
    "ibm866": build_ibm866,
    "ibm864": build_ibm864,
    "ibm865": build_ibm865,
    "ibm869": build_ibm869,
    "ibm775": build_ibm775,
    "ibm037": build_ibm037,
    "ibm424": build_ibm424,
    "ibm500": build_ibm500,
    "ibm1026": build_ibm1026,
    "adobestandardencoding": build_adobestandardencoding,
    "adobesymbolencoding": build_adobesymbolencoding,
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

    kind = meta.get("kind")
    entry_count = 0
    if kind == "adobe-reversed":
        entries, error = parse_adobe_reversed(source)
        if error is not None:
            return fail(error)
        entry_count = len(entries)
        result = BUILDERS[args.family](entries)
    elif kind == "icu-xml":
        parsed, error = parse_icu_xml(source)
        if error is not None:
            return fail(error)
        entry_count = len(parsed["pairs"])
        result = build_icu_single_byte(args.family, parsed)
    elif kind == "icu-ucm":
        parsed, error = parse_icu_ucm(source)
        if error is not None:
            return fail(error)
        entry_count = len(parsed["pairs"])
        result = build_icu_single_byte(args.family, parsed)
    elif kind == "rfc1345":
        parsed, error = parse_rfc1345(source)
        if error is not None:
            return fail(error)
        charsetName = meta.get("charsetName")
        if charsetName is None:
            return fail("rfc1345 family %r missing charsetName" % args.family)
        result = build_rfc1345(args.family, parsed, charsetName)
        if result[0] is None:
            return fail(result[1])
        # Count mapped entries for the output line
        header = result[0]
        entry_count = header.count("0x00000000,\t//\t<unmapped>")
        entry_count = 256 - entry_count  # mapped = 256 - unmapped
    else:
        entries, error = parse_format_a(source)
        if error is not None:
            return fail(error)
        entry_count = len(entries)
        result = BUILDERS[args.family](entries)
    if result[0] is None:
        return fail(result[1])

    header, _, injective = result
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(header, encoding="utf-8", newline="\n")

    print("family=%s source=%s entries=%d injective=%s out=%s" % (
        args.family, meta["source"].split(",")[0], entry_count, injective, out))
    print("VERDICT fail=0")
    return 0


if __name__ == "__main__":
    sys.exit(main())