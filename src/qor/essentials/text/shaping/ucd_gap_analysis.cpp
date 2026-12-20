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

// doc: docs/src/qor/essentials/text/shaping/ucd_gap_analysis.md

// Step E3 gap analysis (Shaping_StepE_design.md sections 3 and 7): a reference-only
// companion to ucd_sweep.cpp. The sweep reports rule gaps for the re-indexed bucket-A
// enums (a UCD value mapping to more than one KBTS value) but not which codepoints sit
// in each gap. This tool enumerates them: per gap bucket it prints the codepoint ranges
// per KBTS value, the unassigned (Cn) fraction, the general-category and script
// histograms, and the full UCD -> KBTS mapping including the consistent entries. The
// output is the E3 work order: per gap it decides whether the KBTS table is a rule
// recoverable from qor_unicode data (substitute) or KBTS-specific/stale data (keep and
// document). Reference-only: never linked into the shipped module; it compiles the
// ported table TU itself, like the sweep.

#include "src/configuration/configuration.h"
#include "ucd/tables.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"

#include <stdio.h>
#include <stdint.h>
#include <map>
#include <vector>

using namespace qor::textshaping;
using namespace qor::unicode;

static const uint32_t LastCP = 0x10FFFFu;

// KBTS enum spellings, indexed by the accessor's return value (definitions.h).
static const char* const KbtsWordBreakNames[] =
{
    "Onep", "Oep", "CR", "LF", "NL", "EX", "ZWJ", "RI", "FO", "KA", "HL",
    "ALnep", "ALeq", "SQ", "DQ", "MNL", "ML", "MN", "NM", "ENL", "WSS", "SOT",
};

static const char* const KbtsLineBreakNames[] =
{
    "Onea", "Oea", "Ope", "BK", "CR", "LF", "NL", "SP", "ZW", "WJ",
    "GLnea", "GLea", "CLnea", "CLea", "CPnea", "CPea", "EXnea", "EXea", "SY",
    "BAnea", "BAea", "OPnea", "OPea", "QU", "QUPi", "QUPf", "IS",
    "NSnea", "NSea", "B2", "CB", "HY", "HH", "INnea", "INea", "BB", "HL",
    "ALnea", "ALea", "NU", "PRnea", "PRea", "IDnea", "IDea", "IDpe",
    "EBnea", "EBea", "EM", "POnea", "POea", "JL", "JV", "JT", "H2", "H3",
    "AP", "AK", "DOTTED_CIRCLE", "AS", "VF", "VI", "RI", "ALpe",
    "COUNT", "CM", "ZWJ", "CJ", "SOT", "EOT",
};

static const char* const KbtsBidiNames[] =
{
    "NI", "BN", "L", "R", "NSM", "AL", "AN", "EN", "ES", "ET", "CS",
};

// general_category_t ordinals, matching generalcategory.h.
static const char* const GcNames[] =
{
    "Cc", "Cf", "Cn", "Co", "Cs", "Ll", "Lm", "Lo", "Lt", "Lu",
    "Mc", "Me", "Mn", "Nd", "Nl", "No", "Pc", "Pd", "Pe", "Pf",
    "Pi", "Po", "Ps", "Sc", "Sk", "Sm", "So", "Zl", "Zp", "Zs",
};

static const size_t MaxRanges = 100;
static const size_t MaxHist = 8;

static const char* KbtsName(const char* const* names, size_t count, uint32_t v)
{
    return v < count ? names[v] : "?";
}

static const char* GcName(uint32_t v)
{
    return v < (sizeof(GcNames) / sizeof(GcNames[0])) ? GcNames[v] : "?";
}

template <typename F>
static void Analyze(const char* title, const char* ucdPropName, unicode_property_t prop,
    const char* const* kbtsNames, size_t kbtsNameCount, F ported, UCDFunctions& ucd)
{
    printf("\n==== %s ====\n", title);
    printf("  ucd property: %s\n", ucdPropName);

    std::map<uint32_t, std::map<uint32_t, std::vector<uint32_t>>> byUcd;
    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        uint32_t u = ucd.property(cp, prop);
        uint32_t k = (uint32_t)ported(cp);
        byUcd[u][k].push_back(cp);
    }

    size_t gapCount = 0;
    for (const auto& uv : byUcd)
    {
        if (uv.second.size() == 1)
        {
            const char* uname = ucd.property_value_name(prop, uv.first);
            printf("  ucd %2u (%-20s) -> kbts %2u (%-13s)  [consistent]\n", uv.first,
                uname ? uname : "?", uv.second.begin()->first,
                KbtsName(kbtsNames, kbtsNameCount, uv.second.begin()->first));
        }
        else
        {
            gapCount++;
            const char* uname = ucd.property_value_name(prop, uv.first);
            printf("  GAP ucd %2u (%s) -> %zu kbts values:\n", uv.first, uname ? uname : "?", uv.second.size());
            for (const auto& kv : uv.second)
            {
                printf("    kbts %2u (%-13s): %zu codepoints\n", kv.first,
                    KbtsName(kbtsNames, kbtsNameCount, kv.first), kv.second.size());

                uint64_t unassigned = 0;
                std::map<uint32_t, uint64_t> gcHist;
                std::map<uint32_t, uint64_t> scHist;
                for (uint32_t cp : kv.second)
                {
                    uint32_t gc = (uint32_t)ucd.general_category(cp);
                    if (gc == (uint32_t)general_category_t::UNASSIGNED) unassigned++;
                    gcHist[gc]++;
                    scHist[(uint32_t)ucd.script(cp)]++;
                }
                printf("      unassigned (Cn): %llu / %zu\n", (unsigned long long)unassigned, kv.second.size());

                printf("      general categories:");
                size_t n = 0;
                for (auto it = gcHist.begin(); it != gcHist.end() && n < MaxHist; ++it, ++n)
                    printf(" %s=%llu", GcName(it->first), (unsigned long long)it->second);
                printf("\n");

                printf("      scripts:");
                n = 0;
                for (auto it = scHist.begin(); it != scHist.end() && n < MaxHist; ++it, ++n)
                {
                    uint32_t tag = it->first;
                    printf(" %c%c%c%c=%llu", (char)((tag >> 24) & 0xFF), (char)((tag >> 16) & 0xFF),
                        (char)((tag >> 8) & 0xFF), (char)(tag & 0xFF), (unsigned long long)it->second);
                }
                printf("\n");

                std::vector<std::pair<uint32_t, uint32_t>> ranges;
                for (uint32_t cp : kv.second)
                {
                    if (!ranges.empty() && ranges.back().second + 1 == cp) ranges.back().second = cp;
                    else ranges.push_back(std::make_pair(cp, cp));
                }
                printf("      ranges (%zu):", ranges.size());
                for (size_t i = 0; i < ranges.size() && i < MaxRanges; ++i)
                {
                    if (ranges[i].first == ranges[i].second) printf(" U+%04X", ranges[i].first);
                    else printf(" U+%04X..U+%04X", ranges[i].first, ranges[i].second);
                }
                if (ranges.size() > MaxRanges) printf(" [+%zu more]", ranges.size() - MaxRanges);
                printf("\n");
            }
        }
    }
    printf("  rule gaps: %zu\n", gapCount);
}

static void Probe(UCDFunctions& ucd)
{
    static const uint32_t probes[] =
    {
        0x0041, // 'A'          ALetter, non-pictographic
        0x1F600,// emoji face   Extended_Pictographic candidate
        0x200D, // ZWJ
        0x0378, // unassigned
        0x20AC, // EURO SIGN    ET bidi candidate
        0x05B0, // Hebrew point (combining-class divergence)
        0x1DB03,// mirroring divergence
        0x00A0, // NO-BREAK SPACE
        0x2024, // ONE DOT LEADER (KBTS DOTTED_CIRCLE candidate)
        0x0028, // '(' open punctuation
        0x0022, // '"' quotation mark
    };

    printf("\n==== probes ====\n");
    printf("  cp       gc   script  wb(ucd->kbts)      lb(ucd->kbts)         bidi(ucd->kbts)\n");
    for (uint32_t cp : probes)
    {
        uint32_t wbU = ucd.property(cp, unicode_property_t::WORD_BREAK);
        uint32_t lbU = ucd.property(cp, unicode_property_t::LINE_BREAK);
        uint32_t biU = ucd.property(cp, unicode_property_t::BIDI_CLASS);
        uint32_t gc = (uint32_t)ucd.general_category(cp);
        uint32_t sc = (uint32_t)ucd.script(cp);
        printf("  U+%04X  %-4s %c%c%c%c  %2u->%2u %-10s %2u->%2u %-10s %2u->%2u %s\n",
            cp, GcName(gc),
            (char)((sc >> 24) & 0xFF), (char)((sc >> 16) & 0xFF), (char)((sc >> 8) & 0xFF), (char)(sc & 0xFF),
            wbU, (uint32_t)TSGetUnicodeWordBreakClass(cp), KbtsName(KbtsWordBreakNames, sizeof(KbtsWordBreakNames) / sizeof(KbtsWordBreakNames[0]), TSGetUnicodeWordBreakClass(cp)),
            lbU, (uint32_t)TSGetUnicodeLineBreakClass(cp), KbtsName(KbtsLineBreakNames, sizeof(KbtsLineBreakNames) / sizeof(KbtsLineBreakNames[0]), TSGetUnicodeLineBreakClass(cp)),
            biU, (uint32_t)TSGetUnicodeBidirectionalClass(cp), KbtsName(KbtsBidiNames, sizeof(KbtsBidiNames) / sizeof(KbtsBidiNames[0]), TSGetUnicodeBidirectionalClass(cp)));
    }
}

int main()
{
    UCDFunctions ucd;

    printf("qor_textshaping Step E3 gap analysis\n");
    printf("ported ucd/tables.cpp vs qor_unicode (UCD %.*s), codepoints 0x000000..0x%06X\n",
        (int)UcdVersion().size(), UcdVersion().data(), LastCP);

    Analyze("TSGetUnicodeWordBreakClass", "WORD_BREAK", unicode_property_t::WORD_BREAK,
        KbtsWordBreakNames, sizeof(KbtsWordBreakNames) / sizeof(KbtsWordBreakNames[0]),
        TSGetUnicodeWordBreakClass, ucd);
    Analyze("TSGetUnicodeLineBreakClass", "LINE_BREAK", unicode_property_t::LINE_BREAK,
        KbtsLineBreakNames, sizeof(KbtsLineBreakNames) / sizeof(KbtsLineBreakNames[0]),
        TSGetUnicodeLineBreakClass, ucd);
    Analyze("TSGetUnicodeBidirectionalClass", "BIDI_CLASS", unicode_property_t::BIDI_CLASS,
        KbtsBidiNames, sizeof(KbtsBidiNames) / sizeof(KbtsBidiNames[0]),
        TSGetUnicodeBidirectionalClass, ucd);

    Probe(ucd);

    printf("\n==== analysis complete ====\n");
    return 0;
}