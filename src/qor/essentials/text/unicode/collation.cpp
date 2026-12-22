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

    // Blocked context (UTS #10 D34): a blocker B *between* C1 and C2 is blocking
    // when ccc(B) = 0 or ccc(B) >= ccc(C2). C1 itself is not between C1 and C2,
    // so a candidate that immediately follows S has no intervening B and is
    // unblocked (D35). In canonical order the marks between C1 and C2 are sorted
    // by ccc ascending, so the one immediately ahead of C2 has the highest
    // intervening class and a single test decides the whole look-ahead.
    static bool blocked_context(UCDFunctions& funcs, codepoint_t blocker, codepoint_t candidate)
    {
        unsigned int ccc_blocker = static_cast<unsigned int>(funcs.combining_class(blocker));
        unsigned int ccc_candidate = static_cast<unsigned int>(funcs.combining_class(candidate));
        return ccc_blocker == 0 || ccc_blocker >= ccc_candidate;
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

    // Append one position's collation elements. Implements UTS #10 7.2 Step 2,
    // substeps S2.1 through S2.5, for the codepoint at seq[i]:
    //   S2.1   find the longest initial substring S with a CE table match
    //   S2.1.1 process each non-starter C following S
    //   S2.1.2 if C is an unblocked non-starter w.r.t. S, test S + C for a match
    //   S2.1.3 on a match, replace S by S + C and remove C
    //   S2.2   fetch the CE(s) for the match, or synthesize per 10.1
    //   S2.3   variable-weight processing (no-op here: non-ignorable only)
    //   S2.4   append the CE(s) to the CE array
    //   S2.5   proceed to the next point, past S
    // Returns the number of codepoints consumed.
    static unsigned int collate_position(UCDFunctions& funcs, const std::vector<codepoint_t>& seq, size_t i, std::vector<collation_weight_t>& out)
    {
        size_t n = seq.size();
        std::span<const collation_weight_t> elements;
        // S2.1: longest contiguous match at seq[i]; 0 or 1 when there is none.
        unsigned int contig = funcs.collation_contraction(&seq[i], (unsigned int) (n - i), &elements);

        // Start with the contiguous match (if any) or just the single codepoint.
        std::vector<codepoint_t> match;
        std::span<const collation_weight_t> match_elements;
        size_t last_pos = i;
        size_t consumed = i + 1;

        if (contig >= 2)
        {
            // S2.1: S is the contiguous match.
            match.assign(&seq[i], &seq[i] + contig);
            match_elements = elements;
            last_pos = i + contig - 1;
            consumed = i + contig;
        }
        else
        {
            // S2.1: no match, so S is the single codepoint seq[i].
            match = { seq[i] };
            // S2.2: fetch the CE(s) for S from the table.
            match_elements = funcs.collation_elements(seq[i]);
        }

        std::vector<size_t> skipped;

        // S2.1.1: process each non-starter C following S, extending the match
        // discontiguously one codepoint at a time.
        // Per UTS #10 Section 3.5, a starter that maps to a completely ignorable
        // collation element creates a blocking context, even though the element
        // itself doesn't affect collation weights. This prevents discontiguous
        // contraction matches across such characters.
        for (size_t j = consumed; j < n; ++j)
        {
            codepoint_t c = seq[j];
            if (static_cast<unsigned int>(funcs.combining_class(c)) == 0)
            {
                break;  // S2.1.1: a starter terminates the search (D35).
            }
            // S2.1.2: C must be an unblocked non-starter with respect to S.
            // Only characters strictly between the end of S and C can be a
            // blocker B (D34); when C immediately follows S there is none, so
            // C is unblocked (D35).
            if (j > last_pos + 1 && blocked_context(funcs, seq[j - 1], c))
            {
                break;  // Blocked context terminates the search.
            }

            // S2.1.2: test whether S + C has a match in the CE table.
            std::vector<codepoint_t> candidate = match;
            candidate.push_back(c);
            std::span<const collation_weight_t> cand_elements;
            unsigned int cand_len = funcs.collation_contraction(candidate.data(), (unsigned int) candidate.size(), &cand_elements);
            if (cand_len == candidate.size())
            {
                // S2.1.3: there is a match; replace S by S + C and remove C.
                // Only a matching C is removed, so consumed tracks the match.
                match = candidate;
                match_elements = cand_elements;
                last_pos = j;
                consumed = j + 1;
            }
            else
            {
                // No match: C is not removed (S2.1.3) and is left for a later
                // S2.1 iteration, where the longest-match search restarts at it.
                skipped.push_back(j);
            }
        }

        // S2.2 / S2.4: emit the CE(s) for the match.
        if (match_elements.empty())
        {
            // S2.2: no match, synthesize per 10.1 (Derived Collation Elements).
            derived_elements(funcs, seq[i], out);
        }
        else
        {
            // S2.2: fetched from the table.
            for (const collation_weight_t& ce : match_elements)
            {
                out.push_back(ce);
            }
        }

        // S2.4: emit the non-starters skipped over by a discontiguous match,
        // after the match's CEs. Only those lying before the end of the match
        // form the gap; anything scanned past it is left for its own iteration.
        for (size_t idx : skipped)
        {
            if (idx >= consumed)
            {
                continue;
            }
            codepoint_t sc = seq[idx];
            std::span<const collation_weight_t> sc_elems = funcs.collation_elements(sc);
            if (sc_elems.empty())
            {
                derived_elements(funcs, sc, out);
            }
            else
            {
                for (const collation_weight_t& ce : sc_elems)
                {
                    out.push_back(ce);
                }
            }
        }

        // S2.3: variable-weight processing is a no-op; the non-ignorable setting
        // keeps table weights unchanged, which is what build_key emits as-is.

        // S2.5: proceed to the next point, past S.
        return (unsigned int) (consumed - i);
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