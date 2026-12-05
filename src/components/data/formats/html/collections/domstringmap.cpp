// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/domstringmap.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/collections/domstringmap.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    namespace {

        bool isAsciiSpace(char32_t c)
        {
            return c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == U'\f';
        }

        std::u32string attributeName(const std::u32string& name)
        {
            if(name.empty()) throw Serious("html DOM: dataset name must not be empty");
            for(char32_t c : name)
            {
                if(isAsciiSpace(c) || c == U'/') throw Serious("html DOM: dataset name is not a valid attribute name");
            }
            std::u32string attribute = U"data-";
            for(std::size_t i = 0; i < name.size(); ++i)
            {
                const char32_t c = name[i];
                if(c >= U'A' && c <= U'Z')
                {
                    attribute.push_back(U'-');
                    attribute.push_back(c + (U'a' - U'A'));
                }
                else
                {
                    attribute.push_back(c);
                }
            }
            return attribute;
        }

    }

    DOMStringMap::DOMStringMap()
        : d_element(nullptr)
    {
    }

    DOMStringMap::DOMStringMap(Element* element)
        : d_element(element)
    {
    }

    bool DOMStringMap::has(const std::u32string& name) const
    {
        if(d_element == nullptr) return false;
        return d_element->hasAttribute(attributeName(name));
    }

    std::optional<std::u32string> DOMStringMap::get(const std::u32string& name) const
    {
        if(d_element == nullptr) return std::nullopt;
        return d_element->getAttribute(attributeName(name));
    }

    void DOMStringMap::set(const std::u32string& name, const std::u32string& value)
    {
        if(d_element == nullptr) throw Serious("html DOM: DOMStringMap has no element");
        d_element->setAttribute(attributeName(name), value);
    }

    void DOMStringMap::remove(const std::u32string& name)
    {
        if(d_element == nullptr) throw Serious("html DOM: DOMStringMap has no element");
        d_element->removeAttribute(attributeName(name));
    }

}}} //qor::data::html
