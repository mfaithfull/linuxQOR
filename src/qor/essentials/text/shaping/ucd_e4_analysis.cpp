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

// doc: docs/src/qor/essentials/text/shaping/ucd_e4_analysis.md

// Step E4 recoverability analysis (Shaping_StepE_design.md sections 7 and 9).
// Reference-only companion to ucd_sweep.cpp: never linked into the shipped
// qor_textshaping. The sweep classified the four bucket-B1 tables (decomposition,
// flags, syllabic info, grapheme break class) as "rule recovery needed". This tool
// decides, per table, whether the KBTS table is an exact function of the data
// qor_unicode exposes, over the full codepoint range 0x0..0x10FFFF. A table that
// is not an exact function cannot be substituted; per the design it is reclassified
// B2 and kept as shaping-local data. The output is the E4 work order and the
// evidence recorded in the mirrored doc.
//
// Tests:
//   Decomposition      - KBTS pack vs qor_unicode decompose() (canonical), both
//                        directions, plus the DO_NOT_RECURSE flag usage (which
//                        decompose() does not expose at all).
//   Flags              - each derivable bit vs its candidate UCD property; the
//                        four rule-recovery bits have no binary UCD property.
//   SyllabicInfo       - is the (class, position) pack a consistent function of
//                        (INDIC_SYLLABIC_CATEGORY, INDIC_POSITIONAL_CATEGORY), and
//                        of that plus script?
//   GraphemeBreakClass - is the KBTS class a consistent function of
//                        (GRAPHENE_CLUSTER_BREAK, INDIC_SYLLABIC_CATEGORY), and of
//                        that plus script?

#include "src/configuration/configuration.h"
#include "ucd/tables.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"

#include <stdio.h>
#include <stdint.h>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using namespace qor::textshaping;
using namespace qor::unicode;

static const uint32_t LastCP = 0x10FFFFu;
static const uint32_t HangulSBase = 0xAC00u;
static const uint32_t HangulSCount = 11172u;

static void Section(const char* title)
{
    printf("\n==== %s ====\n", title);
}

static bool IsHangulSyllable(uint32_t cp)
{
    return cp >= HangulSBase && cp < HangulSBase + HangulSCount;
}

// general_category_t ordinals, matching generalcategory.h (as in ucd_gap_analysis).
static const char* const GcNames[] =
{
    "Cc", "Cf", "Cn", "Co", "Cs", "Ll", "Lm", "Lo", "Lt", "Lu",
    "Mc", "Me", "Mn", "Nd", "Nl", "No", "Pc", "Pd", "Pe", "Pf",
    "Pi", "Po", "Ps", "Sc", "Sk", "Sm", "So", "Zl", "Zp", "Zs",
};

static const char* GcName(uint32_t v)
{
    return v < (sizeof(GcNames) / sizeof(GcNames[0])) ? GcNames[v] : "?";
}

static void ScriptTag(uint32_t tag, char out[5])
{
    out[0] = (char)((tag >> 24) & 0xFF);
    out[1] = (char)((tag >> 16) & 0xFF);
    out[2] = (char)((tag >> 8) & 0xFF);
    out[3] = (char)(tag & 0xFF);
    out[4] = 0;
}

// ---- Decomposition ----------------------------------------------------------
static void AnalyzeDecomposition(UCDFunctions& ucd)
{
    Section("TSGetUnicodeDecomposition");
    printf("  bucket under test: B1 (canonical decomposition pack)\n");

    uint64_t withDecomp = 0, fwdMatch = 0, fwdMismatch = 0;
    uint64_t revMissing = 0;            // ucd has a canonical decomposition, KBTS size==0
    uint64_t dnr0 = 0, dnr1 = 0;        // KBTS packs carrying the DO_NOT_RECURSE flags
    std::vector<std::string> mismatchSamples;
    std::vector<std::string> revSamples;

    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        uint64_t packed = TSGetUnicodeDecomposition(cp);
        uint32_t size = TSGetDecompositionSize(packed);
        uint32_t p0 = TSGetDecompositionCodepoint(packed, 0);
        uint32_t p1 = TSGetDecompositionCodepoint(packed, 1);

        if (packed & QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE0) dnr0++;
        if (packed & QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE1) dnr1++;

        codepoint_t a = 0, b = 0;
        bool has = ucd.decompose(cp, &a, &b);

        if (size > 0)
        {
            withDecomp++;
            bool ok = has && (size == 2 ? (p0 == a && p1 == b) : (size == 1 ? (p0 == a && b == 0) : false));
            if (ok) fwdMatch++;
            else
            {
                fwdMismatch++;
                if (mismatchSamples.size() < 12)
                {
                    char buf[192];
                    snprintf(buf, sizeof(buf),
                        "cp U+%04X ported(size=%u,p0=U+%04X,p1=U+%04X,dnr0=%d,dnr1=%d) ucd(a=%s,b=%s,has=%d)",
                        cp, size, p0, p1,
                        (int)((packed & QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE0) ? 1 : 0),
                        (int)((packed & QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE1) ? 1 : 0),
                        std::to_string(a).c_str(), std::to_string(b).c_str(), (int)has);
                    mismatchSamples.push_back(buf);
                }
            }
        }
        else if (has && !IsHangulSyllable(cp))
        {
            // Hangul is algorithmic in qor_unicode and absent from KBTS's field-5
            // table, so it is excluded from the reverse direction.
            revMissing++;
            if (revSamples.size() < 12)
            {
                char buf[128];
                snprintf(buf, sizeof(buf), "cp U+%04X ucd(a=%u,b=%u) ported size=0", cp, a, b);
                revSamples.push_back(buf);
            }
        }
    }

    printf("  KBTS codepoints with a decomposition: %llu\n", (unsigned long long)withDecomp);
    printf("  forward (KBTS vs decompose()): matches=%llu mismatches=%llu\n",
        (unsigned long long)fwdMatch, (unsigned long long)fwdMismatch);
    printf("  reverse (decompose() true, KBTS size==0, Hangul excluded): %llu\n",
        (unsigned long long)revMissing);
    printf("  DO_NOT_RECURSE flag usage (not exposed by decompose()): bit44 set=%llu, bit45 set=%llu\n",
        (unsigned long long)dnr0, (unsigned long long)dnr1);
    if (fwdMismatch || revMissing || dnr0 || dnr1)
    {
        printf("  verdict: NOT exactly reproducible from qor_unicode decompose().\n");
        if (fwdMismatch) { printf("  forward mismatches (sample):\n"); for (const auto& s : mismatchSamples) printf("    %s\n", s.c_str()); }
        if (revMissing)  { printf("  reverse misses (sample):\n");        for (const auto& s : revSamples) printf("    %s\n", s.c_str()); }
        printf("  -> reclassify B2, keep table.\n");
    }
    else
    {
        printf("  verdict: EXACT MATCH on the canonical pair (excluding Hangul); substitutable.\n");
    }
}

// ---- Flags ------------------------------------------------------------------
struct BitSample { uint32_t cp; uint32_t kbtsBit; uint32_t cand; uint32_t gc; uint32_t script; };

static void AnalyzeFlags(UCDFunctions& ucd)
{
    Section("TSGetUnicodeFlags");
    printf("  bucket under test: B1 (KBTS-derived flag byte)\n");

    uint64_t total = 0;
    uint64_t match[8] = {0};
    std::vector<BitSample> samples[8];

    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        uint8_t f = TSGetUnicodeFlags(cp);
        total++;

        auto record = [&](int bit, uint32_t cand) {
            uint32_t kb = (f >> bit) & 1u;
            if (kb == cand) match[bit]++;
            else if (samples[bit].size() < 10)
            {
                BitSample s; s.cp = cp; s.kbtsBit = kb; s.cand = cand;
                s.gc = (uint32_t)ucd.general_category(cp);
                s.script = (uint32_t)ucd.script(cp);
                samples[bit].push_back(s);
            }
        };

        record(0, ucd.property(cp, unicode_property_t::MODIFIER_COMBINING_MARK) ? 1 : 0);
        record(1, ucd.property(cp, unicode_property_t::DEFAULT_IGNORABLE_CODE_POINT) ? 1 : 0);
        record(5, ucd.digit_value(cp).has_value() ? 1 : 0);
        record(6, ucd.general_category(cp) == general_category_t::NON_SPACING_MARK ? 1 : 0);
    }

    printf("  codepoints scanned: %llu\n", (unsigned long long)total);
    printf("  bit0 MODIFIER_COMBINING_MARK  vs property(MODIFIER_COMBINING_MARK): %llu/%llu match\n",
        (unsigned long long)match[0], (unsigned long long)total);
    printf("  bit1 DEFAULT_IGNORABLE        vs property(DEFAULT_IGNORABLE_CODE_POINT): %llu/%llu match\n",
        (unsigned long long)match[1], (unsigned long long)total);
    printf("  bit5 DECIMAL_DIGIT            vs digit_value present: %llu/%llu match\n",
        (unsigned long long)match[5], (unsigned long long)total);
    printf("  bit6 NON_SPACING_MARK         vs general_category==Mn: %llu/%llu match\n",
        (unsigned long long)match[6], (unsigned long long)total);
    printf("  bit2 OPEN_BRACKET / bit3 CLOSE_BRACKET / bit4 PART_OF_WORD / bit7 RECOMPOSITION_RHS:");
    printf(" no binary UCD property (rule recovery required)\n");

    bool anyMismatch = false;
    for (int bit : {0, 1, 5, 6})
    {
        if (match[bit] != total)
        {
            anyMismatch = true;
            printf("  bit%d mismatch samples (kbts vs candidate, gc, script):\n", bit);
            for (const auto& s : samples[bit])
            {
                char tag[5]; ScriptTag(s.script, tag);
                printf("    cp U+%04X kbts=%u cand=%u gc=%s script=%s\n", s.cp, s.kbtsBit, s.cand, GcName(s.gc), tag);
            }
        }
    }

    if (anyMismatch)
    {
        printf("  verdict: NOT exactly reproducible - even the candidate-derivable bits diverge from\n");
        printf("  UCD 18 properties, and four bits have no UCD property at all. -> reclassify B2, keep table.\n");
    }
    else
    {
        printf("  verdict: bits 0,1,5,6 exactly derivable; bits 2,3,4,7 still need a rule. Partial.\n");
    }
}

// ---- SyllabicInfo -----------------------------------------------------------
template <typename Key, typename Val>
static void ReportRemap(const char* title, const std::map<Key, std::set<Val>>& map, const char* keyName)
{
    size_t inconsistent = 0;
    size_t examples = 0;
    for (const auto& kv : map)
    {
        if (kv.second.size() > 1)
        {
            inconsistent++;
            if (examples < 8)
            {
                printf("    %s -> %zu distinct kbts values\n", keyName, kv.second.size());
                examples++;
            }
        }
    }
    printf("  %s: %zu distinct keys, %zu inconsistent (>1 kbts value per key)\n", title, map.size(), inconsistent);
}

static void AnalyzeSyllabicInfo(UCDFunctions& ucd)
{
    Section("TSGetUnicodeSyllabicInfo");
    printf("  bucket under test: B1 (syllabic class + position pack)\n");

    std::map<std::tuple<uint32_t, uint32_t>, std::set<uint32_t>> byProps;
    std::map<std::tuple<uint32_t, uint32_t, uint32_t>, std::set<uint32_t>> byPropsScript;
    uint64_t total = 0;

    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        uint16_t info = TSGetUnicodeSyllabicInfo(cp);
        uint32_t isc = ucd.property(cp, unicode_property_t::INDIC_SYLLABIC_CATEGORY);
        uint32_t ipc = ucd.property(cp, unicode_property_t::INDIC_POSITIONAL_CATEGORY);
        uint32_t sc = (uint32_t)ucd.script(cp);
        byProps[std::make_tuple(isc, ipc)].insert(info);
        byPropsScript[std::make_tuple(isc, ipc, sc)].insert(info);
        total++;
    }

    printf("  codepoints scanned: %llu\n", (unsigned long long)total);
    printf("  pack = (INDIC_SYLLABIC_CATEGORY, INDIC_POSITIONAL_CATEGORY) as key:\n");
    ReportRemap("key=(isc,ipc)", byProps, "(isc,ipc)");
    printf("  pack = (isc, ipc, script) as key:\n");
    ReportRemap("key=(isc,ipc,script)", byPropsScript, "(isc,ipc,script)");

    bool consistent = byPropsScript.size() > 0;
    for (const auto& kv : byPropsScript) if (kv.second.size() > 1) { consistent = false; break; }
    if (consistent)
    {
        printf("  verdict: the pack IS a consistent function of (isc, ipc, script) - derivable with a value map.\n");
    }
    else
    {
        printf("  verdict: NOT a consistent function - KBTS adds script-specific syllabic classes with no\n");
        printf("  UCD counterpart. -> reclassify B2, keep table.\n");
    }
}

// ---- GraphemeBreakClass -----------------------------------------------------
static void AnalyzeGraphemeBreakClass(UCDFunctions& ucd)
{
    Section("TSGetUnicodeGraphemeBreakClass");
    printf("  bucket under test: B1 (GCB re-indexing + Indic sub-classes)\n");

    std::map<std::tuple<uint32_t, uint32_t>, std::set<uint32_t>> byGcbIsc;
    std::map<std::tuple<uint32_t, uint32_t, uint32_t>, std::set<uint32_t>> byGcbIscScript;
    uint64_t total = 0;

    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        uint32_t cls = TSGetUnicodeGraphemeBreakClass(cp);
        uint32_t gcb = ucd.property(cp, unicode_property_t::GRAPHENE_CLUSTER_BREAK);
        uint32_t isc = ucd.property(cp, unicode_property_t::INDIC_SYLLABIC_CATEGORY);
        uint32_t sc = (uint32_t)ucd.script(cp);
        byGcbIsc[std::make_tuple(gcb, isc)].insert(cls);
        byGcbIscScript[std::make_tuple(gcb, isc, sc)].insert(cls);
        total++;
    }

    printf("  codepoints scanned: %llu\n", (unsigned long long)total);
    printf("  class = (GRAPHENE_CLUSTER_BREAK, INDIC_SYLLABIC_CATEGORY) as key:\n");
    ReportRemap("key=(gcb,isc)", byGcbIsc, "(gcb,isc)");
    printf("  class = (gcb, isc, script) as key:\n");
    ReportRemap("key=(gcb,isc,script)", byGcbIscScript, "(gcb,isc,script)");

    bool consistent = byGcbIscScript.size() > 0;
    for (const auto& kv : byGcbIscScript) if (kv.second.size() > 1) { consistent = false; break; }
    if (consistent)
    {
        printf("  verdict: the class IS a consistent function of (gcb, isc, script) - derivable with a value map.\n");
    }
    else
    {
        printf("  verdict: NOT a consistent function - KBTS adds Indic/ExtendedPictographic sub-classes that\n");
        printf("  qor_unicode does not expose (no Extended_Pictographic property). -> reclassify B2, keep table.\n");
    }
}

int main()
{
    UCDFunctions ucd;

    printf("qor_textshaping Step E4 recoverability analysis\n");
    printf("ported ucd/tables.cpp vs qor_unicode (UCD %.*s), codepoints 0x000000..0x%06X\n",
        (int)UcdVersion().size(), UcdVersion().data(), LastCP);

    AnalyzeDecomposition(ucd);
    AnalyzeFlags(ucd);
    AnalyzeSyllabicInfo(ucd);
    AnalyzeGraphemeBreakClass(ucd);

    printf("\n==== analysis complete ====\n");
    return 0;
}