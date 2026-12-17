// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/collation.md

#include "src/configuration/configuration.h"
#include <vector>
#include "collation.h"
#include "ucdfunctions.h"

namespace qor{ namespace unicode{

    // Canonical decomposition of one codepoint (UAX #15): a recursive walk of
    // the canonical decomposition tables, Hangul handled algorithmically.
    static void canonical_decompose(UCDFunctions& funcs, codepoint_t cp, std::vector<codepoint_t>& out)
    {
        codepoint_t a = 0, b = 0;
        if (funcs.decompose(cp, &a, &b))
        {
            canonical_decompose(funcs, a, out);
            if (b != 0)
            {
                canonical_decompose(funcs, b, out);
            }
        }
        else
        {
            out.push_back(cp);
        }
    }

    // Canonical ordering (UAX #15 6.2): starters anchor the sequence and
    // non-starters insert after the last starter, sorted by combining class.
    static void canonical_order(UCDFunctions& funcs, std::vector<codepoint_t>& seq)
    {
        if (seq.size() < 2) return;

        std::vector<codepoint_t> result;
        result.reserve(seq.size());
        for (codepoint_t c : seq)
        {
            unsigned int ccc = (unsigned int) funcs.combining_class(c);
            if (ccc == 0)
            {
                result.push_back(c);
                continue;
            }

            int last_starter = -1;
            for (int i = (int) result.size() - 1; i >= 0; --i)
            {
                if ((unsigned int) funcs.combining_class(result[i]) == 0)
                {
                    last_starter = i;
                    break;
                }
            }

            int insert_pos = last_starter + 1;
            while (insert_pos < (int) result.size() &&
                   (unsigned int) funcs.combining_class(result[insert_pos]) <= ccc)
            {
                ++insert_pos;
            }
            result.insert(result.begin() + insert_pos, c);
        }
        seq.swap(result);
    }

    // NFD of the whole input (UTS #10 7.1 S1.1): decompose each codepoint, then
    // canonically order the concatenated sequence.
    static void nfd_sequence(UCDFunctions& funcs, const std::vector<codepoint_t>& in, std::vector<codepoint_t>& out)
    {
        out.clear();
        out.reserve(in.size());
        for (codepoint_t cp : in)
        {
            canonical_decompose(funcs, cp, out);
        }
        canonical_order(funcs, out);
    }

    // Derived implicit weights of an unlisted codepoint (UTS #10 10.1.3
    // Table 16): [.AAAA.0020.0002][.BBBB.0000.0000], BBBB always with bit 15.
    static void derived_elements(UCDFunctions& funcs, codepoint_t cp, std::vector<collation_weight_t>& out)
    {
        uint16_t lead = 0, base = 0;
        funcs.implicit_weight(cp, &lead, &base);

        uint16_t aaaa, bbbb;
        if (lead != 0)
        {
            // Siniform ideographic scripts: the @implicitweights lead unit and
            // the base of the smallest range sharing that lead.
            aaaa = lead;
            bbbb = (uint16_t) ((cp - base) | 0x8000u);
        }
        else if (funcs.property(cp, unicode_property_t::UNIFIED_IDEOGRAPH) != 0)
        {
            // Core Han is the CJK Unified Ideographs and CJK Compatibility
            // Ideographs blocks; other unified ideographs take the extension base.
            bool core = (cp >= 0x4E00u && cp <= 0x9FFFu) || (cp >= 0xF900u && cp <= 0xFAFFu);
            aaaa = (uint16_t) ((core ? 0xFB40u : 0xFB80u) + (cp >> 15));
            bbbb = (uint16_t) ((cp & 0x7FFFu) | 0x8000u);
        }
        else
        {
            aaaa = (uint16_t) (0xFBC0u + (cp >> 15));
            bbbb = (uint16_t) ((cp & 0x7FFFu) | 0x8000u);
        }

        out.push_back(collation_weight_t{ aaaa, 0x0020, 0x0002 });
        out.push_back(collation_weight_t{ bbbb, 0x0000, 0x0000 });
    }

    // Append one position's collation elements: the longest contiguous DUCET
    // match, or derived weights when the codepoint is unlisted. Returns the
    // number of codepoints consumed.
    static unsigned int collate_position(UCDFunctions& funcs, const std::vector<codepoint_t>& seq, size_t i, std::vector<collation_weight_t>& out)
    {
        std::span<const collation_weight_t> elements;
        unsigned int consumed = funcs.collation_contraction(&seq[i], (unsigned int) (seq.size() - i), &elements);
        if (consumed != 0)
        {
            for (const collation_weight_t& ce : elements)
            {
                out.push_back(ce);
            }
            return consumed;
        }

        elements = funcs.collation_elements(seq[i]);
        if (elements.empty())
        {
            derived_elements(funcs, seq[i], out);
        }
        else
        {
            for (const collation_weight_t& ce : elements)
            {
                out.push_back(ce);
            }
        }
        return 1;
    }

    // The UCA sort key (UTS #10 7.3): the level 1..3 weights of every collation
    // element, non-zero only, with a 0000 separator before each later level.
    static void build_key(UCDFunctions& funcs, const std::vector<codepoint_t>& in, std::vector<uint16_t>& out)
    {
        out.clear();

        std::vector<codepoint_t> nfd;
        nfd_sequence(funcs, in, nfd);

        std::vector<collation_weight_t> ces;
        ces.reserve(nfd.size());
        for (size_t i = 0; i < nfd.size(); )
        {
            i += collate_position(funcs, nfd, i, ces);
        }

        if (ces.empty())
        {
            return;
        }

        for (unsigned int level = 0; level < 3; ++level)
        {
            if (level != 0) out.push_back(0);
            for (const collation_weight_t& ce : ces)
            {
                uint16_t weight = (level == 0) ? ce.primary : (level == 1) ? ce.secondary : ce.tertiary;
                if (weight != 0) out.push_back(weight);
            }
        }
    }

    void CollationSortKey(std::vector<uint16_t>& out, const std::vector<codepoint_t>& in)
    {
        UCDFunctions funcs;
        build_key(funcs, in, out);
    }

    int CollationCompare(const std::vector<codepoint_t>& a, const std::vector<codepoint_t>& b)
    {
        UCDFunctions funcs;
        std::vector<uint16_t> keyA;
        std::vector<uint16_t> keyB;
        build_key(funcs, a, keyA);
        build_key(funcs, b, keyB);

        size_t shared = (keyA.size() < keyB.size()) ? keyA.size() : keyB.size();
        for (size_t i = 0; i < shared; ++i)
        {
            if (keyA[i] != keyB[i])
            {
                return keyA[i] < keyB[i] ? -1 : +1;
            }
        }
        if (keyA.size() != keyB.size())
        {
            return keyA.size() < keyB.size() ? -1 : +1;
        }
        return 0;
    }

}}//qor::unicode