// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/delimiters.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_DELIMITERS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_DELIMITERS

#include "src/configuration/configuration.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string_view>

namespace qor { namespace data { namespace sgml {

    enum class DelimiterRole
    {
        AND, COM, CRO, DSC, DSO, DTGC, DTGO, ERO, ETAGO, GRPC, GRPO, LIT, LITA,
        MDC, MDO, MINUS, MSC, NET, OPT, OR, PERO, PIC, PIO, PLUS, REFC, REP,
        RNI, SEQ, STAGO, TAGC, VI
    };

    enum class RecognitionMode
    {
        CON, CXT, DS, GRP, LIT, MD, PI, REF, TAG
    };

    enum class ContextConstraint
    {
        None, GI, ELEM, NMS, DCL, CREF, MSE
    };

    struct Delimiter
    {
        DelimiterRole Role;
        std::string_view String;
        RecognitionMode Mode;
        ContextConstraint Constraint{ ContextConstraint::None };
    };

    struct GeneralDelimiterSet
    {
        static constexpr std::size_t MaxEntries = 32;

        std::array<Delimiter, MaxEntries> Entries{};
        std::size_t Count{ 0 };
    };

    constexpr GeneralDelimiterSet MakeGeneralDelimiterSet(std::initializer_list<Delimiter> entries)
    {
        GeneralDelimiterSet set{};
        for(const Delimiter& entry : entries)
        {
            if(set.Count < GeneralDelimiterSet::MaxEntries)
            {
                set.Entries[set.Count++] = entry;
            }
        }
        return set;
    }

    // ISO 8879 assigns no per-string role names to shortrefs (4.291 is one role);
    // these enumerators are qor_sgml vocabulary for shortref mapping declarations [150].
    enum class ShortRefRole
    {
        SRSC, SRSTC, SRETC, SRCB, SRNB, SRRO, SRRC, SRE, SRS, SRDNM, SRNAME
    };

    struct ShortRefSet
    {
        static constexpr std::size_t MaxEntries = 64;

        std::array<std::string_view, MaxEntries> Strings{};
        std::size_t Count{ 0 };
    };

    constexpr ShortRefSet MakeShortRefSet(std::initializer_list<std::string_view> strings)
    {
        ShortRefSet set{};
        for(std::string_view text : strings)
        {
            if(set.Count < ShortRefSet::MaxEntries)
            {
                set.Strings[set.Count++] = text;
            }
        }
        return set;
    }

}}}//qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_DELIMITERS
