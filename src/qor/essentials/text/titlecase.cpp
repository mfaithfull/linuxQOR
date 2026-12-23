// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/titlecase.md

#include "src/configuration/configuration.h"
#include <string_view>
#include <vector>
#include "src/qor/essentials/text/unicode/fullcase.h"
#include "src/qor/essentials/text/unicode/ucdfunctions.h"
#include "src/qor/essentials/text/segment/interface/shape_breaking.h"
#include "titlecase.h"

namespace qor{

    void TitleCaseMapping(std::vector<uint32_t>& out, const std::vector<uint32_t>& in, std::string_view locale)
    {
        if(in.empty())
        {
            out.clear();
            return;
        }

        const size_t n = in.size();

        // Two whole-string mapping passes. TITLE yields the per-codepoint
        // Titlecase mapping (a SpecialCasing Title row wins over the simple
        // title mapping); LOWER yields the per-codepoint Lowercase mapping with
        // casing contexts (Final_Sigma, After_I, More_Above, ...) evaluated over
        // the whole string. A per-word driver would truncate those contexts at
        // word edges and diverge from R3 (e.g. word-final sigma), so both passes
        // run over the entire sequence and the pick happens per codepoint.
        std::vector<uint32_t> titleOut;
        std::vector<uint32_t> titleSpans;
        titleSpans.reserve(n);
        qor::unicode::FullCaseMapping(titleOut, in, qor::unicode::case_direction_t::TITLE, locale, &titleSpans);

        std::vector<uint32_t> lowerOut;
        std::vector<uint32_t> lowerSpans;
        lowerSpans.reserve(n);
        qor::unicode::FullCaseMapping(lowerOut, in, qor::unicode::case_direction_t::LOWER, locale, &lowerSpans);

        // Word boundaries from the repo's UAX #29 WB machine. Position p is the
        // junction before codepoint p (p = N is end of text); the engine memsets
        // BreakFlags and merges duplicate emissions with |=, so the final array
        // is read directly. Breaks/BreakCount are unused and may be null.
        std::vector<qor::textsegment::TS_break_flags> flags(n + 2, 0);
        qor::textsegment::ShapeBreaking::BreakEntireStringUtf32(
            qor::textsegment::QOR_PP_TS_DIRECTION_DONT_KNOW,
            qor::textsegment::QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
            qor::textsegment::QOR_PP_TS_BREAK_CONFIG_FLAG_NONE,
            reinterpret_cast<const int*>(in.data()), static_cast<int>(n),
            nullptr, 0, nullptr,
            flags.data(), static_cast<int>(flags.size()), nullptr);

        // Collect WORD-flagged positions. Ascending iteration over the
        // position-indexed array yields bounds sorted and unique by
        // construction (one push per array index).
        std::vector<size_t> bounds;
        bounds.reserve(n + 1);
        for(size_t p = 0; p < flags.size(); ++p)
        {
            if(flags[p] & qor::textsegment::QOR_PP_TS_BREAK_FLAG_WORD)
            {
                bounds.push_back(p);
            }
        }

        // Defensive tiling: WB3a/WB3b always emit sot (position 0) and eot
        // (position N), so the bounds tile [0, n) exactly. If either is missing
        // (cannot happen with the current engine), fall back to one word.
        if(bounds.empty() || bounds.front() != 0 || bounds.back() != n)
        {
            bounds.clear();
            bounds.push_back(0);
            bounds.push_back(n);
        }

        // Per word: the first cased codepoint F takes Titlecase_Mapping; every
        // remaining codepoint takes Lowercase_Mapping. Uncased prefixes copy
        // verbatim and a caseless word has no F, so every codepoint takes its
        // lower mapping (the identity for uncased codepoints) and copies too.
        qor::unicode::UCDFunctions funcs;
        std::vector<uint32_t> result;
        result.reserve(n);
        for(size_t w = 0; w + 1 < bounds.size(); ++w)
        {
            const size_t wordStart = bounds[w];
            const size_t wordEnd = bounds[w + 1];
            size_t firstCased = wordEnd; // sentinel: no cased codepoint in word
            for(size_t i = wordStart; i < wordEnd; ++i)
            {
                if(funcs.property(in[i], qor::unicode::unicode_property_t::CASED) != 0)
                {
                    firstCased = i;
                    break;
                }
            }
            for(size_t i = wordStart; i < wordEnd; ++i)
            {
                const bool useTitle = (i == firstCased);
                const std::vector<uint32_t>& mapped = useTitle ? titleOut : lowerOut;
                const std::vector<uint32_t>& spans = useTitle ? titleSpans : lowerSpans;
                const size_t begin = spans[i];
                const size_t end = (i + 1 < n) ? spans[i + 1] : mapped.size();
                for(size_t k = begin; k < end; ++k)
                {
                    result.push_back(mapped[k]);
                }
            }
        }

        out.assign(result.begin(), result.end());
    }

}//qor