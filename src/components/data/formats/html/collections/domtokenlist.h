// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/domtokenlist.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_DOMTOKENLIST
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_DOMTOKENLIST

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>

namespace qor { namespace data { namespace html {

    class Element;

    class qor_pp_module_interface(QOR_HTML) DOMTokenList
    {
    public:
        DOMTokenList();
        explicit DOMTokenList(Element* element);

        std::size_t length() const;
        std::u32string item(std::size_t index) const;
        bool contains(const std::u32string& token) const;
        void add(const std::u32string& token);
        void remove(const std::u32string& token);
        bool toggle(const std::u32string& token);
        bool toggle(const std::u32string& token, bool force);
        bool replace(const std::u32string& oldToken, const std::u32string& newToken);

    private:
        Element* d_element;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_DOMTOKENLIST
