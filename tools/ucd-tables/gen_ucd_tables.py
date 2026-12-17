#!/usr/bin/env python3
"""
Generate QOR Unicode property tables from the raw Unicode Character Database.

Phase 1 properties: general_category, script, canonical_combining_class,
bidi_mirroring_glyph, east_asian_width, and the canonical decomposition
mapping (compose/decompose).

Phase 2 properties (single-valued, exposed through the generic
IUnicodeFunctions::property query): the enumerated properties bidi_class,
block, line_break, grapheme_cluster_break, sentence_break, word_break,
hangul_syllable_type, joining_type, joining_group, indic_syllabic_category,
indic_positional_category, indic_conjunct_break, vertical_orientation, age
and numeric_type, plus every cleanly-binary property in PropList.txt and
DerivedCoreProperties.txt.

Script_Extensions (multi-valued) is generated separately from
ScriptExtensions.txt as per-codepoint set ordinals over contiguous script
lists, exposed through IUnicodeFunctions::script_extensions (a std::span),
not through the property query.

Numeric_Value is generated separately from UnicodeData.txt field 8 as a
sparse sorted-key rational table: three parallel arrays of length N (sorted
ascending codepoints, numerators, denominators reduced by gcd with a positive
denominator), exposed through IUnicodeFunctions::numeric_value (a
std::optional<numeric_value_t>), not through the property query. packtab does
not fit a sparse rational, so it is not packed.

Normalisation is generated from DerivedNormalizationProps.txt: the four Quick
Check properties (NFC_QC, NFD_QC, NFKC_QC, NFKD_QC; values Y/N/M, default Y)
join the enumerated property query, and Full_Composition_Exclusion and
Changes_When_NFKC_Casefolded join the binary property query. The deprecated
FC_NFKC and Expands_On_* properties are skipped. NFKC_CF and NFKC_SCF (case
folding: code point -> sequence, default <code point>, empty field -> empty
string) are generated separately as per-code-point sequence ordinals over a
deduplicated flat sequence array, exposed through IUnicodeFunctions::
nfkc_case_fold / nfkc_simple_case_fold (out-param, C-compatible), not through
the property query.

SpecialCasing.txt is generated as per-codepoint candidate blocks over a flat
candidate array: each row contributes one candidate per direction
(LOWER/TITLE/UPPER) carrying the row's condition tags (BCP 47 language tags
tr/az/lt and casing contexts Final_Sigma/After_I/More_Above/After_Soft_Dotted/
Not_Before_Dot; an empty mapping sequence means the code point is removed in
that direction), exposed through IUnicodeFunctions::special_casing (a
std::span of special_casing_mapping_t, C++-only), not through the property
query.

StandardizedVariants.txt is generated as a sorted (base, selector) key table
with pre-built appearance rows: each row is a two-codepoint sequence (base +
variation selector) whose appearance is standardised, carrying a free-form
description and the shaping environments (isolate/initial/medial/final) in
which the appearance differs, exposed through IUnicodeFunctions::
standardized_variant (a std::optional<standardized_variant_t>, C++-only), not
through the property query. Ideographic (UTS #37) and emoji (UTS #51)
variation sequences are deliberately not in this file and are not generated.

Inputs (all required, no task-encoding defaults):
  --ucd-dir      directory holding the raw UCD .txt files
  --scripts-h    the hand-written script enum header (qor::unicode::script)
  --property-h   the hand-written property enum header (qor::unicode::unicode_property_t)
  --out          the generated C++ header to write

The generated header holds only generated code: packtab-packed arrays plus the
thin lookup accessors, the script map, the decomposition arrays, the Phase 2
value-name tables, the property dispatch, and ucd_enum_value_count (each
enumerated property's value count, derived from its name table). Within
qor_unicode it is #included by exactly one translation unit; downstream TUs
link qor_unicode instead. The test TU also includes it to read the value
counts.
Regeneration overwrites --out and touches nothing hand-written, except that
this tool reports any UCD Script value missing from --scripts-h so a human can
add it. The property enum (--property-h) is hand-written and lists the Phase 2
properties; this tool validates it against the property set it builds.

Use --print-enum to emit the unicode_property_t enum body so the hand-written
enum header can be (re)created from the property set this tool builds.

Requires: pip install packtab
"""

import argparse
import math
import os
import re
import sys

try:
    import packTab
except ImportError:
    sys.exit("MISSING dependency: pip install packtab")

MAX_CP = 0x10FFFF
REPERTOIRE = MAX_CP + 1

# General_Category ordinal order, matching qor::unicode::general_category_t in
# generalcategory.h (hand-written, stable). Index 2 (Cn) is the default.
GC_ORDER = [
    "Cc", "Cf", "Cn", "Co", "Cs",
    "Ll", "Lm", "Lo", "Lt", "Lu",
    "Mc", "Me", "Mn",
    "Nd", "Nl", "No",
    "Pc", "Pd", "Pe", "Pf", "Pi", "Po", "Ps",
    "Sc", "Sk", "Sm", "So",
    "Zl", "Zp", "Zs",
]
GC_INDEX = {v: i for i, v in enumerate(GC_ORDER)}
GC_DEFAULT = GC_INDEX["Cn"]

# East_Asian_Width ordinal. N (neutral) is the @missing default and ordinal 0.
EAW_ORDER = ["N", "Na", "W", "F", "A", "H"]
EAW_INDEX = {v: i for i, v in enumerate(EAW_ORDER)}
EAW_DEFAULT = 0

HANGUL_FIRST = 0xAC00
HANGUL_COUNT = 11172

# Script_Extensions sentinel: a codepoint not listed in ScriptExtensions.txt is
# single-script, so its Script_Extensions value is its Script property value.
SCX_UNLISTED = 0xFFFF

# Phase 2 enumerated properties: (enum name, accessor short name, UCD file,
# PropertyValueAliases key used to normalise short/long value spellings, and
# the property-name filter for multi-property range files). prop_filter is None
# for single-property files whose rows are 'range ; value'; for a file that
# carries several properties (e.g. DerivedCoreProperties.txt) it names the one
# property to collect, so data rows are read as 'range ; prop ; value' and the
# @missing line as 'range ; prop ; value'.
PHASE2_ENUMERATED = [
    ("BIDI_CLASS",                "bc",   "extracted/DerivedBidiClass.txt",      "bc",   None),
    ("BLOCK",                     "blk",  "Blocks.txt",                          "blk",  None),
    ("LINE_BREAK",                "lb",   "extracted/DerivedLineBreak.txt",      "lb",   None),
    ("GRAPHENE_CLUSTER_BREAK",    "gcb",  "auxiliary/GraphemeBreakProperty.txt", "gcb",  None),
    ("SENTENCE_BREAK",            "sb",   "auxiliary/SentenceBreakProperty.txt", "sb",   None),
    ("WORD_BREAK",                "wb",   "auxiliary/WordBreakProperty.txt",     "wb",   None),
    ("HANGUL_SYLLABLE_TYPE",      "hst",  "HangulSyllableType.txt",              "hst",  None),
    ("JOINING_TYPE",              "jt",   "extracted/DerivedJoiningType.txt",    "jt",   None),
    ("JOINING_GROUP",             "jg",   "extracted/DerivedJoiningGroup.txt",   "jg",   None),
    ("INDIC_SYLLABIC_CATEGORY",   "insc", "IndicSyllabicCategory.txt",           "isc",  None),
    ("INDIC_POSITIONAL_CATEGORY", "inpc", "IndicPositionalCategory.txt",         "ipc",  None),
    ("VERTICAL_ORIENTATION",      "vo",   "VerticalOrientation.txt",             "vo",   None),
    ("AGE",                       "age",  "DerivedAge.txt",                      "age",  None),
    ("NUMERIC_TYPE",              "nt",   "extracted/DerivedNumericType.txt",    "nt",   None),
    ("INDIC_CONJUNCT_BREAK",      "incb", "DerivedCoreProperties.txt",           "InCB", "InCB"),
    ("NFC_QC",                    "nfcqc",  "DerivedNormalizationProps.txt",     "NFC_QC",  "NFC_QC"),
    ("NFD_QC",                    "ndqc",   "DerivedNormalizationProps.txt",     "NFD_QC",  "NFD_QC"),
    ("NFKC_QC",                   "nfkcqc", "DerivedNormalizationProps.txt",     "NFKC_QC", "NFKC_QC"),
    ("NFKD_QC",                   "nfkdqc", "DerivedNormalizationProps.txt",     "NFKD_QC", "NFKD_QC"),
    ("EAST_ASIAN_WIDTH",          "ea",     "EastAsianWidth.txt",                "ea",     None),
]

# Phase 2 binary property sources. Each entry is (file, whitelist): the file is
# scanned for properties; a property is binary when none of its rows carry an
# explicit value (a third field), which excludes multi-valued properties such as
# InCB. When the whitelist is not None, only those named properties are collected
# (DerivedNormalizationProps.txt also carries deprecated Expands_On_* binaries
# that must be skipped).
PHASE2_BINARY_SOURCES = [
    ("PropList.txt", None),
    ("DerivedCoreProperties.txt", None),
    ("DerivedNormalizationProps.txt", {"Full_Composition_Exclusion", "Changes_When_NFKC_Casefolded"}),
]

# NFKC_CF / NFKC_SCF (case folding) sentinel: a code point absent from
# DerivedNormalizationProps.txt folds to itself (the <code point> default).
CF_UNLISTED = 0xFFFF

# Simple case mapping sentinel: an empty UnicodeData simple-case field means the
# code point maps to itself (identity). Mapped values are code points <= MAX_CP,
# so this sentinel sits just above the repertoire and is never a real mapping.
CASE_UNMAPPED = REPERTOIRE

# SpecialCasing sentinel: a code point absent from SpecialCasing.txt has no
# full-case candidate rows; its full case is its simple mapping or identity.
SPCL_UNLISTED = 0xFFFF

# StandardizedVariants.txt field 2 shaping environments, in the order they may
# appear in the file and in qor::unicode::shaping_environment_t (hand-written,
# stable). An absent field 2 means the file records no environment restriction.
SV_ENV_ORDER = ["isolate", "initial", "medial", "final"]
SV_ENV_INDEX = {v: i for i, v in enumerate(SV_ENV_ORDER)}

# allkeys.txt collation element (UTS #10 12.1 BNF):
#   <collElement> := "[" <alt> <weight> "." <weight> "." <weight> ("." <weight>)? "]"
#   <alt>         := "*" | "."
# '*' marks a variable collation element; the fourth weight is optional (future
# CLDR) and is tolerated here but not emitted (the root exposes three levels).
ALLKEYS_CE_RE = re.compile(
    r"\[(\*|\.)([0-9A-Fa-f]{4})\.([0-9A-Fa-f]{4})\.([0-9A-Fa-f]{4})(?:\.([0-9A-Fa-f]{4}))?\]")


def parse_range_field(field):
    """'X..Y' or 'X' -> (start, end) inclusive, as ints."""
    field = field.strip()
    if ".." in field:
        a, b = field.split("..")
        return int(a, 16), int(b, 16)
    return int(field, 16), int(field, 16)


def iter_data_lines(path):
    """Yield non-comment, non-empty lines from a UCD data file."""
    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            line = line.rstrip("\n")
            if not line or line.lstrip().startswith("#"):
                continue
            yield line


def read_ucd_version(ucd_dir):
    """Read the UCD version string from ReadMe.txt ('version X.Y.Z')."""
    path = os.path.join(ucd_dir, "ReadMe.txt")
    try:
        with open(path, "r", encoding="utf-8") as f:
            text = f.read()
        m = re.search(r"version\s+([0-9.]+)", text)
        if m:
            return m.group(1)
    except OSError:
        pass
    return "unknown"


def read_script_enum(scripts_h_path):
    """Parse the qor::unicode::script enum. Returns (names, tag_to_index) where
    names is the ordered list of enum identifier names and tag_to_index maps a
    4-character script tag to its ordinal."""
    enum_re = re.compile(r"^\s*([A-Z_]+)\s*=\s*make_tag\('(\w+)','(\w+)','(\w+)','(\w+)'\)")
    names = []
    tag_to_index = {}
    with open(scripts_h_path, "r", encoding="utf-8") as f:
        for line in f:
            m = enum_re.match(line)
            if not m:
                continue
            name = m.group(1)
            tag = m.group(2) + m.group(3) + m.group(4) + m.group(5)
            if name in ("INVALID", "_MAX_VALUE"):
                continue
            tag_to_index[tag] = len(names)
            names.append(name)
    if not names:
        sys.exit("ERROR: no script enum entries found in %s" % scripts_h_path)
    return names, tag_to_index


def read_property_enum(property_h_path):
    """Parse the qor::unicode::unicode_property_t enum, returning the ordered
    list of enum identifier names."""
    if not os.path.exists(property_h_path):
        sys.exit("ERROR: property enum header %s not found (create it with --print-enum)" % property_h_path)
    names = []
    in_enum = False
    entry_re = re.compile(r"^([A-Z][A-Z0-9_]*)\s*,?\s*$")
    with open(property_h_path, "r", encoding="utf-8") as f:
        for line in f:
            s = line.strip()
            if not in_enum:
                if s.startswith("enum") and "unicode_property_t" in s:
                    in_enum = True
                continue
            if s.startswith("}"):
                break
            m = entry_re.match(s)
            if m:
                names.append(m.group(1))
    if not names:
        sys.exit("ERROR: no unicode_property_t entries found in %s" % property_h_path)
    return names


def read_script_aliases(ucd_dir):
    """PropertyValueAliases.txt sc section: long name -> 4-char short code."""
    path = os.path.join(ucd_dir, "PropertyValueAliases.txt")
    long_to_short = {}
    for line in iter_data_lines(path):
        parts = [p.strip() for p in line.split(";")]
        if parts[0] != "sc":
            continue
        # fields: "sc ; short ; long"
        if len(parts) >= 3:
            long_to_short[parts[2]] = parts[1]
    return long_to_short


def build_alias_maps(ucd_dir):
    """PropertyValueAliases.txt -> {property key: {any spelling: canonical}}.
    The canonical spelling is the first (short) field. This lets the generator
    treat short codes (data lines) and long names (@missing lines) as the same
    value, e.g. bidi 'L' == 'Left_To_Right'."""
    path = os.path.join(ucd_dir, "PropertyValueAliases.txt")
    maps = {}
    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        key = parts[0]
        forms = parts[1:]
        if not forms:
            continue
        canonical = forms[0]
        m = maps.setdefault(key, {})
        for f in forms:
            m[f] = canonical
    return maps


def normalize_value(alias_key, value, alias_maps):
    m = alias_maps.get(alias_key)
    if m and value in m:
        return m[value]
    return value


def age_sort_key(value):
    """Order Age version strings numerically (1.1 < 2.0 < ... < 18.0), with
    'Unassigned' last. Other enumerated properties sort lexicographically."""
    if value == "Unassigned":
        return (100, 0)
    parts = value.split(".")
    try:
        return (int(parts[0]), int(parts[1]) if len(parts) > 1 else 0)
    except ValueError:
        return (101, 0)


def build_general_category(ucd_dir):
    """gc ordinal per code point from UnicodeData.txt field 2."""
    data = [GC_DEFAULT] * REPERTOIRE
    path = os.path.join(ucd_dir, "UnicodeData.txt")
    for line in iter_data_lines(path):
        fields = line.split(";")
        cp = int(fields[0], 16)
        gc = fields[2].strip()
        idx = GC_INDEX.get(gc)
        if idx is None:
            sys.exit("ERROR: unknown General_Category '%s' at U+%04X" % (gc, cp))
        if cp <= MAX_CP:
            data[cp] = idx
    return data


def build_combining_class(ucd_dir):
    """ccc numeric value per code point from UnicodeData.txt field 3."""
    data = [0] * REPERTOIRE
    path = os.path.join(ucd_dir, "UnicodeData.txt")
    for line in iter_data_lines(path):
        fields = line.split(";")
        cp = int(fields[0], 16)
        ccc = int(fields[3].strip())
        if cp <= MAX_CP:
            data[cp] = ccc
    return data


def build_script(ucd_dir, scripts_h_path, names, tag_to_index):
    """sc ordinal per code point from Scripts.txt, mapped through the enum.
    Returns (data, missing_scripts) where missing_scripts are UCD Script values
    absent from the hand-written enum."""
    long_to_short = read_script_aliases(ucd_dir)
    unknown_index = tag_to_index.get("Zzzz")
    if unknown_index is None:
        sys.exit("ERROR: script enum has no UNKNOWN/Zzzz entry")
    data = [unknown_index] * REPERTOIRE
    missing = {}
    path = os.path.join(ucd_dir, "Scripts.txt")
    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        start, end = parse_range_field(parts[0])
        long_name = parts[1]
        short = long_to_short.get(long_name)
        if short is None:
            short = long_name
        idx = tag_to_index.get(short)
        if idx is None:
            missing[long_name] = missing.get(long_name, 0) + (end - start + 1)
            continue
        lo = max(start, 0)
        hi = min(end, MAX_CP)
        for cp in range(lo, hi + 1):
            data[cp] = idx
    return data, missing


def build_eastasian_width(ucd_dir):
    """East_Asian_Width ordinal per code point from EastAsianWidth.txt."""
    data = [EAW_DEFAULT] * REPERTOIRE
    path = os.path.join(ucd_dir, "EastAsianWidth.txt")
    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        start, end = parse_range_field(parts[0])
        val = parts[1]
        idx = EAW_INDEX.get(val)
        if idx is None:
            sys.exit("ERROR: unknown East_Asian_Width '%s'" % val)
        lo = max(start, 0)
        hi = min(end, MAX_CP)
        for cp in range(lo, hi + 1):
            data[cp] = idx
    return data


def build_bidi_mirroring(ucd_dir):
    """Bidi_Mirroring_Glyph delta (mirrored - original) per code point from
    BidiMirroring.txt. 0 means no mirroring glyph."""
    data = [0] * REPERTOIRE
    path = os.path.join(ucd_dir, "BidiMirroring.txt")
    for line in iter_data_lines(path):
        parts = [p.strip() for p in line.split("#", 1)[0].split(";")]
        cp = int(parts[0], 16)
        glyph = int(parts[1], 16)
        if cp <= MAX_CP:
            data[cp] = glyph - cp
    return data


def build_decomposition(ucd_dir):
    """Port of HarfBuzz gen-ucd-table.py decomposition encoding.

    Returns a dict with:
      dm_data      per-cp ordinal into the decomposition order (0 = none)
      dm1_p0, dm1_p2   single-target decomposition arrays (uint16)
      dm2_u32, dm2_u64 two-target decomposition arrays (encoded keys)
    Only canonical decompositions of 1 or 2 targets are included; Hangul
    syllables are excluded (handled algorithmically by UCDFunctions).
    """
    dm = {}
    comp_ex = set()
    ccc = build_combining_class(ucd_dir)
    path = os.path.join(ucd_dir, "UnicodeData.txt")
    for line in iter_data_lines(path):
        fields = line.split(";")
        cp = int(fields[0], 16)
        decomp_field = fields[5].strip()
        if not decomp_field:
            continue
        # Compatibility decompositions carry a '<...>' tag; skip them.
        if decomp_field.startswith("<"):
            continue
        targets = tuple(int(v, 16) for v in decomp_field.split())
        if HANGUL_FIRST <= cp < HANGUL_FIRST + HANGUL_COUNT:
            continue
        if len(targets) not in (1, 2):
            continue
        dm[cp] = targets

    # Composition Exclusion table (CompositionExclusions.txt): ranges listed.
    cx_path = os.path.join(ucd_dir, "CompositionExclusions.txt")
    for line in iter_data_lines(cx_path):
        start, end = parse_range_field(line.split("#", 1)[0].split(";")[0])
        for cp in range(start, end + 1):
            comp_ex.add(cp)

    dm1 = sorted({v for v in dm.values() if len(v) == 1})
    assert all((v[0] >> 16) in (0, 2) for v in dm1), "single decomp outside planes 0/2"
    dm1_p0 = [v[0] & 0xFFFF for v in dm1 if (v[0] >> 16) == 0]
    dm1_p2 = [v[0] & 0xFFFF for v in dm1 if (v[0] >> 16) == 2]
    dm1_order = {v: i + 1 for i, v in enumerate(dm1)}

    dm2 = sorted(
        (v + (cp if cp not in comp_ex and ccc[cp] == 0 else 0,), v)
        for cp, v in dm.items()
        if len(v) == 2
    )

    def fits_u32(key):
        return (
            (key[0] & 0xFFFFF800) == 0x0000
            and (key[1] & 0xFFFFFF80) == 0x0300
            and (key[2] & 0xFFF0C000) == 0x0000
        )

    # Partition into the 32-bit and 64-bit compose/decompose arrays. Each array
    # stays sorted by (a,b) (a subsequence of the (a,b,adjustment) sort above),
    # which compose()'s binary search requires. Ordinals are assigned over the
    # partitioned order ([u32 then u64]) so decompose()'s index arithmetic
    # (skip single-target, then u32, then u64) stays consistent even if a future
    # UCD interleaves the two classes in the raw sort.
    dm2_items_u32 = [v for v in dm2 if fits_u32(v[0])]
    dm2_items_u64 = [v for v in dm2 if not fits_u32(v[0])]
    dm2_u32 = [v[0] for v in dm2_items_u32]
    dm2_u64 = [v[0] for v in dm2_items_u64]
    dm2_ordered = dm2_items_u32 + dm2_items_u64

    l = 1 + len(dm1_p0) + len(dm1_p2)
    dm2_order = {v[1]: i + l for i, v in enumerate(dm2_ordered)}

    dm_order = {None: 0}
    dm_order.update(dm1_order)
    dm_order.update(dm2_order)

    dm_data = [0] * REPERTOIRE
    for cp, targets in dm.items():
        if cp <= MAX_CP:
            dm_data[cp] = dm_order[targets]

    return {
        "dm_data": dm_data,
        "dm1_p0": dm1_p0,
        "dm1_p2": dm1_p2,
        "dm2_u32": dm2_u32,
        "dm2_u64": dm2_u64,
    }


def build_compatibility_decomposition(ucd_dir):
    """Build the compatibility decomposition table from UnicodeData.txt field 5.

    Compatibility decompositions are entries whose field 5 starts with '<' (a
    tag like <compat>, <circle>, <font>, etc.). They can have any target count
    (1, 2, 3, ...), so they are emitted as a sparse sorted-key table over a
    deduplicated flat sequence array: keys (codepoints sorted ascending),
    starts (offsets into the flat array), counts (sequence lengths), and flat
    (all decomposition codepoints concatenated). Hangul syllables are excluded
    (handled algorithmically). Codepoints without a compatibility decomposition
    are absent from the table (the caller returns 0 for them).

    Returns {"keys", "starts", "counts", "flat", "max_len", "count"} sorted
    by codepoint."""
    path = os.path.join(ucd_dir, "UnicodeData.txt")
    entries = []
    for line in iter_data_lines(path):
        fields = line.split(";")
        cp = int(fields[0], 16)
        if cp > MAX_CP:
            continue
        decomp_field = fields[5].strip()
        if not decomp_field or not decomp_field.startswith("<"):
            continue
        if HANGUL_FIRST <= cp < HANGUL_FIRST + HANGUL_COUNT:
            continue
        targets = tuple(int(v, 16) for v in decomp_field.split() if not v.startswith("<"))
        if not targets:
            continue
        entries.append((cp, targets))
    entries.sort(key=lambda e: e[0])

    starts = []
    counts = []
    flat = []
    max_len = 0
    for cp, targets in entries:
        starts.append(len(flat))
        counts.append(len(targets))
        flat.extend(targets)
        max_len = max(max_len, len(targets))

    return {
        "keys": [e[0] for e in entries],
        "starts": starts,
        "counts": counts,
        "flat": flat,
        "max_len": max_len,
        "count": len(entries),
    }


def build_numeric_value(ucd_dir):
    """Build the Numeric_Value table from UnicodeData.txt field 8.

    Numeric_Value is per-code-point, sparse and rational (plain integers and
    n/d fractions), so packtab does not fit. It is emitted as three parallel
    arrays of length N: codepoints sorted ascending (the lookup contract),
    numerators and denominators. Each value is reduced by gcd with a positive
    denominator; plain integers get denominator 1. Codepoints whose field 8 is
    empty are absent from the table (the caller returns std::nullopt for them).

    Returns {"keys", "num", "den"} sorted by codepoint."""
    path = os.path.join(ucd_dir, "UnicodeData.txt")
    entries = []
    for line in iter_data_lines(path):
        fields = line.split(";")
        if len(fields) < 9:
            continue
        cp = int(fields[0], 16)
        if cp > MAX_CP:
            continue
        nv = fields[8].strip()
        if not nv:
            continue
        if "/" in nv:
            num_s, den_s = nv.split("/")
            num = int(num_s)
            den = int(den_s)
        else:
            num = int(nv)
            den = 1
        # Keep the denominator positive, then reduce by gcd.
        if den < 0:
            num = -num
            den = -den
        g = math.gcd(abs(num), den)
        if g:
            num //= g
            den //= g
        entries.append((cp, num, den))
    entries.sort(key=lambda e: e[0])
    return {
        "keys": [e[0] for e in entries],
        "num": [e[1] for e in entries],
        "den": [e[2] for e in entries],
    }


def build_case_fold(ucd_dir, prop):
    """Build the NFKC_CF / NFKC_SCF case-folding table from
    DerivedNormalizationProps.txt.

    Each listed code point (or range) maps to a sequence of code points. An
    empty value field means the code point maps to the EMPTY string (it is
    removed by case folding — UAX #44 section 4.2.11); a code point absent from
    the file folds to itself (the <code point> default) and keeps CF_UNLISTED.
    Identical sequences are deduplicated so the flat array stores each distinct
    fold once, mirroring build_script_extensions.

    Returns {"data", "flat", "starts", "counts", "max_len"} where set s occupies
    flat[starts[s] : starts[s] + counts[s]] (counts[s] may be 0 for the empty
    fold)."""
    path = os.path.join(ucd_dir, "DerivedNormalizationProps.txt")
    data = [CF_UNLISTED] * REPERTOIRE
    seqs = {}          # tuple(codepoints) -> sequence ordinal
    flat = []          # code points, folds concatenated
    starts = []        # flat offset per sequence ordinal
    counts = []        # fold length per sequence ordinal
    max_len = 0

    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        if len(parts) < 3 or parts[1] != prop:
            continue
        val = parts[2].strip()
        seq = tuple(int(v, 16) for v in val.split()) if val else ()
        if any(cp > MAX_CP for cp in seq):
            sys.exit("ERROR: %s fold for U+%s contains an out-of-range code point" % (prop, parts[0]))
        max_len = max(max_len, len(seq))
        if seq in seqs:
            so = seqs[seq]
        else:
            so = len(starts)
            seqs[seq] = so
            starts.append(len(flat))
            counts.append(len(seq))
            flat.extend(seq)
        start, end = parse_range_field(parts[0])
        for cp in range(max(start, 0), min(end, MAX_CP) + 1):
            data[cp] = so

    if len(starts) > 0xFFFF:
        sys.exit("ERROR: %s has %d distinct folds, exceeding the uint16 set-ordinal range" % (prop, len(starts)))

    return {"data": data, "flat": flat, "starts": starts, "counts": counts, "max_len": max_len}


def build_case_folding(ucd_dir):
    """Build the four CaseFolding.txt status tables (common/full/simple/turkic).

    Each row is '<code>; <status>; <mapping>; # <name>'. Status semantics from the
    CaseFolding.txt header:
      C = common, shared by both simple and full folding
      F = full, strings grow (may be multi-code-point)
      S = simple, a single character where it differs from the full mapping
      T = Turkic replacement for uppercase I and dotted I (tr/az only; default off)
    Simple folding uses C + S; full folding uses C + F; T replaces the normal
    mapping for its code points. Code points not listed fold to themselves.
    Identical sequences are deduplicated per table, mirroring build_case_fold.

    Returns {"common", "full", "simple", "turkic"}, each
    {"data", "flat", "starts", "counts", "max_len"}."""
    path = os.path.join(ucd_dir, "CaseFolding.txt")
    status_keys = ("C", "F", "S", "T")
    tables = {}
    for status in status_keys:
        tables[status] = {
            "data": [CF_UNLISTED] * REPERTOIRE,
            "seqs": {}, "flat": [], "starts": [], "counts": [], "max_len": 0,
        }

    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        if len(parts) < 3:
            continue
        status = parts[1]
        if status not in tables:
            sys.exit("ERROR: CaseFolding.txt has an unknown status '%s'" % status)
        table = tables[status]
        val = parts[2].strip()
        seq = tuple(int(v, 16) for v in val.split()) if val else ()
        if any(cp > MAX_CP for cp in seq):
            sys.exit("ERROR: CaseFolding.txt fold for U+%s contains an out-of-range code point" % parts[0])
        table["max_len"] = max(table["max_len"], len(seq))
        if seq in table["seqs"]:
            so = table["seqs"][seq]
        else:
            so = len(table["starts"])
            table["seqs"][seq] = so
            table["starts"].append(len(table["flat"]))
            table["counts"].append(len(seq))
            table["flat"].extend(seq)
        start, end = parse_range_field(parts[0])
        for cp in range(max(start, 0), min(end, MAX_CP) + 1):
            table["data"][cp] = so

    for status in status_keys:
        table = tables[status]
        if len(table["starts"]) > 0xFFFF:
            sys.exit("ERROR: CaseFolding.txt status %s has %d distinct folds, exceeding the uint16 set-ordinal range" % (status, len(table["starts"])))

    return {
        "common": tables["C"],
        "full": tables["F"],
        "simple": tables["S"],
        "turkic": tables["T"],
    }


def build_simple_case(ucd_dir):
    """Simple case mappings per direction from UnicodeData.txt fields 12-14
    (simple uppercase, lowercase, titlecase).

    An empty field means the code point maps to itself (identity) and is stored
    as the CASE_UNMAPPED sentinel; a non-empty field stores the mapped code
    point, which may equal the code point itself (titlecase digraphs such as
    U+01C5). Returns (upper, lower, title) dense arrays indexed by code point.
    """
    upper = [CASE_UNMAPPED] * REPERTOIRE
    lower = [CASE_UNMAPPED] * REPERTOIRE
    title = [CASE_UNMAPPED] * REPERTOIRE
    path = os.path.join(ucd_dir, "UnicodeData.txt")
    for line in iter_data_lines(path):
        fields = line.split(";")
        cp = int(fields[0], 16)
        if cp > MAX_CP:
            continue
        for data, fnum in ((upper, 12), (lower, 13), (title, 14)):
            val = fields[fnum].strip()
            if val:
                data[cp] = int(val, 16)
    return upper, lower, title


def build_special_casing(ucd_dir):
    """Build the SpecialCasing.txt full-case candidate table.

    Each row is '<code>; <lower>; <title>; <upper>; (<condition_list>;)? #
    <name>'. An empty mapping sequence field means the code point is removed in
    that direction; a code point absent from the file has no candidates (its
    full case is its simple mapping or identity). The optional condition list
    holds BCP 47 language tags (tr/az/lt) and casing contexts (Final_Sigma,
    After_I, More_Above, After_Soft_Dotted, Not_Before_Dot); no condition list
    means the mapping is unconditional. Case distinctions in the condition list
    are not significant (file header); tags are stored as spelled in the file.

    Every row contributes one candidate per direction (LOWER, TITLE, UPPER, in
    that order), grouped per code point into a block. Identical mapping
    sequences are deduplicated into a flat array, mirroring build_case_fold.
    Condition tags are stored as a flat string array with per-candidate ranges.

    Returns {"data", "block_start", "block_count", "cand_dir", "cand_seq_start",
    "cand_seq_count", "cand_cond_start", "cand_cond_count", "seq_flat",
    "cond_flat", "n_rows", "n_uncond", "n_cond", "n_seqs", "max_len"} where
    data[cp] is the candidate-block ordinal (SPCL_UNLISTED when absent) and
    block s occupies the candidates [block_start[s] : block_start[s] +
    block_count[s]]."""
    path = os.path.join(ucd_dir, "SpecialCasing.txt")
    rows = []            # (cp, (lower, title, upper) tuples, conditions tuple)
    n_uncond = 0
    n_cond = 0
    max_len = 0

    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        if len(parts) < 4:
            continue
        cp = int(parts[0], 16)
        if cp > MAX_CP:
            sys.exit("ERROR: SpecialCasing.txt has an out-of-range code point U+%s" % parts[0])
        seqs = []
        for field in parts[1:4]:
            seq = tuple(int(v, 16) for v in field.split()) if field else ()
            if any(c > MAX_CP for c in seq):
                sys.exit("ERROR: SpecialCasing.txt mapping for U+%04X contains an out-of-range code point" % cp)
            max_len = max(max_len, len(seq))
            seqs.append(seq)
        conditions = tuple(parts[4].split()) if len(parts) >= 5 and parts[4] else ()
        if conditions:
            n_cond += 1
        else:
            n_uncond += 1
        rows.append((cp, seqs, conditions))

    rows.sort(key=lambda r: r[0])

    seqs = {}            # sequence tuple -> sequence ordinal
    seq_flat = []        # code points, mapping sequences concatenated
    seq_start = []       # flat offset per sequence ordinal
    seq_count = []       # sequence length per sequence ordinal
    cond_flat = []       # condition tags, row conditions concatenated

    data = [SPCL_UNLISTED] * REPERTOIRE
    block_start = []     # candidate offset per codepoint block
    block_count = []     # candidate count per codepoint block
    cand_dir = []        # direction per candidate: 0=LOWER 1=TITLE 2=UPPER
    cand_seq_start = []  # seq_flat offset per candidate
    cand_seq_count = []  # sequence length per candidate (0 = removed)
    cand_cond_start = [] # cond_flat offset per candidate
    cand_cond_count = [] # tag count per candidate (0 = unconditional)

    prev_cp = None
    for cp, row_seqs, conditions in rows:
        if prev_cp is None or cp != prev_cp:
            block_start.append(len(cand_dir))
            block_count.append(0)
            prev_cp = cp
        block = len(block_start) - 1
        data[cp] = block
        cond_start = len(cond_flat)
        cond_flat.extend(conditions)
        cond_count = len(conditions)
        for d, seq in enumerate(row_seqs):
            if seq in seqs:
                so = seqs[seq]
            else:
                so = len(seq_start)
                seqs[seq] = so
                seq_start.append(len(seq_flat))
                seq_count.append(len(seq))
                seq_flat.extend(seq)
            cand_dir.append(d)
            cand_seq_start.append(seq_start[so])
            cand_seq_count.append(seq_count[so])
            cand_cond_start.append(cond_start)
            cand_cond_count.append(cond_count)
        block_count[block] += len(row_seqs)

    if len(block_start) > 0xFFFF:
        sys.exit("ERROR: SpecialCasing.txt has %d codepoints with candidates, exceeding the uint16 block-ordinal range" % len(block_start))
    if len(cand_dir) > 0xFFFF:
        sys.exit("ERROR: SpecialCasing.txt has %d candidates, exceeding the uint16 range" % len(cand_dir))

    return {
        "data": data,
        "block_start": block_start,
        "block_count": block_count,
        "cand_dir": cand_dir,
        "cand_seq_start": cand_seq_start,
        "cand_seq_count": cand_seq_count,
        "cand_cond_start": cand_cond_start,
        "cand_cond_count": cand_cond_count,
        "seq_flat": seq_flat,
        "cond_flat": cond_flat,
        "n_rows": len(rows),
        "n_uncond": n_uncond,
        "n_cond": n_cond,
        "n_seqs": len(seq_start),
        "max_len": max_len,
    }


def build_standardized_variants(ucd_dir):
    """Build the StandardizedVariants.txt standardised-variation-sequence table.

    Each row is '<base> <selector>; <description>; [<shaping environments>] #
    <name>'. Every row is exactly a two-codepoint sequence (base + variation
    selector) and every sequence in the file is distinct; there is no
    variant-to-canonical mapping, the file is a whitelist of standardised
    sequences. Field 1 is a free-form appearance description (parentheses are
    forbidden by the file header). Field 2 lists the shaping environments
    (isolate/initial/medial/final) in which the appearance differs; an absent
    field 2 means the file records no environment restriction.

    Rows are keyed by (base, selector) packed into a uint64 and sorted
    ascending for binary search. Environments are stored as a flat ordinal
    array with per-row ranges; appearance rows are pre-built as
    standardized_variant_t entries (description string_view + environments
    span), mirroring the special_casing candidate array.

    Returns {"keys", "desc", "env_flat", "env_start", "env_count", "n_rows",
    "n_with_envs", "n_env_tokens"} where keys[i] = (base << 32) | selector."""
    path = os.path.join(ucd_dir, "StandardizedVariants.txt")
    rows = []            # (key, description, environment ordinals tuple)
    seen = set()

    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        if len(parts) < 2:
            continue
        seq = parts[0].split()
        if len(seq) != 2:
            sys.exit("ERROR: StandardizedVariants.txt row '%s' is not a two-codepoint sequence" % parts[0])
        base = int(seq[0], 16)
        selector = int(seq[1], 16)
        if base > MAX_CP or selector > MAX_CP:
            sys.exit("ERROR: StandardizedVariants.txt row '%s' contains an out-of-range code point" % parts[0])
        key = (base << 32) | selector
        if key in seen:
            sys.exit("ERROR: StandardizedVariants.txt has a duplicate sequence U+%04X U+%04X" % (base, selector))
        seen.add(key)
        description = parts[1]
        if len(parts) >= 3 and parts[2]:
            tokens = parts[2].split()
            for t in tokens:
                if t not in SV_ENV_INDEX:
                    sys.exit("ERROR: StandardizedVariants.txt row U+%04X U+%04X has an unknown shaping environment '%s'" % (base, selector, t))
            envs = tuple(SV_ENV_INDEX[t] for t in tokens)
        else:
            envs = ()
        rows.append((key, description, envs))

    rows.sort(key=lambda r: r[0])

    env_flat = []        # environment ordinals, row environments concatenated
    env_start = []       # env_flat offset per row
    env_count = []       # environment count per row (0 = no restriction)
    for key, description, envs in rows:
        env_start.append(len(env_flat))
        env_count.append(len(envs))
        env_flat.extend(envs)

    return {
        "keys": [r[0] for r in rows],
        "desc": [r[1] for r in rows],
        "env_flat": env_flat,
        "env_start": env_start,
        "env_count": env_count,
        "n_rows": len(rows),
        "n_with_envs": sum(1 for r in rows if r[2]),
        "n_env_tokens": len(env_flat),
    }


def build_collation(ucd_dir):
    """Build the DUCET collation weight tables from allkeys.txt (UCA 18.0.0).

    Parses the @version line, the @implicitweights lines (range ; lead unit, the
    siniform-ideographic implicit-weight parameters of UTS #10 10.1.3), and the
    entries '<charList> ; <collElement>+ # comment'. Each collation element is
    '[<alt><w1>.<w2>.<w3>(.<w4>)?]' with <alt> '*' (variable) or '.'; a fourth
    weight is tolerated (future CLDR) but not emitted - the root exposes three
    levels (primary/secondary/tertiary) at Non-ignorable variable weighting,
    where the '*' marker does not alter the L1-L3 weights.

    Single-codepoint entries become a sparse sorted key array plus a per-codepoint
    CE-list ordinal over a deduplicated flat CE array (mirroring the case-fold
    tables). Multi-codepoint entries (contractions) become a separate table: sorted
    code-point-sequence keys with per-contraction CE ordinals. Hangul syllables are
    absent from the DUCET (they derive at runtime).

    Returns a dict with the emitted arrays and the report counts."""
    path = os.path.join(ucd_dir, "allkeys.txt")
    version = None
    implicit = []            # (start, end, lead_unit)
    entries = []             # (charlist tuple, CE-list tuple of (p, s, t))
    n_variable = 0
    n_fourth = 0

    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            line = line.rstrip("\n")
            if not line.strip():
                continue
            if line.startswith("#"):
                continue
            if line.startswith("@version"):
                version = line.split(None, 1)[1].strip()
                continue
            if line.startswith("@implicitweights"):
                head = line.split("#", 1)[0]
                rest = head.split(None, 1)[1]   # drop the directive keyword
                parts = [p.strip() for p in rest.split(";")]
                if len(parts) < 2:
                    sys.exit("ERROR: allkeys.txt malformed @implicitweights line: %s" % line[:60])
                start, end = parse_range_field(parts[0])
                implicit.append((start, end, int(parts[1], 16)))
                continue
            if line.startswith("@"):
                sys.exit("ERROR: allkeys.txt has an unknown directive: %s" % line[:60])
            head = line.split("#", 1)[0]
            parts = [p.strip() for p in head.split(";")]
            if len(parts) != 2:
                sys.exit("ERROR: allkeys.txt malformed entry: %s" % line[:60])
            charlist = tuple(int(c, 16) for c in parts[0].split())
            if not charlist:
                sys.exit("ERROR: allkeys.txt entry with an empty charlist: %s" % line[:60])
            if any(c > MAX_CP for c in charlist):
                sys.exit("ERROR: allkeys.txt entry has an out-of-range code point: %s" % line[:60])
            matches = ALLKEYS_CE_RE.findall(parts[1])
            if ALLKEYS_CE_RE.sub("", parts[1]).strip():
                sys.exit("ERROR: allkeys.txt entry has an unparseable collation element: %s" % line[:60])
            if not matches:
                sys.exit("ERROR: allkeys.txt entry has no collation elements: %s" % line[:60])
            for m in matches:
                if m[0] == "*":
                    n_variable += 1
                if m[4]:
                    n_fourth += 1
            ce_list = tuple((int(m[1], 16), int(m[2], 16), int(m[3], 16)) for m in matches)
            entries.append((charlist, ce_list))

    if version is None:
        sys.exit("ERROR: allkeys.txt has no @version line")

    # Deduplicate CE lists: the flat array stores each distinct list once.
    ce_lists = {}            # CE-list tuple -> ordinal
    ce_flat = []             # (primary, secondary, tertiary) triples, concatenated
    ce_start = []            # ce_flat offset per distinct CE list
    ce_count = []            # CE count per distinct CE list

    def ce_ordinal(ce_list):
        if ce_list in ce_lists:
            return ce_lists[ce_list]
        ord_ = len(ce_start)
        ce_lists[ce_list] = ord_
        ce_start.append(len(ce_flat))
        ce_count.append(len(ce_list))
        ce_flat.extend(ce_list)
        return ord_

    singles = []             # (cp, ce_ordinal)
    contractions = []        # (charlist tuple, ce_ordinal)
    for charlist, ce_list in entries:
        ord_ = ce_ordinal(ce_list)
        if len(charlist) == 1:
            singles.append((charlist[0], ord_))
        else:
            contractions.append((charlist, ord_))

    singles.sort(key=lambda e: e[0])
    contractions.sort(key=lambda e: e[0])

    # Contraction keys: code points concatenated, entries sorted by sequence.
    ctt_keys_flat = []
    ctt_start = []
    ctt_len = []
    ctt_ord = []
    ctt_max_len = 0
    for charlist, ord_ in contractions:
        ctt_start.append(len(ctt_keys_flat))
        ctt_len.append(len(charlist))
        ctt_ord.append(ord_)
        ctt_keys_flat.extend(charlist)
        ctt_max_len = max(ctt_max_len, len(charlist))

    if len(ce_start) > 0xFFFFFFFF:
        sys.exit("ERROR: allkeys.txt has too many distinct CE lists")
    if max(ce_count) > 0xFFFF:
        sys.exit("ERROR: allkeys.txt has a CE list longer than the uint16 count range")

    return {
        "version": version,
        "implicit": implicit,
        "keys": [cp for cp, _ in singles],
        "ce_ord": [o for _, o in singles],
        "ctt_keys_flat": ctt_keys_flat,
        "ctt_start": ctt_start,
        "ctt_len": ctt_len,
        "ctt_ord": ctt_ord,
        "ctt_max_len": ctt_max_len,
        "ce_flat": ce_flat,
        "ce_start": ce_start,
        "ce_count": ce_count,
        "n_single": len(singles),
        "n_contraction": len(contractions),
        "n_implicit": len(implicit),
        "n_variable": n_variable,
        "n_fourth": n_fourth,
        "max_ce_list": max(ce_count),
    }


def build_enumerated(ucd_dir, src, alias_key, alias_maps, prop_filter=None):
    """Build a per-code-point ordinal table for an enumerated property from a
    range file, honouring @missing defaults (main and sub-range) and
    normalising short/long value spellings.

    When prop_filter is None the file is single-property: data rows are
    'range ; value' and @missing lines carry the value after the range. When
    prop_filter is set the file carries several properties and rows name the
    property explicitly: data rows are 'range ; prop ; value' and @missing
    lines are 'range ; prop ; value'. Only rows whose property field equals
    prop_filter are collected, and the value is the third field; a 2-field
    @missing line (no property field) is ignored.

    Returns (data, value_names, default_ordinal)."""
    path = os.path.join(ucd_dir, src)
    main_default = None
    ranges = []            # explicit data rows: (start, end, value)
    sub_range_missing = [] # @missing rows covering a sub-range
    value_set = set()

    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            line = line.rstrip("\n")
            if line.lstrip().startswith("#"):
                if "@missing" in line:
                    if prop_filter is not None:
                        m = re.search(r"@missing:\s*([^;]+);\s*([^;]+);\s*([^\s#]+)", line)
                        if m and m.group(2).strip() == prop_filter:
                            rng = m.group(1).strip()
                            val = normalize_value(alias_key, m.group(3).strip(), alias_maps)
                            start, end = parse_range_field(rng)
                            value_set.add(val)
                            if start == 0 and end == MAX_CP:
                                main_default = val
                            else:
                                sub_range_missing.append((start, end, val))
                    else:
                        m = re.search(r"@missing:\s*([^;]+);\s*([^\s#]+)", line)
                        if m:
                            rng = m.group(1).strip()
                            val = normalize_value(alias_key, m.group(2).strip(), alias_maps)
                            start, end = parse_range_field(rng)
                            value_set.add(val)
                            if start == 0 and end == MAX_CP:
                                main_default = val
                            else:
                                sub_range_missing.append((start, end, val))
                continue
            if not line.strip():
                continue
            head = line.split("#", 1)[0]
            parts = [p.strip() for p in head.split(";")]
            start, end = parse_range_field(parts[0])
            if prop_filter is not None:
                if len(parts) < 3 or parts[1] != prop_filter:
                    continue
                val = normalize_value(alias_key, parts[2], alias_maps)
            else:
                val = normalize_value(alias_key, parts[1], alias_maps)
            value_set.add(val)
            ranges.append((start, end, val))

    if main_default is None:
        sys.exit("ERROR: %s has no full-repertoire @missing default" % src)

    sort_key = age_sort_key if alias_key == "age" else None
    values = sorted(value_set, key=sort_key)
    value_index = {v: i for i, v in enumerate(values)}
    default_ordinal = value_index[main_default]

    data = [default_ordinal] * REPERTOIRE
    for start, end, val in sub_range_missing:
        for cp in range(max(start, 0), min(end, MAX_CP) + 1):
            data[cp] = value_index[val]
    for start, end, val in ranges:
        for cp in range(max(start, 0), min(end, MAX_CP) + 1):
            data[cp] = value_index[val]

    return data, values, default_ordinal


def collect_binary_props(ucd_dir, src):
    """Return the sorted list of cleanly-binary property names in a range file:
    a property is binary when none of its rows carry an explicit value."""
    path = os.path.join(ucd_dir, src)
    all_props = set()
    multi_valued = set()
    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        prop = parts[1]
        all_props.add(prop)
        if len(parts) >= 3:
            multi_valued.add(prop)
    return sorted(all_props - multi_valued)


def build_binary(ucd_dir, src, prop):
    """Build a per-code-point 0/1 table for a binary property (Y ranges listed,
    default N)."""
    path = os.path.join(ucd_dir, src)
    data = [0] * REPERTOIRE
    for line in iter_data_lines(path):
        head = line.split("#", 1)[0]
        parts = [p.strip() for p in head.split(";")]
        if parts[1] != prop:
            continue
        start, end = parse_range_field(parts[0])
        val = 1
        if len(parts) >= 3:
            val = 1 if parts[2].upper().startswith("Y") else 0
        for cp in range(max(start, 0), min(end, MAX_CP) + 1):
            data[cp] = val
    return data


def enum_name_for(prop):
    """UCD property name -> enum identifier, e.g. 'White_Space' -> 'WHITE_SPACE'."""
    return re.sub(r"[^A-Za-z0-9]+", "_", prop).upper()


def build_script_extensions(ucd_dir, tag_to_index, names):
    """Build the Script_Extensions table from ScriptExtensions.txt.

    Each listed codepoint maps to a set ordinal; identical script sets are
    deduplicated so the flat array stores each distinct set once. Unlisted
    codepoints keep SCX_UNLISTED (their Script_Extensions value is their Script
    property value, resolved by the caller from ucd_sc/ucd_sc_map).

    Returns {"data", "flat" (script ordinals), "starts", "counts", "missing"}.
    'flat'/'starts'/'counts' are parallel per-set arrays: set s occupies
    flat[starts[s] : starts[s]+counts[s]]."""
    path = os.path.join(ucd_dir, "ScriptExtensions.txt")
    data = [SCX_UNLISTED] * REPERTOIRE
    missing = set()
    sets = {}          # tuple(sorted script ordinals) -> set ordinal
    flat = []          # script ordinals, sets concatenated
    starts = []        # flat offset per set ordinal
    counts = []        # set size per set ordinal

    def get_set(ordinals):
        key = tuple(sorted(set(ordinals)))
        if key in sets:
            return sets[key]
        so = len(starts)
        sets[key] = so
        starts.append(len(flat))
        counts.append(len(key))
        flat.extend(key)
        return so

    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            line = line.rstrip("\n")
            if not line or line.lstrip().startswith("#"):
                continue
            head = line.split("#", 1)[0]
            parts = [p.strip() for p in head.split(";")]
            start, end = parse_range_field(parts[0])
            ordinals = []
            ok = True
            for abbr in parts[1].split():
                idx = tag_to_index.get(abbr)
                if idx is None:
                    missing.add(abbr)
                    ok = False
                    break
                ordinals.append(idx)
            if not ok:
                continue
            so = get_set(ordinals)
            for cp in range(max(start, 0), min(end, MAX_CP) + 1):
                data[cp] = so

    return {"data": data, "flat": flat, "starts": starts,
            "counts": counts, "missing": sorted(missing)}


def accessor_for(prop):
    """UCD property name -> packtab accessor short name, e.g. 'White_Space' ->
    'white_space'."""
    return re.sub(r"[^A-Za-z0-9]+", "_", prop).lower()


def phase2_properties(ucd_dir):
    """Build the Phase 2 property table: {enum name: property dict}. Property
    dicts carry enum, accessor, kind ('enum'/'binary'), source and, for enum
    kind, the alias key and built value names."""
    alias_maps = build_alias_maps(ucd_dir)
    props = {}
    for enum, accessor, src, alias_key, prop_filter in PHASE2_ENUMERATED:
        data, values, default_ordinal = build_enumerated(ucd_dir, src, alias_key, alias_maps, prop_filter)
        props[enum] = {
            "enum": enum, "accessor": accessor, "kind": "enum", "src": src,
            "data": data, "values": values, "default": default_ordinal,
        }
    for src, whitelist in PHASE2_BINARY_SOURCES:
        for prop in collect_binary_props(ucd_dir, src):
            if whitelist is not None and prop not in whitelist:
                continue
            enum = enum_name_for(prop)
            props[enum] = {
                "enum": enum, "accessor": accessor_for(prop), "kind": "binary",
                "src": src, "prop": prop, "data": build_binary(ucd_dir, src, prop),
                "default": 0,
            }
    return props


def emit_property_enum(names):
    """Emit the unicode_property_t enum class text for the given ordered names."""
    lines = ["enum class unicode_property_t", "{"]
    for i, n in enumerate(names):
        comma = "," if i < len(names) - 1 else ""
        lines.append("    %s%s" % (n, comma))
    lines.append("};")
    return "\n".join(lines)


def c_string(value):
    return '"' + value.replace("\\", "\\\\").replace('"', '\\"') + '"'


def fmt_hex_list(values, per_line=8, fmt="0x%04X"):
    lines = []
    for i in range(0, len(values), per_line):
        chunk = values[i:i + per_line]
        lines.append("    " + ", ".join(fmt % v for v in chunk) + ",")
    return "\n".join(lines)


def generate(ucd_dir, scripts_h_path, property_h_path, out_path):
    version = read_ucd_version(ucd_dir)
    names, tag_to_index = read_script_enum(scripts_h_path)

    # Phase 1 tables.
    gc = build_general_category(ucd_dir)
    ccc = build_combining_class(ucd_dir)
    sc, missing_scripts = build_script(ucd_dir, scripts_h_path, names, tag_to_index)
    eaw = build_eastasian_width(ucd_dir)
    bmg = build_bidi_mirroring(ucd_dir)
    decomp = build_decomposition(ucd_dir)
    compat_decomp = build_compatibility_decomposition(ucd_dir)
    nv = build_numeric_value(ucd_dir)
    cf = build_case_fold(ucd_dir, "NFKC_CF")
    scf = build_case_fold(ucd_dir, "NFKC_SCF")
    cf_status = build_case_folding(ucd_dir)
    simple_upper, simple_lower, simple_title = build_simple_case(ucd_dir)
    spcl = build_special_casing(ucd_dir)
    sv = build_standardized_variants(ucd_dir)
    coll = build_collation(ucd_dir)

    # Script_Extensions (multi-valued): set ordinal per codepoint.
    scx = build_script_extensions(ucd_dir, tag_to_index, names)
    if scx["missing"]:
        sys.exit("ERROR: ScriptExtensions.txt uses script values absent from the script enum: %s"
                 % ", ".join(scx["missing"]))

    # Phase 2 properties + the hand-written property enum.
    phase2 = phase2_properties(ucd_dir)
    prop_enum = read_property_enum(property_h_path)

    unknown = [n for n in prop_enum if n not in phase2]
    if unknown:
        sys.exit("ERROR: unicode_property_t entries with no Phase 2 table: %s" % ", ".join(unknown))
    unlisted = [e for e in phase2 if e not in prop_enum]
    if unlisted:
        print("WARNING: Phase 2 properties absent from unicode_property_t (add them, then regenerate): %s"
              % ", ".join(sorted(unlisted)))

    code = packTab.Code("ucd")

    def pack(name, data, default, compression=3):
        sol = packTab.pack_table(data, default=default, compression=compression)
        sol.genCode(code, name, var="u", language="c", private=True)

    pack("gc", gc, GC_DEFAULT)
    pack("sc", sc, tag_to_index.get("Zzzz"))
    pack("ccc", ccc, 0)
    pack("bmg", bmg, 0)
    pack("eaw", eaw, EAW_DEFAULT)
    pack("dm", decomp["dm_data"], 0)
    pack("scx", scx["data"], SCX_UNLISTED)
    pack("nfkc_cf", cf["data"], CF_UNLISTED)
    pack("nfkc_scf", scf["data"], CF_UNLISTED)
    pack("cf_common", cf_status["common"]["data"], CF_UNLISTED)
    pack("cf_full", cf_status["full"]["data"], CF_UNLISTED)
    pack("cf_simple", cf_status["simple"]["data"], CF_UNLISTED)
    pack("cf_turkic", cf_status["turkic"]["data"], CF_UNLISTED)
    pack("simple_upper", simple_upper, CASE_UNMAPPED)
    pack("simple_lower", simple_lower, CASE_UNMAPPED)
    pack("simple_title", simple_title, CASE_UNMAPPED)
    pack("special_casing", spcl["data"], SPCL_UNLISTED)
    for enum in prop_enum:
        p = phase2[enum]
        pack(p["accessor"], p["data"], p["default"])

    import io
    buf = io.StringIO()
    code.print_code(file=buf, private=True, language="c")
    packtab_body = buf.getvalue()

    # Script map: enum value per sc ordinal.
    sc_map_lines = []
    for i in range(0, len(names), 4):
        chunk = names[i:i + 4]
        sc_map_lines.append("    " + ", ".join("script::" + n for n in chunk) + ",")
    sc_map_body = "\n".join(sc_map_lines)

    # Decomposition arrays.
    dm1_p0_body = fmt_hex_list(decomp["dm1_p0"])
    dm1_p2_body = fmt_hex_list(decomp["dm1_p2"])
    dm2_u32_body = fmt_hex_list(decomp["dm2_u32"], fmt="encode3_11_7_14 (0x%04X, 0x%04X, 0x%04X)")
    dm2_u64_body = fmt_hex_list(decomp["dm2_u64"], fmt="encode3 (0x%04X, 0x%04X, 0x%04X)")

    # Numeric_Value: sparse sorted-key rational arrays (field 8 of UnicodeData.txt).
    # Codepoints render as hex; numerators/denominators render as plain decimal so
    # values beyond 32 bits (up to 10^12) keep their full magnitude.
    nv_keys_body = fmt_hex_list(nv["keys"], fmt="0x%04X")
    nv_num_body = fmt_hex_list(nv["num"], fmt="%d")
    nv_den_body = fmt_hex_list(nv["den"], fmt="%d")

    # Phase 2 value-name tables (enumerated properties only), in enum order.
    name_table_bodies = []
    for enum in prop_enum:
        p = phase2[enum]
        if p["kind"] != "enum":
            continue
        name_table_bodies.append((enum, p["accessor"], p["values"]))

    # Property dispatch: enum -> accessor.
    dispatch_lines = []
    for enum in prop_enum:
        p = phase2[enum]
        dispatch_lines.append("        case unicode_property_t::%s: return ucd_%s(cp);" % (enum, p["accessor"]))
    dispatch_body = "\n".join(dispatch_lines)

    # Value-name dispatch: enum -> name table lookup (enumerated only).
    name_dispatch_lines = []
    for enum in prop_enum:
        p = phase2[enum]
        if p["kind"] != "enum":
            continue
        acc = p["accessor"]
        name_dispatch_lines.append(
            "        case unicode_property_t::%s:\n"
            "            return value < (sizeof(ucd_%s_names) / sizeof(ucd_%s_names[0])) ? ucd_%s_names[value] : nullptr;"
            % (enum, acc, acc, acc))
    name_dispatch_body = "\n".join(name_dispatch_lines)

    header = []
    header.append("// Copyright Querysoft Limited 2008 - Present")
    header.append("// SPDX-License-Identifier: BSL-1.0")
    header.append("// doc: docs/src/qor/essentials/text/unicode/ucdtables_gen.md")
    header.append("// GENERATED FILE - DO NOT EDIT.")
    header.append("// Regenerate with tools/ucd-tables/gen_ucd_tables.py from the Unicode")
    header.append("// Character Database. Source: UCD %s." % version)
    header.append("//")
    header.append("#ifndef QOR_PP_H_TEXT_UNICODE_UCDTABLES_GEN")
    header.append("#define QOR_PP_H_TEXT_UNICODE_UCDTABLES_GEN")
    header.append("")
    header.append("#include <stdint.h>")
    header.append("#include <span>")
    header.append("#include <string_view>")
    header.append('#include "codepoint.h"')
    header.append('#include "func.h"')
    header.append('#include "scripts.h"')
    header.append('#include "unicodeproperty.h"')
    header.append("")
    header.append("namespace qor{ namespace unicode{")
    header.append("")
    header.append("    // UCD version the tables were generated from (single source of truth).")
    header.append("    static constexpr std::string_view ucd_version = \"%s\";" % version)
    header.append("")
    header.append("    // Code-point packing helpers used by the decomposition tables.")
    header.append("    constexpr uint64_t encode3(unsigned int x, unsigned int y, unsigned int z)")
    header.append("    {")
    header.append("        return (((uint64_t) (x) << 42) | ((uint64_t) (y) << 21) | (uint64_t) (z));")
    header.append("    }")
    header.append("")
    header.append("    constexpr codepoint_t decode3_1(uint64_t v)")
    header.append("    {")
    header.append("        return ((codepoint_t) ((v) >> 42));")
    header.append("    }")
    header.append("")
    header.append("    constexpr codepoint_t decode3_2(uint64_t v)")
    header.append("    {")
    header.append("        return ((codepoint_t) ((v) >> 21) & 0x1FFFFFu);")
    header.append("    }")
    header.append("")
    header.append("    constexpr codepoint_t decode3_3(uint64_t v)")
    header.append("    {")
    header.append("        return ((codepoint_t) (v) & 0x1FFFFFu);")
    header.append("    }")
    header.append("")
    header.append("    constexpr uint32_t encode3_11_7_14(unsigned int x, unsigned int y, unsigned int z)")
    header.append("    {")
    header.append("        return (((uint32_t) ((x) & 0x07FFu) << 21) | (((uint32_t) (y) & 0x007Fu) << 14) | (uint32_t) ((z) & 0x3FFFu));")
    header.append("    }")
    header.append("")
    header.append("    constexpr codepoint_t decode3_11_7_14_1(uint64_t v)")
    header.append("    {")
    header.append("        return ((codepoint_t) ((v) >> 21));")
    header.append("    }")
    header.append("")
    header.append("    constexpr codepoint_t decode3_11_7_14_2(uint64_t v)")
    header.append("    {")
    header.append("        return ((codepoint_t) (((v) >> 14) & 0x007Fu) | 0x0300);")
    header.append("    }")
    header.append("")
    header.append("    constexpr codepoint_t decode3_11_7_14_3(uint64_t v)")
    header.append("    {")
    header.append("        return ((codepoint_t) (v) & 0x3FFFu);")
    header.append("    }")
    header.append("")
    header.append("    // packtab-packed property arrays and O(1) accessors.")
    header.append(packtab_body.rstrip())
    header.append("")
    header.append("    // Script enum value per Script ordinal (indexed by ucd_sc()).")
    header.append("    static const script ucd_sc_map[%d] =" % len(names))
    header.append("    {")
    header.append(sc_map_body)
    header.append("    };")
    header.append("")
    header.append("    // Script_Extensions: per-set script lists. ucd_scx(cp) gives the set")
    header.append("    // ordinal, or ucd_scx_unlisted for single-script codepoints (whose")
    header.append("    // Script_Extensions value is their Script property value).")
    header.append("    constexpr uint16_t ucd_scx_unlisted = %d;" % SCX_UNLISTED)
    header.append("")
    header.append("    static const script ucd_scx_flat[%d] =" % len(scx["flat"]))
    header.append("    {")
    flat_lines = []
    for i in range(0, len(scx["flat"]), 6):
        chunk = scx["flat"][i:i + 6]
        flat_lines.append("        " + ", ".join("script::" + names[o] for o in chunk) + ",")
    header.append("\n".join(flat_lines))
    header.append("    };")
    header.append("")
    header.append("    static const uint16_t ucd_scx_start[%d] =" % len(scx["starts"]))
    header.append("    {")
    header.append(fmt_hex_list(scx["starts"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint16_t ucd_scx_count[%d] =" % len(scx["counts"]))
    header.append("    {")
    header.append(fmt_hex_list(scx["counts"]))
    header.append("    };")
    header.append("")
    header.append("    // Canonical decomposition tables (compose/decompose).")
    header.append("    static const uint16_t ucd_dm1_p0_map[%d] =" % len(decomp["dm1_p0"]))
    header.append("    {")
    header.append(dm1_p0_body)
    header.append("    };")
    header.append("")
    header.append("    static const uint16_t ucd_dm1_p2_map[%d] =" % len(decomp["dm1_p2"]))
    header.append("    {")
    header.append(dm1_p2_body)
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_dm2_u32_map[%d] =" % len(decomp["dm2_u32"]))
    header.append("    {")
    header.append(dm2_u32_body)
    header.append("    };")
    header.append("")
    header.append("    static const uint64_t ucd_dm2_u64_map[%d] =" % len(decomp["dm2_u64"]))
    header.append("    {")
    header.append(dm2_u64_body)
    header.append("    };")
    header.append("")
    header.append("    // Numeric_Value (UnicodeData.txt field 8): sparse sorted-key rational")
    header.append("    // table. ucd_nv_keys is ascending (the lookup contract); a codepoint")
    header.append("    // absent from the table has no Numeric_Value. ucd_nv_num/ucd_nv_den are")
    header.append("    // parallel arrays, each value reduced by gcd with denominator > 0.")
    header.append("    static const uint32_t ucd_nv_keys[%d] =" % len(nv["keys"]))
    header.append("    {")
    header.append(nv_keys_body)
    header.append("    };")
    header.append("")
    header.append("    static const int64_t ucd_nv_num[%d] =" % len(nv["num"]))
    header.append("    {")
    header.append(nv_num_body)
    header.append("    };")
    header.append("")
    header.append("    static const int64_t ucd_nv_den[%d] =" % len(nv["den"]))
    header.append("    {")
    header.append(nv_den_body)
    header.append("    };")
    header.append("")

    # Compatibility decomposition (UnicodeData.txt field 5 tagged entries): sparse
    # sorted-key table over a flat sequence array. ucd_cd_keys is ascending (the
    # lookup contract); a codepoint absent from the table has no compatibility
    # decomposition (the caller returns 0). ucd_cd_start/ucd_cd_count give the
    # offset and length of the decomposition sequence in ucd_cd_flat.
    header.append("    // Compatibility decomposition (UnicodeData.txt field 5 tagged entries):")
    header.append("    // sparse sorted-key table over a flat sequence array. ucd_cd_keys is")
    header.append("    // ascending (the lookup contract); a codepoint absent from the table has")
    header.append("    // no compatibility decomposition. ucd_cd_start/ucd_cd_count give the")
    header.append("    // offset and length of the decomposition sequence in ucd_cd_flat.")
    header.append("    // Maximum decomposition length: %d codepoints." % compat_decomp["max_len"])
    header.append("    static const uint32_t ucd_cd_keys[%d] =" % len(compat_decomp["keys"]))
    header.append("    {")
    header.append(fmt_hex_list(compat_decomp["keys"], fmt="0x%04X"))
    header.append("    };")
    header.append("")
    header.append("    static const uint16_t ucd_cd_start[%d] =" % len(compat_decomp["starts"]))
    header.append("    {")
    header.append(fmt_hex_list(compat_decomp["starts"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint16_t ucd_cd_count[%d] =" % len(compat_decomp["counts"]))
    header.append("    {")
    header.append(fmt_hex_list(compat_decomp["counts"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_cd_flat[%d] =" % len(compat_decomp["flat"]))
    header.append("    {")
    flat_lines = []
    for i in range(0, len(compat_decomp["flat"]), 8):
        chunk = compat_decomp["flat"][i:i + 8]
        flat_lines.append("        " + ", ".join("0x%04X" % c for c in chunk) + ",")
    header.append("\n".join(flat_lines))
    header.append("    };")
    header.append("")

    # NFKC_CF / NFKC_SCF case folding: per-code-point fold-sequence ordinals over
    # a deduplicated flat sequence array. ucd_<x>_unlisted marks code points that
    # fold to themselves; a zero count means the fold is the empty string.
    for prefix, table in (("nfkc_cf", cf), ("nfkc_scf", scf)):
        header.append("    // %s case folding (DerivedNormalizationProps.txt). ucd_%s(cp) gives the" % (prefix.replace("_", " ").upper(), prefix))
        header.append("    // fold-sequence ordinal, or ucd_%s_unlisted for code points that fold to" % prefix)
        header.append("    // themselves; a zero count means the code point folds to the empty string.")
        header.append("    constexpr uint16_t ucd_%s_unlisted = %d;" % (prefix, CF_UNLISTED))
        header.append("")
        header.append("    static const uint32_t ucd_%s_flat[%d] =" % (prefix, len(table["flat"])))
        header.append("    {")
        flat_lines = []
        for i in range(0, len(table["flat"]), 8):
            chunk = table["flat"][i:i + 8]
            flat_lines.append("        " + ", ".join("0x%04X" % c for c in chunk) + ",")
        header.append("\n".join(flat_lines))
        header.append("    };")
        header.append("")
        header.append("    static const uint16_t ucd_%s_start[%d] =" % (prefix, len(table["starts"])))
        header.append("    {")
        header.append(fmt_hex_list(table["starts"]))
        header.append("    };")
        header.append("")
        header.append("    static const uint16_t ucd_%s_count[%d] =" % (prefix, len(table["counts"])))
        header.append("    {")
        header.append(fmt_hex_list(table["counts"]))
        header.append("    };")
        header.append("")

    # CaseFolding.txt default case folding: four status tables (common/full/
    # simple/turkic). Simple folding uses common + simple; full folding uses
    # common + full; turkic (T) replaces the normal mapping for uppercase I and
    # dotted I (tr/az locales).
    header.append("    // CaseFolding.txt default case folding. Four status tables: common (C),")
    header.append("    // full (F), simple (S), turkic (T). ucd_cf_<status>(cp) gives the fold-")
    header.append("    // sequence ordinal, or ucd_cf_unlisted for code points that fold to themselves.")
    header.append("    // Simple folding = common + simple; full folding = common + full; turkic")
    header.append("    // replaces the normal mapping for U+0049 and U+0130 (tr/az).")
    header.append("    constexpr uint16_t ucd_cf_unlisted = %d;" % CF_UNLISTED)
    header.append("")
    for prefix, table in (("cf_common", cf_status["common"]),
                          ("cf_full", cf_status["full"]),
                          ("cf_simple", cf_status["simple"]),
                          ("cf_turkic", cf_status["turkic"])):
        header.append("    static const uint32_t ucd_%s_flat[%d] =" % (prefix, len(table["flat"])))
        header.append("    {")
        flat_lines = []
        for i in range(0, len(table["flat"]), 8):
            chunk = table["flat"][i:i + 8]
            flat_lines.append("        " + ", ".join("0x%04X" % c for c in chunk) + ",")
        header.append("\n".join(flat_lines))
        header.append("    };")
        header.append("")
        header.append("    static const uint16_t ucd_%s_start[%d] =" % (prefix, len(table["starts"])))
        header.append("    {")
        header.append(fmt_hex_list(table["starts"]))
        header.append("    };")
        header.append("")
        header.append("    static const uint16_t ucd_%s_count[%d] =" % (prefix, len(table["counts"])))
        header.append("    {")
        header.append(fmt_hex_list(table["counts"]))
        header.append("    };")
        header.append("")

    # SpecialCasing.txt full case mappings: per-codepoint candidate blocks over
    # a flat candidate array. ucd_special_casing(cp) gives the candidate-block
    # ordinal, or ucd_special_casing_unlisted for code points absent from the
    # file. Each block is a run of candidate mappings (one per direction, in
    # LOWER/TITLE/UPPER order) carrying the row's condition tags; an empty
    # mapped sequence means the code point is removed in that direction, and
    # empty conditions means the mapping is unconditional.
    header.append("    // SpecialCasing.txt full case mappings. ucd_special_casing(cp) gives the")
    header.append("    // candidate-block ordinal, or ucd_special_casing_unlisted for code points")
    header.append("    // absent from the file (their full case is their simple mapping or identity).")
    header.append("    // Each block is a run of candidate mappings, one per direction in")
    header.append("    // LOWER/TITLE/UPPER order, each carrying the row's condition tags (BCP 47")
    header.append("    // language tags and casing contexts); an empty mapped sequence means the")
    header.append("    // code point is removed in that direction, empty conditions means the")
    header.append("    // mapping is unconditional.")
    header.append("    constexpr uint16_t ucd_special_casing_unlisted = %d;" % SPCL_UNLISTED)
    header.append("")
    header.append("    static const uint16_t ucd_spcl_block_start[%d] =" % len(spcl["block_start"]))
    header.append("    {")
    header.append(fmt_hex_list(spcl["block_start"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint16_t ucd_spcl_block_count[%d] =" % len(spcl["block_count"]))
    header.append("    {")
    header.append(fmt_hex_list(spcl["block_count"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_spcl_seq_flat[%d] =" % len(spcl["seq_flat"]))
    header.append("    {")
    seq_flat_lines = []
    for i in range(0, len(spcl["seq_flat"]), 8):
        chunk = spcl["seq_flat"][i:i + 8]
        seq_flat_lines.append("        " + ", ".join("0x%04X" % c for c in chunk) + ",")
    header.append("\n".join(seq_flat_lines))
    header.append("    };")
    header.append("")
    header.append("    static const std::string_view ucd_spcl_cond_flat[%d] =" % len(spcl["cond_flat"]))
    header.append("    {")
    cond_lines = []
    for i in range(0, len(spcl["cond_flat"]), 6):
        chunk = spcl["cond_flat"][i:i + 6]
        cond_lines.append("        " + ", ".join(c_string(t) for t in chunk) + ",")
    header.append("\n".join(cond_lines))
    header.append("    };")
    header.append("")
    header.append("    // Candidate mappings: direction + mapped sequence + condition tags, with")
    header.append("    // pre-built spans over the flat arrays above. ucd_spcl_cand is indexed by")
    header.append("    // the candidate range of a code point's block.")
    header.append("    static const special_casing_mapping_t ucd_spcl_cand[%d] =" % len(spcl["cand_dir"]))
    header.append("    {")
    dir_names = ("LOWER", "TITLE", "UPPER")
    cand_lines = []
    for i in range(len(spcl["cand_dir"])):
        cs, cc = spcl["cand_cond_start"][i], spcl["cand_cond_count"][i]
        ss, sc = spcl["cand_seq_start"][i], spcl["cand_seq_count"][i]
        mapped = ("std::span<const codepoint_t>(&ucd_spcl_seq_flat[%d], %d)" % (ss, sc)) if sc else "std::span<const codepoint_t>()"
        conds = ("std::span<const std::string_view>(&ucd_spcl_cond_flat[%d], %d)" % (cs, cc)) if cc else "std::span<const std::string_view>()"
        cand_lines.append("        { case_direction_t::%s, %s, %s }," % (dir_names[spcl["cand_dir"][i]], mapped, conds))
    header.append("\n".join(cand_lines))
    header.append("    };")
    header.append("")

    # StandardizedVariants.txt standardised variation sequences: a sorted
    # (base, selector) key array for binary search, a flat shaping-environment
    # ordinal array, and pre-built appearance rows. ucd_sv_rows[i] corresponds
    # to ucd_sv_keys[i].
    header.append("    // StandardizedVariants.txt standardised variation sequences. Each row is a")
    header.append("    // two-codepoint sequence (base + variation selector) whose appearance is")
    header.append("    // standardised. ucd_sv_keys holds the (base << 32) | selector keys sorted")
    header.append("    // ascending for binary search; ucd_sv_rows[i] is the pre-built appearance")
    header.append("    // row for ucd_sv_keys[i]: the description plus the shaping environments in")
    header.append("    // which the appearance differs (an empty environments span means the file")
    header.append("    // records no environment restriction).")
    header.append("")
    header.append("    static const uint64_t ucd_sv_keys[%d] =" % len(sv["keys"]))
    header.append("    {")
    key_lines = []
    for i in range(0, len(sv["keys"]), 4):
        chunk = sv["keys"][i:i + 4]
        key_lines.append("        " + ", ".join("0x%016Xull" % k for k in chunk) + ",")
    header.append("\n".join(key_lines))
    header.append("    };")
    header.append("")
    header.append("    static const shaping_environment_t ucd_sv_env_flat[%d] =" % len(sv["env_flat"]))
    header.append("    {")
    sv_env_names = ("ISOLATE", "INITIAL", "MEDIAL", "FINAL")
    env_lines = []
    for i in range(0, len(sv["env_flat"]), 8):
        chunk = sv["env_flat"][i:i + 8]
        env_lines.append("        " + ", ".join("shaping_environment_t::" + sv_env_names[e] for e in chunk) + ",")
    header.append("\n".join(env_lines))
    header.append("    };")
    header.append("")
    header.append("    static const standardized_variant_t ucd_sv_rows[%d] =" % len(sv["keys"]))
    header.append("    {")
    row_lines = []
    for i in range(len(sv["keys"])):
        es, ec = sv["env_start"][i], sv["env_count"][i]
        envs = ("std::span<const shaping_environment_t>(&ucd_sv_env_flat[%d], %d)" % (es, ec)) if ec else "std::span<const shaping_environment_t>()"
        row_lines.append("        { %s, %s }," % (c_string(sv["desc"][i]), envs))
    header.append("\n".join(row_lines))
    header.append("    };")
    header.append("")

    # DUCET collation weights (allkeys.txt): a deduplicated flat CE array plus
    # sparse sorted per-codepoint keys with CE-list ordinals, a separate
    # contraction table for multi-codepoint entries, and the implicit-weights
    # lines carrying the siniform-ideographic lead units (UTS #10 10.1.3).
    header.append("    // DUCET collation weights (allkeys.txt, UCA %s). ucd_coll_ce_flat holds the" % coll["version"])
    header.append("    // deduplicated collation-element lists (each element is a primary/secondary/tertiary")
    header.append("    // triple); ucd_coll_ce_start/ucd_coll_ce_count give each list's offset and length.")
    header.append("    // ucd_coll_keys is the ascending list of single-codepoint entries and")
    header.append("    // ucd_coll_ce_ord[i] is the CE-list ordinal for ucd_coll_keys[i]; a codepoint absent")
    header.append("    // from ucd_coll_keys is not in the DUCET (the driver derives its weights).")
    header.append("    static const collation_weight_t ucd_coll_ce_flat[%d] =" % len(coll["ce_flat"]))
    header.append("    {")
    ce_lines = []
    for i in range(0, len(coll["ce_flat"]), 4):
        chunk = coll["ce_flat"][i:i + 4]
        ce_lines.append("        " + ", ".join("{0x%04X, 0x%04X, 0x%04X}" % ce for ce in chunk) + ",")
    header.append("\n".join(ce_lines))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_coll_ce_start[%d] =" % len(coll["ce_start"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["ce_start"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_coll_ce_count[%d] =" % len(coll["ce_count"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["ce_count"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_coll_keys[%d] =" % len(coll["keys"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["keys"], fmt="0x%04X"))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_coll_ce_ord[%d] =" % len(coll["ce_ord"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["ce_ord"]))
    header.append("    };")
    header.append("")
    header.append("    // DUCET contractions (multi-codepoint charLists, UTS #10 6.1): ucd_ctt_keys_flat")
    header.append("    // concatenates the code-point sequences, sorted ascending; ucd_ctt_start/ucd_ctt_len")
    header.append("    // give each sequence's offset and length, and ucd_ctt_ord[i] is its CE-list ordinal")
    header.append("    // into ucd_coll_ce_flat. The longest sequence is %d codepoints." % coll["ctt_max_len"])
    header.append("    constexpr unsigned int ucd_ctt_max_len = %d;" % coll["ctt_max_len"])
    header.append("")
    header.append("    static const uint32_t ucd_ctt_keys_flat[%d] =" % len(coll["ctt_keys_flat"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["ctt_keys_flat"], fmt="0x%04X"))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_ctt_start[%d] =" % len(coll["ctt_start"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["ctt_start"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_ctt_len[%d] =" % len(coll["ctt_len"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["ctt_len"]))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_ctt_ord[%d] =" % len(coll["ctt_ord"]))
    header.append("    {")
    header.append(fmt_hex_list(coll["ctt_ord"]))
    header.append("    };")
    header.append("")
    header.append("    // Implicit-weight ranges (allkeys.txt @implicitweights, UTS #10 10.1.3): each row is")
    header.append("    // [ucd_iw_start[i], ucd_iw_end[i]] with lead unit ucd_iw_lead[i]. A codepoint in a")
    header.append("    // range that the DUCET does not list derives its weights from these (the driver")
    header.append("    // combines the lead unit with the Table 16 secondary-weight formula).")
    header.append("    static const uint32_t ucd_iw_start[%d] =" % len(coll["implicit"]))
    header.append("    {")
    header.append(fmt_hex_list([r[0] for r in coll["implicit"]], fmt="0x%04X"))
    header.append("    };")
    header.append("")
    header.append("    static const uint32_t ucd_iw_end[%d] =" % len(coll["implicit"]))
    header.append("    {")
    header.append(fmt_hex_list([r[1] for r in coll["implicit"]], fmt="0x%04X"))
    header.append("    };")
    header.append("")
    header.append("    static const uint16_t ucd_iw_lead[%d] =" % len(coll["implicit"]))
    header.append("    {")
    header.append(fmt_hex_list([r[2] for r in coll["implicit"]], fmt="0x%04X"))
    header.append("    };")
    header.append("")

    if name_table_bodies:
        header.append("    // Phase 2 enumerated-property value names, indexed by the property ordinal.")
        for enum, acc, values in name_table_bodies:
            header.append("    static const char* ucd_%s_names[%d] =" % (acc, len(values)))
            header.append("    {")
            name_lines = []
            for i in range(0, len(values), 6):
                chunk = values[i:i + 6]
                name_lines.append("        " + ", ".join(c_string(v) for v in chunk) + ",")
            header.append("\n".join(name_lines))
            header.append("    };")
            header.append("")
        # Per-enumerated-property value counts, derived from the name tables
        # above (never hand-copied): one entry per enumerated property, indexed
        # by the property's enum ordinal. The enumerated entries are the leading
        # entries of unicode_property_t (BIDI_CLASS..EAST_ASIAN_WIDTH); binary
        # properties have no name table and are not represented here.
        counts = [len(values) for enum, acc, values in name_table_bodies]
        header.append("    // Phase 2 enumerated-property value counts, indexed by the property's enum")
        header.append("    // ordinal: entry i is the number of value names in the ucd_<accessor>_names")
        header.append("    // table of the i-th enumerated entry of unicode_property_t (the leading")
        header.append("    // entries, BIDI_CLASS..EAST_ASIAN_WIDTH). Derived from the name tables above;")
        header.append("    // binary properties have no name table and are absent from this table.")
        header.append("    static const uint32_t ucd_enum_value_count[%d] =" % len(counts))
        header.append("    {")
        count_lines = []
        for i in range(0, len(counts), 10):
            chunk = counts[i:i + 10]
            count_lines.append("        " + ", ".join("%d" % c for c in chunk) + ",")
        header.append("\n".join(count_lines))
        header.append("    };")
        header.append("")
    header.append("    // Generic property query: dispatch a unicode_property_t to its packed accessor.")
    header.append("    static uint32_t ucd_property(codepoint_t cp, unicode_property_t prop)")
    header.append("    {")
    header.append("        switch (prop)")
    header.append("        {")
    header.append(dispatch_body)
    header.append("            default: return 0;")
    header.append("        }")
    header.append("    }")
    header.append("")
    header.append("    // Resolve an enumerated property ordinal to its value name; binary")
    header.append("    // properties and out-of-range ordinals return nullptr.")
    header.append("    static const char* ucd_property_value_name(unicode_property_t prop, uint32_t value)")
    header.append("    {")
    header.append("        switch (prop)")
    header.append("        {")
    header.append(name_dispatch_body)
    header.append("            default: return nullptr;")
    header.append("        }")
    header.append("    }")
    header.append("")
    header.append("}}//qor::unicode")
    header.append("")
    header.append("#endif//QOR_PP_H_TEXT_UNICODE_UCDTABLES_GEN")
    header.append("")

    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(header))

    # Report.
    print("UCD version: %s" % version)
    print("script enum entries: %d" % len(names))
    print("dm1_p0=%d dm1_p2=%d dm2_u32=%d dm2_u64=%d" % (
        len(decomp["dm1_p0"]), len(decomp["dm1_p2"]),
        len(decomp["dm2_u32"]), len(decomp["dm2_u64"]))
    )
    enum_count = sum(1 for p in phase2.values() if p["kind"] == "enum")
    bin_count = sum(1 for p in phase2.values() if p["kind"] == "binary")
    print("phase 2 properties: %d enumerated + %d binary = %d" % (enum_count, bin_count, len(phase2)))
    print("script_extensions: %d sets, %d entries" % (len(scx["starts"]), len(scx["flat"])))
    print("numeric_value: %d entries" % len(nv["keys"]))
    print("compatibility_decomposition: %d entries, max length %d" % (compat_decomp["count"], compat_decomp["max_len"]))
    print("nfkc_case_fold: %d folds, %d code points, max length %d" % (len(cf["starts"]), len(cf["flat"]), cf["max_len"]))
    print("nfkc_simple_case_fold: %d folds, %d code points, max length %d" % (len(scf["starts"]), len(scf["flat"]), scf["max_len"]))
    print("case_folding: common=%d full=%d simple=%d turkic=%d folds, max length %d" % (
        len(cf_status["common"]["starts"]), len(cf_status["full"]["starts"]),
        len(cf_status["simple"]["starts"]), len(cf_status["turkic"]["starts"]),
        max(cf_status[k]["max_len"] for k in ("common", "full", "simple", "turkic"))))
    print("simple_case: %d upper, %d lower, %d title mappings" % (
        sum(1 for v in simple_upper if v != CASE_UNMAPPED),
        sum(1 for v in simple_lower if v != CASE_UNMAPPED),
        sum(1 for v in simple_title if v != CASE_UNMAPPED)))
    print("special_casing: %d rows (%d unconditional + %d conditional), %d candidates, %d sequences, %d condition tags, max length %d" % (
        spcl["n_rows"], spcl["n_uncond"], spcl["n_cond"],
        len(spcl["cand_dir"]), spcl["n_seqs"],
        len(spcl["cond_flat"]), spcl["max_len"]))
    print("standardized_variants: %d sequences (%d with shaping environments, %d environment tokens)" % (
        sv["n_rows"], sv["n_with_envs"], sv["n_env_tokens"]))
    print("collation: UCA %s, %d listed codepoints, %d contractions (max length %d), %d distinct CE lists, %d CEs, %d implicitweights lines, %d variable CEs, %d fourth weights" % (
        coll["version"], coll["n_single"], coll["n_contraction"], coll["ctt_max_len"],
        len(coll["ce_start"]), len(coll["ce_flat"]), coll["n_implicit"],
        coll["n_variable"], coll["n_fourth"]))
    for start, end, lead in coll["implicit"]:
        print("  implicitweights %04X..%04X lead %04X" % (start, end, lead))
    for enum in prop_enum:
        p = phase2[enum]
        if p["kind"] == "enum":
            print("  %-26s %-5s %3d values" % (enum, p["accessor"], len(p["values"])))
    if missing_scripts:
        print("WARNING: UCD Script values missing from the script enum (add them to scripts.h, then regenerate):")
        for name, count in sorted(missing_scripts.items()):
            print("  %s (%d code points)" % (name, count))
    print("wrote %s" % out_path)
    return 0 if not missing_scripts else 2


def main():
    ap = argparse.ArgumentParser(description="Generate QOR Unicode property tables from the raw UCD.")
    ap.add_argument("--ucd-dir", required=True, help="directory holding the raw UCD .txt files")
    ap.add_argument("--scripts-h", required=True, help="hand-written script enum header (scripts.h)")
    ap.add_argument("--property-h", help="hand-written property enum header (unicodeproperty.h)")
    ap.add_argument("--out", help="generated C++ header to write")
    ap.add_argument("--print-enum", action="store_true",
                    help="print the unicode_property_t enum body and exit (no --out required)")
    args = ap.parse_args()

    if args.print_enum:
        props = phase2_properties(args.ucd_dir)
        # Enumerated first (declaration order), then binary sorted by enum name.
        enum_order = [e[0] for e in PHASE2_ENUMERATED]
        binary_order = sorted(e for e, p in props.items() if p["kind"] == "binary")
        print(emit_property_enum(enum_order + binary_order))
        return 0

    if not args.property_h or not args.out:
        ap.error("--property-h and --out are required unless --print-enum is used")
    return generate(args.ucd_dir, args.scripts_h, args.property_h, args.out)


if __name__ == "__main__":
    sys.exit(main())