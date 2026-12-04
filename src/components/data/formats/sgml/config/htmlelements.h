// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/htmlelements.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_HTMLELEMENTS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_HTMLELEMENTS

#include "src/configuration/configuration.h"

#include <array>
#include <string>

#include "src/components/data/formats/sgml/dtd/dtdmodel.h"

namespace qor { namespace data { namespace sgml {

    inline const ElementDecl* HtmlRawTextDecl(const std::u32string& gi)
    {
        static const std::array<ElementDecl, 4> decls = []
        {
            std::array<ElementDecl, 4> table;
            table[0].Gi = U"script";
            table[0].Content = ElementDecl::DeclContent::RcData;
            table[1].Gi = U"style";
            table[1].Content = ElementDecl::DeclContent::RcData;
            table[2].Gi = U"title";
            table[2].Content = ElementDecl::DeclContent::CData;
            table[3].Gi = U"textarea";
            table[3].Content = ElementDecl::DeclContent::CData;
            return table;
        }();
        for(const ElementDecl& decl : decls)
        {
            if(decl.Gi.size() != gi.size()) continue;
            bool same = true;
            for(std::size_t i = 0; i < gi.size(); ++i)
            {
                char32_t b = gi[i];
                if(b >= U'A' && b <= U'Z') b += 32;
                if(decl.Gi[i] != b) { same = false; break; }
            }
            if(same) return &decl;
        }
        return nullptr;
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_HTMLELEMENTS
