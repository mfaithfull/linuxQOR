// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/normalize.md

#include "src/configuration/configuration.h"
#include <vector>
#include "src/qor/essentials/text/unicode/ucdfunctions.h"
#include "normalize.h"

namespace qor{

    namespace{

        //Recursive canonical decomposition of one codepoint (UAX #15), walking
        //decompose() until every leaf has no decomposition.
        void CanonicalDecompose(qor::unicode::UCDFunctions& funcs, qor::unicode::codepoint_t cp, std::vector<qor::unicode::codepoint_t>& out)
        {
            qor::unicode::codepoint_t a = 0, b = 0;
            if(funcs.decompose(cp, &a, &b))
            {
                CanonicalDecompose(funcs, a, out);
                if(b != 0)
                {
                    CanonicalDecompose(funcs, b, out);
                }
            }
            else
            {
                out.push_back(cp);
            }
        }

        //Canonical ordering of the whole sequence (UAX #15 6.2): starters anchor,
        //non-starters insert after the last starter sorted by combining class.
        void CanonicalOrder(qor::unicode::UCDFunctions& funcs, std::vector<qor::unicode::codepoint_t>& seq)
        {
            if(seq.size() < 2)
            {
                return;
            }
            std::vector<qor::unicode::codepoint_t> result;
            result.reserve(seq.size());
            for(qor::unicode::codepoint_t c : seq)
            {
                uint8_t ccc = static_cast<uint8_t>(funcs.combining_class(c));
                if(ccc == 0)
                {
                    result.push_back(c);
                }
                else
                {
                    int lastStarter = -1;
                    for(int i = static_cast<int>(result.size()) - 1; i >= 0; --i)
                    {
                        if(static_cast<uint8_t>(funcs.combining_class(result[i])) == 0)
                        {
                            lastStarter = i;
                            break;
                        }
                    }
                    int insertPos = lastStarter + 1;
                    while(insertPos < static_cast<int>(result.size()) && static_cast<uint8_t>(funcs.combining_class(result[insertPos])) <= ccc)
                    {
                        ++insertPos;
                    }
                    result.insert(result.begin() + insertPos, c);
                }
            }
            seq.swap(result);
        }

        //Canonical recomposition across the sequence (NFC/NFKC). Each character
        //is offered to the current starter; a mark that cannot compose is pushed
        //without moving the starter, so an intervening horn does not block the
        //starter from composing with a later mark (UAX #15 example f). An offer
        //is refused when an intervening mark's combining class is not below the
        //candidate's, because composing would reorder the marks and break
        //canonical equivalence (example i). A starter that cannot compose opens
        //a new group, so Hangul jamo — all combining class 0 — still compose.
        void GreedyRecompose(qor::unicode::UCDFunctions& funcs, std::vector<qor::unicode::codepoint_t>& seq)
        {
            if(seq.size() < 2)
            {
                return;
            }
            std::vector<qor::unicode::codepoint_t> result;
            result.reserve(seq.size());
            int starter = -1;
            for(qor::unicode::codepoint_t c : seq)
            {
                uint8_t ccc = static_cast<uint8_t>(funcs.combining_class(c));
                bool offerable = starter >= 0 &&
                    (static_cast<int>(result.size()) <= starter + 1 ||
                     static_cast<uint8_t>(funcs.combining_class(result.back())) < ccc);
                qor::unicode::codepoint_t composed = 0;
                if(offerable &&
                    funcs.compose(result[starter], c, &composed) &&
                    funcs.property(composed, qor::unicode::unicode_property_t::FULL_COMPOSITION_EXCLUSION) == 0)
                {
                    result[starter] = composed;
                }
                else
                {
                    result.push_back(c);
                    if(ccc == 0)
                    {
                        starter = static_cast<int>(result.size()) - 1;
                    }
                }
            }
            seq.swap(result);
        }

        //Recursive compatibility expansion of one codepoint: apply its
        //compatibility mapping, canonical-decompose each target so nested
        //mappings expand too, and repeat.
        void CompatExpand(qor::unicode::UCDFunctions& funcs, qor::unicode::codepoint_t cp, std::vector<qor::unicode::codepoint_t>& out)
        {
            qor::unicode::codepoint_t buf[20] = {0};
            unsigned int n = funcs.decompose_compatibility(cp, buf);
            if(n == 0)
            {
                out.push_back(cp);
                return;
            }
            for(unsigned int i = 0; i < n; ++i)
            {
                std::vector<qor::unicode::codepoint_t> parts;
                CanonicalDecompose(funcs, buf[i], parts);
                for(qor::unicode::codepoint_t p : parts)
                {
                    CompatExpand(funcs, p, out);
                }
            }
        }

        //NFKD/NFKC first step: canonical decomposition, then compatibility
        //expansion of every canonical leaf, so a canonical decomposition whose
        //parts carry compatibility mappings expands fully (U+0385 -> U+00A8
        //U+0301 -> U+0020 U+0308 U+0301).
        void CompatCanonicalDecompose(qor::unicode::UCDFunctions& funcs, qor::unicode::codepoint_t cp, std::vector<qor::unicode::codepoint_t>& out)
        {
            std::vector<qor::unicode::codepoint_t> canonical;
            CanonicalDecompose(funcs, cp, canonical);
            for(qor::unicode::codepoint_t c : canonical)
            {
                CompatExpand(funcs, c, out);
            }
        }

    }

    void NormalizeCodePoints(std::vector<uint32_t>& out, const std::vector<uint32_t>& in, qor::unicode::normalization_form_t form)
    {
        qor::unicode::UCDFunctions funcs;
        std::vector<qor::unicode::codepoint_t> seq;
        seq.reserve(in.size());

        const bool compatibility = (form == qor::unicode::normalization_form_t::NFKD || form == qor::unicode::normalization_form_t::NFKC);
        for(qor::unicode::codepoint_t cp : in)
        {
            if(compatibility)
            {
                CompatCanonicalDecompose(funcs, cp, seq);
            }
            else
            {
                CanonicalDecompose(funcs, cp, seq);
            }
        }
        CanonicalOrder(funcs, seq);
        if(form == qor::unicode::normalization_form_t::NFC || form == qor::unicode::normalization_form_t::NFKC)
        {
            GreedyRecompose(funcs, seq);
            CanonicalOrder(funcs, seq);
        }
        out.assign(seq.begin(), seq.end());
    }

}//qor