// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/naming.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_NAMING
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_NAMING

#include "src/configuration/configuration.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string_view>

namespace qor { namespace data { namespace sgml {

    struct CharacterRangeSet
    {
        struct Range
        {
            std::uint32_t First;
            std::uint32_t Last;
        };

        static constexpr std::size_t MaxRanges = 16;

        std::array<Range, MaxRanges> Ranges{};
        std::size_t Count{ 0 };

        constexpr bool Contains(std::uint32_t code) const
        {
            for(std::size_t i = 0; i < Count; ++i)
            {
                if(code >= Ranges[i].First && code <= Ranges[i].Last) return true;
            }
            return false;
        }
    };

    constexpr CharacterRangeSet MakeRangeSet(std::initializer_list<CharacterRangeSet::Range> ranges)
    {
        CharacterRangeSet set{};
        for(const CharacterRangeSet::Range& range : ranges)
        {
            if(set.Count < CharacterRangeSet::MaxRanges)
            {
                set.Ranges[set.Count++] = range;
            }
        }
        return set;
    }

    struct NamingRules
    {
        CharacterRangeSet LCNMSTRT;
        CharacterRangeSet UCNMSTRT;
        CharacterRangeSet LCNMCHAR;
        CharacterRangeSet UCNMCHAR;
        bool NameCaseGeneral{ false };
        bool NameCaseEntity{ false };
    };

    struct ReservedNameSet
    {
        static constexpr std::size_t MaxNames = 128;

        std::array<std::string_view, MaxNames> Names{};
        std::size_t Count{ 0 };

        constexpr bool IsReserved(std::string_view name) const
        {
            for(std::size_t i = 0; i < Count; ++i)
            {
                if(Names[i] == name) return true;
            }
            return false;
        }
    };

    constexpr ReservedNameSet MakeReservedNameSet(std::initializer_list<std::string_view> names)
    {
        ReservedNameSet set{};
        for(std::string_view name : names)
        {
            if(set.Count < ReservedNameSet::MaxNames)
            {
                set.Names[set.Count++] = name;
            }
        }
        return set;
    }

}}}//qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_NAMING
