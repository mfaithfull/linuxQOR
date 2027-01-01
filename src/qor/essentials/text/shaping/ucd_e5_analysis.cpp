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

// doc: docs/src/qor/essentials/text/shaping/ucd_e5_analysis.md

// Step E5 script-identity analysis (Shaping_StepE_design.md sections 5.3 and 7).
// Reference-only companion to ucd_sweep.cpp: never linked into the shipped
// qor_textshaping. The sweep classified TSGetUnicodeScriptExtension as bucket A
// and verified only the script COUNT equality (1114110/1114112). This tool does
// the codepoint-level work E5 needs: it decodes the ported packed (count, offset)
// value into the ported set of uint8 TS_script ids, derives the set qor_unicode's
// script_extensions() would produce through a candidate script-identity mapping,
// and reports every codepoint where the two disagree, plus the mapping itself.
//
// The ported encoding (ucd/tables.cpp):
//   ext = TSGetUnicodeScriptExtension(cp); count = ext & 0x1f; offset = ext >> 5.
//   count is always >= 1. For count == 1 the offset IS the TS_script id.
//   For count >= 2 the offset indexes TSScriptExtensions[486]; the run
//   TSScriptExtensions[offset .. offset+count-1] is the sorted TS_script id list.
// qor_unicode's script_extensions(cp) returns a span of qor::unicode::script that
// is NOT tag-sorted, so the derived set is the mapped TS ids sorted ascending.
//
// Output is the E5 work order: the script-identity mapping to hard-code in the
// adapter, the divergent codepoints (a divergence is a bug to fix, not a baseline
// to move), and the COMMON/INHERITED/UNKNOWN sentinel handling.

#include "src/configuration/configuration.h"
#include "ucd/tables.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"

#include <stdio.h>
#include <stdint.h>
#include <cstring>
#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace qor::textshaping;
using namespace qor::unicode;

static const uint32_t LastCP = 0x10FFFFu;

static void TagChars(uint32_t tag, char* out)
{
    out[0] = (char)((tag >> 24) & 0xFF);
    out[1] = (char)((tag >> 16) & 0xFF);
    out[2] = (char)((tag >> 8) & 0xFF);
    out[3] = (char)(tag & 0xFF);
    out[4] = 0;
}

// Decode the ported packed value into the ported set of TS_script ids.
static void PortedSet(uint32_t cp, std::vector<uint32_t>& out)
{
    out.clear();
    uint16_t ext = TSGetUnicodeScriptExtension(cp);
    uint32_t count = (uint32_t)TSScriptExtensionCount(ext);
    uint32_t offset = (uint32_t)TSScriptExtensionOffset(ext);
    if (count == 1)
    {
        out.push_back(offset);          // offset is the TS_script id
    }
    else if (count >= 2)
    {
        for (uint32_t i = 0; i < count; ++i)
            out.push_back((uint32_t)TSGetScriptExtensions()[offset + i]);
    }
    // count == 0 never occurs in the ported table; treated as empty.
}

int main()
{
    UCDFunctions ucd;

    printf("qor_textshaping Step E5 script-identity analysis\n");
    printf("ported ucd/tables.cpp vs qor_unicode (UCD %.*s), codepoints 0x000000..0x%06X\n",
        (int)UcdVersion().size(), UcdVersion().data(), LastCP);

    // ---- Pass 1: build the candidate script-identity mapping from single-script
    // codepoints. For each codepoint whose ported count == 1, qor_unicode returns
    // exactly one script; record (qor script -> ported TS id). A script mapping to
    // more than one TS id is a gap (the mapping is not a function). ----
    std::map<uint32_t, std::set<uint32_t>> mapping;      // qor script value -> TS ids
    std::map<uint32_t, uint64_t> mappingCount;           // qor script value -> observed count
    std::set<uint32_t> scriptsSeenInMulti;               // scripts appearing only in multi-script sets
    uint64_t singleTotal = 0, multiTotal = 0;

    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        std::vector<uint32_t> ported;
        PortedSet(cp, ported);
        std::span<const enum script> ext = ucd.script_extensions(cp);

        if (ported.size() == 1 && ext.size() == 1)
        {
            mapping[(uint32_t)ext[0]].insert(ported[0]);
            mappingCount[(uint32_t)ext[0]]++;
            singleTotal++;
        }
        else if (ported.size() > 1)
        {
            multiTotal++;
            for (enum script s : ext) scriptsSeenInMulti.insert((uint32_t)s);
        }
    }

    printf("\n==== pass 1: single-script codepoints used to build the mapping ====\n");
    printf("  single-script codepoints: %llu\n", (unsigned long long)singleTotal);
    printf("  multi-script codepoints:  %llu\n", (unsigned long long)multiTotal);

    size_t gapCount = 0;
    printf("\n==== script-identity mapping (qor script -> TS_script id) ====\n");
    for (const auto& kv : mapping)
    {
        char tag[8];
        TagChars(kv.first, tag);
        if (kv.second.size() == 1)
        {
            printf("  %s (0x%08X) -> TS %3u   [%llu codepoints]\n", tag, kv.first,
                *kv.second.begin(), (unsigned long long)mappingCount[kv.first]);
        }
        else
        {
            gapCount++;
            printf("  GAP %s (0x%08X) -> TS {", tag, kv.first);
            bool first = true;
            for (uint32_t id : kv.second) { printf("%s%u", first ? "" : ", ", id); first = false; }
            printf("}\n");
        }
    }
    printf("  mapping entries: %zu   gaps: %zu\n", mapping.size(), gapCount);

    // Scripts seen only in multi-script sets (no single-script observation).
    printf("\n==== scripts seen only in multi-script sets (mapping not observed singly) ====\n");
    size_t unobserved = 0;
    for (uint32_t s : scriptsSeenInMulti)
    {
        if (mapping.find(s) == mapping.end())
        {
            char tag[8];
            TagChars(s, tag);
            printf("  %s (0x%08X)\n", tag, s);
            unobserved++;
        }
    }
    printf("  unobserved singly: %zu\n", unobserved);

    // ---- Pass 2: codepoint-level verification. Derive each codepoint's set from
    // qor_unicode through the mapping (sorted), compare to the ported set. ----
    printf("\n==== pass 2: codepoint-level set equality ====\n");
    uint64_t total = 0, exact = 0, countMismatch = 0, setMismatch = 0;
    std::vector<std::string> samples;
    for (uint32_t cp = 0; cp <= LastCP; ++cp)
    {
        std::vector<uint32_t> ported;
        PortedSet(cp, ported);
        std::span<const enum script> ext = ucd.script_extensions(cp);

        std::vector<uint32_t> derived;
        derived.reserve(ext.size());
        for (enum script s : ext)
        {
            auto it = mapping.find((uint32_t)s);
            if (it == mapping.end() || it->second.size() != 1)
            {
                // unmapped or ambiguous script: record as a sentinel so the set compare fails loudly
                derived.push_back(0xFFFFFFFFu);
            }
            else
            {
                derived.push_back(*it->second.begin());
            }
        }
        std::sort(derived.begin(), derived.end());

        total++;
        if (ported.size() != derived.size())
        {
            countMismatch++;
            if (samples.size() < 24)
            {
                char buf[192];
                snprintf(buf, sizeof(buf), "COUNT  cp U+%06X ported_count=%zu ucd_count=%zu",
                    cp, ported.size(), derived.size());
                samples.push_back(buf);
            }
            continue;
        }
        if (ported == derived)
        {
            exact++;
        }
        else
        {
            setMismatch++;
            if (samples.size() < 24)
            {
                char buf[256];
                snprintf(buf, sizeof(buf), "SET    cp U+%06X ported=[", cp);
                for (size_t i = 0; i < ported.size(); ++i) snprintf(buf + strlen(buf), 256 - strlen(buf), "%s%u", i ? "," : "", ported[i]);
                snprintf(buf + strlen(buf), 256 - strlen(buf), "] derived=[");
                for (size_t i = 0; i < derived.size(); ++i) snprintf(buf + strlen(buf), 256 - strlen(buf), "%s%u", i ? "," : "", derived[i]);
                snprintf(buf + strlen(buf), 256 - strlen(buf), "]");
                samples.push_back(buf);
            }
        }
    }
    printf("  total codepoints:        %llu\n", (unsigned long long)total);
    printf("  exact set matches:       %llu\n", (unsigned long long)exact);
    printf("  count mismatches:        %llu\n", (unsigned long long)countMismatch);
    printf("  set mismatches:          %llu\n", (unsigned long long)setMismatch);
    if (!samples.empty())
    {
        printf("  samples (first %zu):\n", samples.size());
        for (const auto& s : samples) printf("    %s\n", s.c_str());
    }

    printf("\n==== analysis complete ====\n");
    return 0;
}