// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/concretesyntax.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_CONCRETESYNTAX
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_CONCRETESYNTAX

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string_view>

#include "src/components/data/formats/sgml/config/charclasses.h"
#include "src/components/data/formats/sgml/config/delimiters.h"
#include "src/components/data/formats/sgml/config/features.h"
#include "src/components/data/formats/sgml/config/naming.h"
#include "src/components/data/formats/sgml/config/quantities.h"

namespace qor { namespace data { namespace sgml {

    enum class SyntaxScope
    {
        Document, Instance
    };

    struct ConcreteSyntax
    {
        ShunSet Shunned;
        CharacterSetMap SyntaxReference;
        NamingRules Naming;
        GeneralDelimiterSet GeneralDelimiters;
        ShortRefSet ShortRefs;
        ReservedNameSet ReservedNames;
        QuantitySet Quantities;
        CapacitySet Capacities;
        FeatureUse Features;
        SyntaxScope Scope{ SyntaxScope::Document };
        std::string_view AppInfo{ "NONE" };
        bool HtmlRawText{ false };

        constexpr bool Validate() const
        {
            for(std::size_t i = 0; i < GeneralDelimiters.Count; ++i)
            {
                for(std::size_t j = i + 1; j < GeneralDelimiters.Count; ++j)
                {
                    if(GeneralDelimiters.Entries[i].Role == GeneralDelimiters.Entries[j].Role) return false;
                }
            }
            for(std::size_t i = 0; i < ShortRefs.Count; ++i)
            {
                if(ShortRefs.Strings[i].empty()) return false;
                for(std::size_t j = i + 1; j < ShortRefs.Count; ++j)
                {
                    if(ShortRefs.Strings[i] == ShortRefs.Strings[j]) return false;
                }
            }
            for(std::size_t i = 0; i < QuantitySet::EntryCount; ++i)
            {
                if(Quantities.Values[i] <= 0) return false;
            }
            for(std::size_t i = 0; i < CapacitySet::EntryCount; ++i)
            {
                if(Capacities.Values[i] <= 0) return false;
            }
            return true;
        }
    };

}}}//qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_CONCRETESYNTAX
