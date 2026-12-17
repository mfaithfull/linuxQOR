// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/fullcase.md

#include "src/configuration/configuration.h"
#include "fullcase.h"
#include "ucdfunctions.h"

namespace qor{ namespace unicode{

    //Case-insensitive tag comparison: condition lists and locale subtags carry
    //no significant case distinction.
    static bool TagEquals(std::string_view a, std::string_view b)
    {
        if(a.size() != b.size())
        {
            return false;
        }
        for(size_t i = 0; i < a.size(); ++i)
        {
            char ca = a[i];
            char cb = b[i];
            if(ca >= 'A' && ca <= 'Z')
            {
                ca = static_cast<char>(ca - 'A' + 'a');
            }
            if(cb >= 'A' && cb <= 'Z')
            {
                cb = static_cast<char>(cb - 'A' + 'a');
            }
            if(ca != cb)
            {
                return false;
            }
        }
        return true;
    }

    //The primary language subtag of a BCP 47 tag: everything before the first
    //'-' or '_' (the UCD treats the two separators equivalently). Empty for the
    //root locale or a tag with no leading subtag, so no language row matches.
    static std::string_view PrimaryLanguageSubtag(std::string_view locale)
    {
        size_t end = 0;
        while(end < locale.size() && locale[end] != '-' && locale[end] != '_')
        {
            ++end;
        }
        return locale.substr(0, end);
    }

    //A condition token is a casing context when it contains an underscore:
    //every UCD context tag is spelled with '_' (Final_Sigma, After_I,
    //More_Above, After_Soft_Dotted, Before_Dot), while BCP 47 language IDs
    //never are. Anything else is a language tag matched against the locale's
    //primary subtag.
    static bool IsCasingContextToken(std::string_view token)
    {
        for(char c : token)
        {
            if(c == '_')
            {
                return true;
            }
        }
        return false;
    }

    //Final_Sigma (core-spec Table 3-17): C is preceded by a cased letter and
    //then zero or more case-ignorables, and is not followed by zero or more
    //case-ignorables and then a cased letter. Both scans are possessive - the
    //maximal run of case-ignorables is skipped first - because the cased and
    //case-ignorable sets overlap (e.g. U+0345 COMBINING GREEK YPOGEGRAMMENI is
    //both), so "find the first cased neighbour" would be wrong.
    static bool FinalSigmaContext(const std::vector<codepoint_t>& in, size_t i, IUnicodeFunctions& funcs)
    {
        bool preceded = false;
        for(size_t j = i; j > 0; )
        {
            --j;
            if(funcs.property(in[j], unicode_property_t::CASE_IGNORABLE) == 0)
            {
                preceded = funcs.property(in[j], unicode_property_t::CASED) != 0;
                break;
            }
        }
        bool followed = false;
        for(size_t j = i + 1; j < in.size(); ++j)
        {
            if(funcs.property(in[j], unicode_property_t::CASE_IGNORABLE) == 0)
            {
                followed = funcs.property(in[j], unicode_property_t::CASED) != 0;
                break;
            }
        }
        return preceded && !followed;
    }

    //The dot-above contexts are phrased as "with no intervening character of
    //combining class 0 or 230 (Above)", so each reduces to a single test on the
    //nearest neighbour whose canonical combining class is 0 (a starter) or 230.
    static bool CccBoundaryBackward(const std::vector<codepoint_t>& in, size_t i, IUnicodeFunctions& funcs, codepoint_t& boundary)
    {
        const uint32_t notReordered = static_cast<uint32_t>(combining_class_t::NOT_REORDERED);
        const uint32_t above = static_cast<uint32_t>(combining_class_t::ABOVE);
        for(size_t j = i; j > 0; )
        {
            --j;
            const uint32_t ccc = static_cast<uint32_t>(funcs.combining_class(in[j]));
            if(ccc == notReordered || ccc == above)
            {
                boundary = in[j];
                return true;
            }
        }
        return false;
    }

    static bool CccBoundaryForward(const std::vector<codepoint_t>& in, size_t i, IUnicodeFunctions& funcs, codepoint_t& boundary)
    {
        const uint32_t notReordered = static_cast<uint32_t>(combining_class_t::NOT_REORDERED);
        const uint32_t above = static_cast<uint32_t>(combining_class_t::ABOVE);
        for(size_t j = i + 1; j < in.size(); ++j)
        {
            const uint32_t ccc = static_cast<uint32_t>(funcs.combining_class(in[j]));
            if(ccc == notReordered || ccc == above)
            {
                boundary = in[j];
                return true;
            }
        }
        return false;
    }

    //One condition token over the original sequence. A "Not_" prefix negates
    //the context (Not_Before_Dot). An unknown context never satisfies - negated
    //or not - so a candidate carrying one is rejected rather than misapplied;
    //future UCD additions degrade to the simple mapping instead of guessing.
    static bool ContextConditionMatches(std::string_view condition, const std::vector<codepoint_t>& in, size_t i, IUnicodeFunctions& funcs)
    {
        std::string_view name = condition;
        bool negated = false;
        if(name.size() > 4 && TagEquals(name.substr(0, 4), "Not_"))
        {
            negated = true;
            name = name.substr(4);
        }
        bool result;
        if(TagEquals(name, "Final_Sigma"))
        {
            result = FinalSigmaContext(in, i, funcs);
        }
        else if(TagEquals(name, "After_I"))
        {
            //Uppercase I only - U+0049 itself; Į and İ are different code points.
            codepoint_t boundary = 0;
            result = CccBoundaryBackward(in, i, funcs, boundary) && boundary == 0x0049u;
        }
        else if(TagEquals(name, "After_Soft_Dotted"))
        {
            codepoint_t boundary = 0;
            result = CccBoundaryBackward(in, i, funcs, boundary)
                && funcs.property(boundary, unicode_property_t::SOFT_DOTTED) != 0;
        }
        else if(TagEquals(name, "More_Above"))
        {
            codepoint_t boundary = 0;
            result = CccBoundaryForward(in, i, funcs, boundary)
                && static_cast<uint32_t>(funcs.combining_class(boundary)) == static_cast<uint32_t>(combining_class_t::ABOVE);
        }
        else if(TagEquals(name, "Before_Dot"))
        {
            //U+0307 COMBINING DOT ABOVE, whose combining class is 230.
            codepoint_t boundary = 0;
            result = CccBoundaryForward(in, i, funcs, boundary) && boundary == 0x0307u;
        }
        else
        {
            return false;
        }
        return negated ? !result : result;
    }

    void FullCaseMapping(std::vector<codepoint_t>& out, const std::vector<codepoint_t>& in, case_direction_t direction, std::string_view locale)
    {
        UCDFunctions funcs;
        const std::string_view primary = PrimaryLanguageSubtag(locale);
        for(size_t i = 0; i < in.size(); ++i)
        {
            const codepoint_t cp = in[i];
            const std::span<const special_casing_mapping_t> candidates = funcs.special_casing(cp);
            const special_casing_mapping_t* best = nullptr;
            size_t bestConditions = 0;
            bool bestFound = false;
            for(const special_casing_mapping_t& candidate : candidates)
            {
                if(candidate.direction != direction)
                {
                    continue;
                }
                bool applies = true;
                for(const std::string_view condition : candidate.conditions)
                {
                    if(IsCasingContextToken(condition))
                    {
                        if(!ContextConditionMatches(condition, in, i, funcs))
                        {
                            applies = false;
                            break;
                        }
                    }
                    else if(primary.empty() || !TagEquals(primary, condition))
                    {
                        //Language row: the locale's primary subtag must match.
                        applies = false;
                        break;
                    }
                }
                //The most specific applicable row wins: a conditioned row
                //overrides the unconditional one.
                if(applies && (!bestFound || candidate.conditions.size() > bestConditions))
                {
                    best = &candidate;
                    bestConditions = candidate.conditions.size();
                    bestFound = true;
                }
            }
            if(bestFound)
            {
                out.insert(out.end(), best->mapped.begin(), best->mapped.end());
            }
            else
            {
                //No applicable candidate: the simple mapping in the direction,
                //or the code point itself when unmapped.
                out.push_back(funcs.simple_case(cp, direction));
            }
        }
    }

}}//qor::unicode