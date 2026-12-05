// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/namednodemap.md

#include "src/configuration/configuration.h"

#include <limits>

#include "src/components/data/formats/html/collections/namednodemap.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    NamedNodeMap::NamedNodeMap()
        : d_element(nullptr)
    {
    }

    NamedNodeMap::NamedNodeMap(Element* element)
        : d_element(element)
    {
    }

    std::size_t NamedNodeMap::length() const
    {
        if(d_element == nullptr) return 0;
        const sgml::Element* element = d_element->elementStorage();
        return element == nullptr ? 0 : element->Attributes.size();
    }

    Attr NamedNodeMap::item(std::size_t index) const
    {
        if(d_element == nullptr || index >= length())
        {
            return Attr(nullptr, std::numeric_limits<std::size_t>::max());
        }
        return Attr(d_element, index);
    }

    Attr NamedNodeMap::operator[] (std::size_t index) const
    {
        return item(index);
    }

    std::optional<Attr> NamedNodeMap::getNamedItem(const std::u32string& name) const
    {
        if(d_element == nullptr) return std::nullopt;
        const std::size_t index = d_element->findAttributeIndex(name);
        if(index == std::numeric_limits<std::size_t>::max()) return std::nullopt;
        return Attr(d_element, index);
    }

}}} //qor::data::html
