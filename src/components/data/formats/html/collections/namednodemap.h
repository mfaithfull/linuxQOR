// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/namednodemap.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_NAMEDNODEMAP
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_NAMEDNODEMAP

#include "src/configuration/configuration.h"

#include <cstddef>
#include <optional>
#include <string>

#include "src/components/data/formats/html/model/attr.h"

namespace qor { namespace data { namespace html {

    class Element;

    class qor_pp_module_interface(QOR_HTML) NamedNodeMap
    {
    public:
        NamedNodeMap();
        explicit NamedNodeMap(Element* element);

        std::size_t length() const;
        Attr item(std::size_t index) const;
        Attr operator[] (std::size_t index) const;
        std::optional<Attr> getNamedItem(const std::u32string& name) const;

    private:
        Element* d_element;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_NAMEDNODEMAP
