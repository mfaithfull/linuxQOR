// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/segmentation.md

#include "src/configuration/configuration.h"
#include <vector>
#include "src/qor/essentials/text/unicode/ucdfunctions.h"
#include "src/qor/essentials/text/segment/interface/shape_breaking.h"
#include "segmentation.h"

namespace qor{

    void WordBreakPositions(std::vector<int>& out, const std::vector<uint32_t>& in)
    {
        if(in.empty())
        {
            out.clear();
            return;
        }

        const size_t n = in.size();

        //UAX #29 word boundaries from the repo's WB machine (qor_textsegment).
        //Position p is the junction before codepoint p; p = N is end-of-text. The
        //engine memsets BreakFlags and merges duplicate emissions itself, so the
        //final array is read directly after the call returns; Breaks/BreakCount
        //are unused and may be null.
        std::vector<qor::textsegment::TS_break_flags> flags(n + 2, 0);
        qor::textsegment::ShapeBreaking::BreakEntireStringUtf32(
            qor::textsegment::QOR_PP_TS_DIRECTION_DONT_KNOW,
            qor::textsegment::QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
            qor::textsegment::QOR_PP_TS_BREAK_CONFIG_FLAG_NONE,
            reinterpret_cast<const int*>(in.data()), static_cast<int>(n),
            nullptr, 0, nullptr,
            flags.data(), static_cast<int>(flags.size()), nullptr);

        //Collect WORD-flagged positions. Ascending iteration over the
        //position-indexed array yields the bounds sorted and unique by
        //construction (one push per array index).
        std::vector<int> positions;
        positions.reserve(n + 1);
        for(size_t p = 0; p < flags.size(); ++p)
        {
            if(flags[p] & qor::textsegment::QOR_PP_TS_BREAK_FLAG_WORD)
            {
                positions.push_back(static_cast<int>(p));
            }
        }

        //Defensive tiling: WB3a/WB3b always emit sot (position 0) and eot
        //(position N), so the bounds tile [0, n) exactly. If either is missing
        //(cannot happen with the current engine), fall back to one token.
        if(positions.empty() || positions.front() != 0 || positions.back() != static_cast<int>(n))
        {
            positions.clear();
            positions.push_back(0);
            positions.push_back(static_cast<int>(n));
        }

        out.assign(positions.begin(), positions.end());
    }

    void LineBreakPositions(std::vector<int>& out, const std::vector<uint32_t>& in)
    {
        if(in.empty())
        {
            out.clear();
            return;
        }

        const size_t n = in.size();

        //UAX #14 line-break opportunities from the same machine, kinsoku style
        //NORMAL. Position p is the junction before codepoint p; p = N is
        //end-of-text. Hard breaks (LF, CR+LF, U+2028, U+2029) land after the
        //terminator, so the terminator stays with the preceding segment; soft
        //breaks are the indirect opportunities (after the last space, after
        //hyphens, between East Asian codepoints, ...).
        std::vector<qor::textsegment::TS_break_flags> flags(n + 2, 0);
        qor::textsegment::ShapeBreaking::BreakEntireStringUtf32(
            qor::textsegment::QOR_PP_TS_DIRECTION_DONT_KNOW,
            qor::textsegment::QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
            qor::textsegment::QOR_PP_TS_BREAK_CONFIG_FLAG_NONE,
            reinterpret_cast<const int*>(in.data()), static_cast<int>(n),
            nullptr, 0, nullptr,
            flags.data(), static_cast<int>(flags.size()), nullptr);

        //Collect LINE-flagged positions (soft + hard). Unlike the WORD flag, the
        //engine emits no sot at position 0 for lines (probe: qor_text_plan_8a
        //step 1); it always emits eot at N, soft, unless the end-of-text hard
        //line break config flag is set. Ascending iteration keeps the positions
        //sorted and unique by construction.
        std::vector<int> positions;
        positions.reserve(n + 1);
        for(size_t p = 0; p < flags.size(); ++p)
        {
            if(flags[p] & qor::textsegment::QOR_PP_TS_BREAK_FLAG_LINE)
            {
                positions.push_back(static_cast<int>(p));
            }
        }

        //Prepend 0 so the bounds tile [0, n) and the leading segment survives;
        //without it the first segment up to the first opportunity would be
        //dropped. Defensive: append n if the eot break is missing (cannot happen
        //with the current engine; guard anyway).
        if(positions.empty() || positions.front() != 0)
        {
            positions.insert(positions.begin(), 0);
        }
        if(positions.empty() || positions.back() != static_cast<int>(n))
        {
            positions.push_back(static_cast<int>(n));
        }

        out.assign(positions.begin(), positions.end());
    }

    void GraphemeBreakPositions(std::vector<int>& out, const std::vector<uint32_t>& in)
    {
        if(in.empty())
        {
            out.clear();
            return;
        }

        const size_t n = in.size();

        //UAX #29 grapheme boundaries from the same machine. Position p is the
        //junction before codepoint p; p = N is end-of-text. The engine memsets
        //BreakFlags and merges duplicate emissions itself, so the final array is
        //read directly after the call returns; Breaks/BreakCount are unused.
        std::vector<qor::textsegment::TS_break_flags> flags(n + 2, 0);
        qor::textsegment::ShapeBreaking::BreakEntireStringUtf32(
            qor::textsegment::QOR_PP_TS_DIRECTION_DONT_KNOW,
            qor::textsegment::QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
            qor::textsegment::QOR_PP_TS_BREAK_CONFIG_FLAG_NONE,
            reinterpret_cast<const int*>(in.data()), static_cast<int>(n),
            nullptr, 0, nullptr,
            flags.data(), static_cast<int>(flags.size()), nullptr);

        //Collect GRAPHEME-flagged positions. Ascending iteration over the
        //position-indexed array yields the bounds sorted and unique by
        //construction (one push per array index).
        std::vector<int> positions;
        positions.reserve(n + 1);
        for(size_t p = 0; p < flags.size(); ++p)
        {
            if(flags[p] & qor::textsegment::QOR_PP_TS_BREAK_FLAG_GRAPHEME)
            {
                positions.push_back(static_cast<int>(p));
            }
        }

        //Defensive tiling: unlike the LINE flag, GRAPHEME emits sot at position 0
        //and eot at position N (probe: qor_text_plan_8b step 1), so the bounds tile
        //[0, n) exactly, like the WORD flag. If either is missing (cannot happen
        //with the current engine), fall back to one cluster.
        if(positions.empty() || positions.front() != 0 || positions.back() != static_cast<int>(n))
        {
            positions.clear();
            positions.push_back(0);
            positions.push_back(static_cast<int>(n));
        }

        out.assign(positions.begin(), positions.end());
    }

    bool IsWordToken(const std::vector<uint32_t>& in, int start, int end)
    {
        //A "word" in the ordinary sense carries at least one letter or decimal
        //digit; space-, punctuation- and symbol-only runs are dropped by
        //Words(). The letter signal is the Alphabetic derived property
        //(DerivedCoreProperties.txt, range-based), not General_Category L*:
        //the repo's UnicodeData.txt is trimmed - the large blocks (CJK
        //ideographs and extensions, Hangul syllables, Tangut, Jurchen, seal
        //characters) carry only First/Last sentinels - so general_category
        //reads Cn for most codepoints inside them, and a gc-only filter would
        //drop whole scripts from Words(). Alphabetic is complete for those
        //blocks and is a superset of L* (it adds Nl letter numbers and
        //Other_Alphabetic). Digits stay Nd via general_category; no digit
        //block is trimmed. Property lookup is the same UCDFunctions idiom the
        //case drivers use.
        qor::unicode::UCDFunctions funcs;
        for(int i = start; i < end; ++i)
        {
            const qor::unicode::codepoint_t cp = in[static_cast<size_t>(i)];
            if(funcs.property(cp, qor::unicode::unicode_property_t::ALPHABETIC) != 0)
            {
                return true;
            }
            if(funcs.general_category(cp) == qor::unicode::general_category_t::DECIMAL_NUMBER)
            {
                return true;
            }
        }
        return false;
    }

}//qor