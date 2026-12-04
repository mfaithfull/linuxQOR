// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/element.md

#include "src/configuration/configuration.h"

#include <limits>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/model/attr.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    namespace {

        char32_t asciiLower(char32_t c)
        {
            if(c >= U'A' && c <= U'Z') return c + (U'a' - U'A');
            return c;
        }

        bool asciiEquals(const std::u32string& left, const std::u32string& right)
        {
            if(left.size() != right.size()) return false;
            for(std::size_t i = 0; i < left.size(); ++i)
            {
                if(asciiLower(left[i]) != asciiLower(right[i])) return false;
            }
            return true;
        }

    }

    Element::Element(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : Node(owner, parent)
    {
        d_element = std::move(element);
    }

    NodeType Element::nodeType() const
    {
        return NodeType::Element;
    }

    std::u32string Element::nodeName() const
    {
        return d_element == nullptr ? std::u32string{} : d_element->GI;
    }

    std::optional<std::u32string> Element::nodeValue() const
    {
        return std::nullopt;
    }

    void Element::nodeValue(const std::u32string&)
    {
        throw Serious("html DOM: Element nodeValue is not settable");
    }

    std::size_t Element::findAttributeIndex(const std::u32string& name) const
    {
        if(d_element == nullptr) return std::numeric_limits<std::size_t>::max();
        for(std::size_t i = 0; i < d_element->Attributes.size(); ++i)
        {
            if(asciiEquals(d_element->Attributes[i].Name, name)) return i;
        }
        return std::numeric_limits<std::size_t>::max();
    }

    std::optional<std::u32string> Element::getAttribute(const std::u32string& name) const
    {
        const std::size_t index = findAttributeIndex(name);
        if(index == std::numeric_limits<std::size_t>::max()) return std::nullopt;
        return d_element->Attributes[index].Value;
    }

    void Element::setAttribute(const std::u32string& name, const std::u32string& value)
    {
        if(d_element == nullptr) throw Serious("html DOM: Element has no storage");
        if(name.empty()) throw Serious("html DOM: attribute name must not be empty");

        const std::size_t index = findAttributeIndex(name);
        if(index != std::numeric_limits<std::size_t>::max())
        {
            d_element->Attributes[index].Value = value;
        }
        else
        {
            sgml::DocumentAttribute attribute;
            attribute.Name = name;
            attribute.Value = value;
            d_element->Attributes.push_back(std::move(attribute));
        }
    }

    void Element::removeAttribute(const std::u32string& name)
    {
        if(d_element == nullptr) throw Serious("html DOM: Element has no storage");
        const std::size_t index = findAttributeIndex(name);
        if(index != std::numeric_limits<std::size_t>::max())
        {
            d_element->Attributes.erase(d_element->Attributes.begin() + static_cast<std::ptrdiff_t>(index));
        }
    }

    bool Element::hasAttribute(const std::u32string& name) const
    {
        return findAttributeIndex(name) != std::numeric_limits<std::size_t>::max();
    }

    std::vector<Attr> Element::attributes() const
    {
        std::vector<Attr> result;
        if(d_element == nullptr) return result;
        result.reserve(d_element->Attributes.size());
        for(std::size_t i = 0; i < d_element->Attributes.size(); ++i)
        {
            result.emplace_back(const_cast<Element*>(this), i);
        }
        return result;
    }

    std::vector<sgml::Node>* Element::childStorage()
    {
        return d_element == nullptr ? nullptr : &d_element->Children;
    }

    const std::vector<sgml::Node>* Element::childStorage() const
    {
        return d_element == nullptr ? nullptr : &d_element->Children;
    }

    sgml::Element* Element::elementStorage() const
    {
        return d_element.get();
    }

}}} //qor::data::html
