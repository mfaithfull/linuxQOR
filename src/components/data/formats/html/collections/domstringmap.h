// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/domstringmap.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_DOMSTRINGMAP
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_DOMSTRINGMAP

#include "src/configuration/configuration.h"

#include <optional>
#include <string>

namespace qor { namespace data { namespace html {

    class Element;

    class qor_pp_module_interface(QOR_HTML) DOMStringMap
    {
    public:
        DOMStringMap();
        explicit DOMStringMap(Element* element);

        bool has(const std::u32string& name) const;
        std::optional<std::u32string> get(const std::u32string& name) const;
        void set(const std::u32string& name, const std::u32string& value);
        void remove(const std::u32string& name);

    private:
        Element* d_element;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_DOMSTRINGMAP
