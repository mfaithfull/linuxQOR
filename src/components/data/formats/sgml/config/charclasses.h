// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/charclasses.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_CHARCLASSES
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_CHARCLASSES

#include "src/configuration/configuration.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace qor { namespace data { namespace sgml {

    enum class CharClass : std::uint32_t
    {
        None = 0,
        Digit = 1u << 0,
        E = 1u << 1,
        LCLetter = 1u << 2,
        Special = 1u << 3,
        UCLetter = 1u << 4,
        DATACHAR = 1u << 5,
        DELMCHAR = 1u << 6,
        FUNCHAR = 1u << 7,
        LCNMCHAR = 1u << 8,
        LCNMSTRT = 1u << 9,
        MSICHAR = 1u << 10,
        MSOCHAR = 1u << 11,
        MSSCHAR = 1u << 12,
        RE = 1u << 13,
        RS = 1u << 14,
        SEPCHAR = 1u << 15,
        SPACE = 1u << 16,
        UCNMCHAR = 1u << 17,
        UCNMSTRT = 1u << 18,
        UNUSED = 1u << 19
    };

    constexpr CharClass operator|(CharClass left, CharClass right)
    {
        return static_cast<CharClass>(static_cast<std::uint32_t>(left) | static_cast<std::uint32_t>(right));
    }

    constexpr CharClass operator&(CharClass left, CharClass right)
    {
        return static_cast<CharClass>(static_cast<std::uint32_t>(left) & static_cast<std::uint32_t>(right));
    }

    constexpr bool HasClass(CharClass mask, CharClass member)
    {
        return (mask & member) != CharClass::None;
    }

    struct CharacterSetMap
    {
        static constexpr std::size_t TableSize = 256;

        std::array<CharClass, TableSize> Table{};
        CharClass Above{ CharClass::UNUSED };

        constexpr CharClass ClassOf(std::uint32_t code) const
        {
            return code < TableSize ? Table[code] : Above;
        }

        constexpr bool IsClass(std::uint32_t code, CharClass member) const
        {
            return HasClass(ClassOf(code), member);
        }
    };

    struct DescSetRun
    {
        std::uint32_t First;
        std::uint32_t Count;
        std::uint32_t Base;
    };

    inline constexpr std::uint32_t DescSetUnused = 0xFFFFFFFFu;

    constexpr CharClass BaseSetClass(std::uint32_t code)
    {
        if(code >= 48 && code <= 57) return CharClass::Digit;
        if(code >= 65 && code <= 90) return code == 69 ? (CharClass::UCLetter | CharClass::E) : CharClass::UCLetter;
        if(code >= 97 && code <= 122) return code == 101 ? (CharClass::LCLetter | CharClass::E) : CharClass::LCLetter;
        if((code >= 39 && code <= 41) || (code >= 43 && code <= 47) || code == 58 || code == 61 || code == 63) return CharClass::Special;
        return CharClass::None;
    }

    constexpr void ApplyDescSet(CharacterSetMap& map, const DescSetRun* runs, std::size_t count)
    {
        for(std::size_t run = 0; run < count; ++run)
        {
            for(std::uint32_t i = 0; i < runs[run].Count; ++i)
            {
                const std::uint32_t code = runs[run].First + i;
                if(code < CharacterSetMap::TableSize)
                {
                    map.Table[code] = runs[run].Base == DescSetUnused ? CharClass::UNUSED : BaseSetClass(runs[run].Base + i);
                }
            }
        }
    }

    constexpr void AddFunction(CharacterSetMap& map, CharClass member, std::uint32_t code)
    {
        if(code < CharacterSetMap::TableSize)
        {
            map.Table[code] = map.Table[code] | member;
        }
    }

    struct ShunSet
    {
        static constexpr std::size_t MaxCodes = 64;

        std::array<std::uint32_t, MaxCodes> Codes{};
        std::size_t Count{ 0 };

        constexpr bool IsShunned(std::uint32_t code) const
        {
            for(std::size_t i = 0; i < Count; ++i)
            {
                if(Codes[i] == code) return true;
            }
            return false;
        }
    };

    constexpr ShunSet MakeShunSet(const std::uint32_t* codes, std::size_t count)
    {
        ShunSet set{};
        for(std::size_t i = 0; i < count && set.Count < ShunSet::MaxCodes; ++i)
        {
            set.Codes[set.Count++] = codes[i];
        }
        return set;
    }

}}}//qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_CHARCLASSES
