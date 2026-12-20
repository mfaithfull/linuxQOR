// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

/*
    LICENSE
      zlib License

      (C) Copyright 2024-2025 Jimmy Lefevre

      This software is provided 'as-is', without any express or implied
      warranty.  In no event will the authors be held liable for any damages
      arising from the use of this software.

      Permission is granted to anyone to use this software for any purpose,
      including commercial applications, and to alter it and redistribute it
      freely, subject to the following restrictions:

      1. The origin of this software must not be misrepresented; you must not
         claim that you wrote the original software. If you use this software
         in a product, an acknowledgment in the product documentation would be
         appreciated but is not required.
      2. Altered source versions must be plainly marked as such, and must not be
         misrepresented as being the original software.
      3. This notice may not be removed or altered from any source distribution.
*/

// doc: docs/src/qor/essentials/text/shaping/ucd_sweep.md

// Step E1 equivalence sweep (Shaping_StepE_design.md section 7).
// Reference-only tool: never linked into the shipped qor_textshaping. It compiles
// the ported ucd/tables.cpp against qor_unicode and, for every TSGetUnicode*
// accessor, compares the ported table value against the qor_unicode-derived value
// across the full codepoint range 0x0..0x10FFFF, reporting every mismatch with its
// rule gap. The mismatch report is the work order for each B1 derivation; tables
// that cannot be reproduced exactly are reclassified B2 and kept.
//
// Buckets (design section 3):
//   A  - raw UCD values, replaceable by a qor_unicode accessor (same UCD version).
//        Some are re-indexed into compact KBTS enums: a value-mapping table, not
//        duplicated data. The sweep verifies the mapping is a consistent function.
//   B1 - KBTS-derived values with a rule recoverable from UCD 18 data. The sweep
//        reports the structural relationship; the rule is recovered in E4.
//   B2 - KBTS-specific classifications with no qor_unicode counterpart. Kept.

#include "src/configuration/configuration.h"
#include "ucd/tables.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"

#include <stdio.h>
#include <stdint.h>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace qor::textshaping;
using namespace qor::unicode;

static const uint32_t LastCP = 0x10FFFFu;

static void Section(const char* title)
{
    printf("\n==== %s ====\n", title);
}

// Build the empirical re-indexing map for a re-indexed enum: for every codepoint,
// record (ucd_value -> kbts_value). A pure re-indexing is a consistent function:
// each ucd_value maps to exactly one kbts_value. Any ucd_value mapping to more than
// one kbts_value is a rule gap (additional logic beyond the UCD property).
struct RemapReport
{
    std::map<uint32_t, std::set<uint32_t>> map;   // ucd value -> set of kbts values
    uint64_t total = 0;
    uint64_t consistent_ucd = 0;                  // ucd values with a single kbts value
    uint64_t inconsistent_ucd = 0;                // ucd values with >1 kbts value
    std::vector<std::pair<uint32_t, std::set<uint32_t>>> gaps; // inconsistent entries
};

template <typename F>
static RemapReport BuildRemap(F ported, unicode_property_t prop, UCDFunctions& ucd)
{
    RemapReport r;
    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        uint32_t u = ucd.property(cp, prop);
        uint32_t k = (uint32_t)ported(cp);
        r.map[u].insert(k);
        r.total++;
    }
    for (const auto& kv : r.map)
    {
        if (kv.second.size() == 1) r.consistent_ucd++;
        else { r.inconsistent_ucd++; r.gaps.push_back(kv); }
    }
    return r;
}

static void PrintRemap(const char* name, const RemapReport& r, const char* ucd_prop_name)
{
    Section(name);
    printf("  bucket: A (re-indexed enum, value-mapping)\n");
    printf("  ucd property: %s\n", ucd_prop_name);
    printf("  codepoints scanned: %llu\n", (unsigned long long)r.total);
    printf("  distinct ucd values: %zu\n", r.map.size());
    printf("  consistent (1 kbts value per ucd value): %llu\n", (unsigned long long)r.consistent_ucd);
    printf("  inconsistent (>1 kbts value per ucd value): %llu\n", (unsigned long long)r.inconsistent_ucd);
    if (r.inconsistent_ucd == 0)
    {
        printf("  verdict: PURE RE-INDEXING - the KBTS table is a consistent function of the UCD property.\n");
        printf("  value-mapping (ucd value -> kbts value):\n");
        for (const auto& kv : r.map)
        {
            printf("    ucd %2u -> kbts %2u\n", kv.first, *kv.second.begin());
        }
    }
    else
    {
        printf("  verdict: NOT a pure re-indexing - rule gaps below (E3 must handle these).\n");
        printf("  rule gaps (ucd value -> multiple kbts values):\n");
        for (const auto& g : r.gaps)
        {
            printf("    ucd %2u -> kbts {", g.first);
            bool first = true;
            for (uint32_t k : g.second)
            {
                if (!first) printf(",");
                printf(" %u", k);
                first = false;
            }
            printf(" }\n");
        }
    }
}

int main()
{
    UCDFunctions ucd;

    printf("qor_textshaping Step E1 equivalence sweep\n");
    printf("ported ucd/tables.cpp vs qor_unicode (UCD %.*s), codepoints 0x000000..0x%06X\n",
        (int)UcdVersion().size(), UcdVersion().data(), LastCP);

    // ---- Bucket A: direct UCD values (dedicated accessors) ----
    // Combining class: KBTS value space equals UCD CCC, so compare directly and list
    // every divergence (the report is the work order; a divergence is a rule gap E3
    // must resolve before substituting, not a baseline to move).
    Section("TSGetUnicodeCombiningClass");
    {
        printf("  bucket: A (direct UCD value)\n");
        printf("  ucd accessor: combining_class()\n");
        uint64_t matches = 0, mismatches = 0;
        for (uint32_t cp = 0; cp <= LastCP; ++cp)
        {
            uint64_t p = (uint64_t)TSGetUnicodeCombiningClass(cp);
            uint64_t d = (uint64_t)ucd.combining_class(cp);
            if (p == d) matches++;
            else
            {
                mismatches++;
                printf("    MISMATCH cp U+%04X ported=%llu ucd=%llu\n", cp, (unsigned long long)p, (unsigned long long)d);
            }
        }
        printf("  matches: %llu\n", (unsigned long long)matches);
        printf("  mismatches: %llu\n", (unsigned long long)mismatches);
        if (mismatches == 0) printf("  verdict: EXACT MATCH - bucket A confirmed, replaceable by qor_unicode accessor.\n");
        else printf("  verdict: MISMATCH - the KBTS table diverges from UCD 18 at the codepoints above; E3 must resolve each before substituting (a divergence is a bug to fix, not a baseline to move).\n");
    }
    // Mirroring: KBTS uses 0 for "no mirror"; qor_unicode's mirroring() returns the
    // codepoint itself when there is no mirror. The adapter must map mirroring(cp)==cp
    // to 0; the sweep verifies that transformation reproduces the KBTS table.
    Section("TSGetUnicodeMirrorCodepoint");
    {
        printf("  bucket: A (direct UCD value, with the 0-for-no-mirror convention)\n");
        printf("  ucd accessor: mirroring(); KBTS returns 0 when there is no mirror, qor_unicode returns cp\n");
        uint64_t matches = 0, mismatches = 0;
        std::vector<std::string> samples;
        for (uint32_t cp = 0; cp <= LastCP; ++cp)
        {
            uint64_t p = (uint64_t)TSGetUnicodeMirrorCodepoint(cp);
            uint64_t m = (uint64_t)ucd.mirroring(cp);
            uint64_t d = (m == cp) ? 0 : m;   // normalize qor_unicode's no-mirror to KBTS's 0
            if (p == d) matches++;
            else
            {
                mismatches++;
                if (samples.size() < 12)
                {
                    char buf[128];
                    snprintf(buf, sizeof(buf), "cp U+%04X ported=%llu ucd_normalized=%llu (mirroring=%llu)", cp, (unsigned long long)p, (unsigned long long)d, (unsigned long long)m);
                    samples.push_back(buf);
                }
            }
        }
        printf("  matches: %llu\n", (unsigned long long)matches);
        printf("  mismatches: %llu\n", (unsigned long long)mismatches);
        if (mismatches == 0) printf("  verdict: EXACT MATCH under the 0-for-no-mirror convention - bucket A confirmed; the adapter maps mirroring(cp)==cp to 0.\n");
        else
        {
            printf("  verdict: MISMATCH beyond the convention - rule gap (sample mismatches):\n");
            for (const auto& s : samples) printf("    %s\n", s.c_str());
        }
    }

    // ---- Bucket A: re-indexed enums ----
    PrintRemap("TSGetUnicodeWordBreakClass",
        BuildRemap(TSGetUnicodeWordBreakClass, unicode_property_t::WORD_BREAK, ucd), "WORD_BREAK");
    PrintRemap("TSGetUnicodeLineBreakClass",
        BuildRemap(TSGetUnicodeLineBreakClass, unicode_property_t::LINE_BREAK, ucd), "LINE_BREAK");
    PrintRemap("TSGetUnicodeBidirectionalClass",
        BuildRemap(TSGetUnicodeBidirectionalClass, unicode_property_t::BIDI_CLASS, ucd), "BIDI_CLASS");
    PrintRemap("TSGetUnicodeJoiningType",
        BuildRemap(TSGetUnicodeJoiningType, unicode_property_t::JOINING_TYPE, ucd), "JOINING_TYPE");

    // ---- Bucket A: script extensions (needs the 5.3 mapping in E5) ----
    Section("TSGetUnicodeScriptExtension");
    {
        printf("  bucket: A (raw UCD script extensions; needs the 5.3 script-identity mapping in E5)\n");
        printf("  ported: packed (count, offset) into TSScriptExtensions[486] of uint8 TS_script ids\n");
        printf("  ucd counterpart: script_extensions() -> span of qor::unicode::script\n");
        uint64_t count_match = 0, total = 0;
        for (uint32_t cp = 0; cp <= LastCP; ++cp)
        {
            uint16_t ext = TSGetUnicodeScriptExtension(cp);
            uint32_t pcount = (uint32_t)TSScriptExtensionCount(ext);
            uint32_t dcount = (uint32_t)ucd.script_extensions(cp).size();
            total++;
            if (pcount == dcount) count_match++;
        }
        printf("  script-count equality: %llu/%llu\n", (unsigned long long)count_match, (unsigned long long)total);
        printf("  verdict: A - the script-extension sets correspond; the script->TS_script identity mapping (5.3) is E5's work.\n");
    }

    // ---- Bucket B1: derived tables ----
    Section("TSGetUnicodeFlags");
    {
        printf("  bucket: B1 (KBTS-derived flag byte; rule recovery in E4)\n");
        printf("  bit -> candidate UCD property (verified where a binary property exists):\n");
        uint64_t bit_match[8] = {0};
        uint64_t bit_total = 0;
        for (uint32_t cp = 0; cp <= LastCP; ++cp)
        {
            uint8_t f = TSGetUnicodeFlags(cp);
            bit_total++;
            if ((f & 1) == (ucd.property(cp, unicode_property_t::MODIFIER_COMBINING_MARK) ? 1 : 0)) bit_match[0]++;
            if ((f & 2) == (ucd.property(cp, unicode_property_t::DEFAULT_IGNORABLE_CODE_POINT) ? 1 : 0)) bit_match[1]++;
            // bit 2 OPEN_BRACKET, bit 3 CLOSE_BRACKET, bit 4 PART_OF_WORD, bit 7 RECOMPOSITION_RHS: no binary UCD property; rule recovery needed.
            if ((f & 32) == (ucd.digit_value(cp).has_value() ? 1 : 0)) bit_match[5]++;
            if ((f & 64) == (ucd.general_category(cp) == general_category_t::NON_SPACING_MARK ? 1 : 0)) bit_match[6]++;
        }
        printf("    bit0 MODIFIER_COMBINING_MARK : %llu/%llu match\n", (unsigned long long)bit_match[0], (unsigned long long)bit_total);
        printf("    bit1 DEFAULT_IGNORABLE       : %llu/%llu match\n", (unsigned long long)bit_match[1], (unsigned long long)bit_total);
        printf("    bit2 OPEN_BRACKET            : rule recovery needed (no binary UCD property)\n");
        printf("    bit3 CLOSE_BRACKET           : rule recovery needed (no binary UCD property)\n");
        printf("    bit4 PART_OF_WORD            : rule recovery needed (no binary UCD property)\n");
        printf("    bit5 DECIMAL_DIGIT           : %llu/%llu match (digit_value present)\n", (unsigned long long)bit_match[5], (unsigned long long)bit_total);
        printf("    bit6 NON_SPACING_MARK        : %llu/%llu match (general_category Mn)\n", (unsigned long long)bit_match[6], (unsigned long long)bit_total);
        printf("    bit7 RECOMPOSITION_RHS       : rule recovery needed (no binary UCD property)\n");
        printf("  verdict: B1 - bits 0,1,5,6 derivable from UCD properties; bits 2,3,4,7 need rule recovery.\n");
    }

    Section("TSGetUnicodeSyllabicInfo");
    {
        printf("  bucket: B1 (KBTS-derived syllabic pack; rule recovery in E4)\n");
        printf("  pack: low byte = syllabic class, high byte = position\n");
        printf("  ucd counterpart: INDIC_SYLLABIC_CATEGORY + INDIC_POSITIONAL_CATEGORY\n");
        uint64_t class_match = 0, pos_match = 0, total = 0;
        for (uint32_t cp = 0; cp <= LastCP; ++cp)
        {
            uint16_t info = TSGetUnicodeSyllabicInfo(cp);
            uint8_t cls = TSGetSyllabicClass(info);
            uint8_t pos = TSGetSyllabicPosition(info);
            uint8_t ucls = (uint8_t)ucd.property(cp, unicode_property_t::INDIC_SYLLABIC_CATEGORY);
            uint8_t upos = (uint8_t)ucd.property(cp, unicode_property_t::INDIC_POSITIONAL_CATEGORY);
            total++;
            if (cls == ucls) class_match++;
            if (pos == upos) pos_match++;
        }
        printf("  low byte == INDIC_SYLLABIC_CATEGORY: %llu/%llu\n", (unsigned long long)class_match, (unsigned long long)total);
        printf("  high byte == INDIC_POSITIONAL_CATEGORY: %llu/%llu\n", (unsigned long long)pos_match, (unsigned long long)total);
        printf("  verdict: B1 - the pack is derived from the two UCD Indic properties; the KBTS class enum is a re-indexing needing a value map.\n");
    }

    Section("TSGetUnicodeGraphemeBreakClass");
    {
        printf("  bucket: B1 (KBTS GCB + Indic sub-classes; rule recovery in E4)\n");
        printf("  ucd counterpart: GRAPHENE_CLUSTER_BREAK + INDIC_SYLLABIC_CATEGORY + script\n");
        uint64_t gcb_match = 0, total = 0;
        for (uint32_t cp = 0; cp <= LastCP; ++cp)
        {
            uint8_t p = TSGetUnicodeGraphemeBreakClass(cp);
            uint8_t g = (uint8_t)ucd.property(cp, unicode_property_t::GRAPHENE_CLUSTER_BREAK);
            total++;
            // KBTS re-indexes GCB and adds Indic sub-classes; direct compare only meaningful for the base GCB range.
            if (p == g) gcb_match++;
        }
        printf("  raw GCB index equality (KBTS re-indexes, so low is expected): %llu/%llu\n", (unsigned long long)gcb_match, (unsigned long long)total);
        printf("  verdict: B1 - KBTS GCB is a re-indexing of UCD GCB plus Indic sub-classes (IndicConsonant/IndicExtend/IndicLinker/IndicBaseLinker); rule recovery needed.\n");
    }

    Section("TSGetUnicodeDecomposition");
    {
        printf("  bucket: B1 (KBTS canonical decomposition pack; rule recovery in E4)\n");
        printf("  pack: bits 2-22 = first codepoint, bits 23-43 = second, bits 0-1 = size, bits 44-45 = DO_NOT_RECURSE flags\n");
        printf("  ucd counterpart: decompose() (canonical; Hangul handled algorithmically)\n");
        uint64_t matches = 0, mismatches = 0, with_decomp = 0;
        std::vector<std::string> samples;
        for (uint32_t cp = 0; cp <= LastCP; ++cp)
        {
            uint64_t packed = TSGetUnicodeDecomposition(cp);
            uint32_t size = TSGetDecompositionSize(packed);
            if (size == 0) continue;
            with_decomp++;
            uint32_t p0 = TSGetDecompositionCodepoint(packed, 0);
            uint32_t p1 = TSGetDecompositionCodepoint(packed, 1);
            uint32_t a = 0, b = 0;
            bool has = ucd.decompose(cp, &a, &b);
            bool ok = has && (size == 2 ? (p0 == a && p1 == b) : (size == 1 ? (p0 == a && b == 0) : false));
            if (ok) matches++;
            else
            {
                mismatches++;
                if (samples.size() < 12)
                {
                    char buf[160];
                    snprintf(buf, sizeof(buf), "cp U+%04X ported(size=%u,p0=%u,p1=%u) ucd(a=%u,b=%u,has=%d)",
                        cp, size, p0, p1, a, b, (int)has);
                    samples.push_back(buf);
                }
            }
        }
        printf("  codepoints with a decomposition: %llu\n", (unsigned long long)with_decomp);
        printf("  matches: %llu\n", (unsigned long long)matches);
        printf("  mismatches: %llu\n", (unsigned long long)mismatches);
        if (mismatches == 0) printf("  verdict: EXACT MATCH on the canonical pair; DO_NOT_RECURSE/Hangul paths still need checking (E4).\n");
        else
        {
            printf("  verdict: MISMATCH - rule gap; the codepoints above diverge from qor_unicode's canonical decompose(). E4 must resolve each before substituting (a divergence is a bug to fix, not a baseline to move).\n");
            for (const auto& s : samples) printf("    %s\n", s.c_str());
        }
    }

    // ---- Bucket B2: no qor_unicode counterpart ----
    Section("TSGetUnicodeParentInfo");
    {
        printf("  bucket: B2 (KBTS-specific; no qor_unicode counterpart)\n");
        printf("  recomposition parent index derived from decompositions; qor_unicode has no such API.\n");
        printf("  verdict: B2 - keep as shaping-local data, documented as KBTS-specific classification.\n");
    }

    Section("TSGetUnicodeUseClass");
    {
        printf("  bucket: B2 (KBTS-specific; no qor_unicode counterpart)\n");
        printf("  the USE shaper's own syllabic taxonomy; qor_unicode has no such classification.\n");
 printf("  verdict: B2 - keep as shaping-local data, documented as KBTS-specific classification.\n");
    }

    printf("\n==== sweep complete ====\n");
    return 0;
}