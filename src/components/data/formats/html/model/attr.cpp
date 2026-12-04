// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/attr.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/model/attr.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    Attr::Attr(Element* element, std::size_t index)
        : Node(element == nullptr ? nullptr : element->ownerDocument(), nullptr),
          d_element(element),
          d_index(index)
    {
    }

    Attr::Attr(const Attr& other)
        : Node(other),
          d_element(other.d_element),
          d_index(other.d_index)
    {
    }

    Attr::Attr(Attr&& other) noexcept
        : Node(std::move(other)),
          d_element(other.d_element),
          d_index(other.d_index)
    {
    }

    Attr& Attr::operator = (const Attr& other)
    {
        if(this != &other)
        {
            Node::operator = (other);
            d_element = other.d_element;
            d_index = other.d_index;
        }
        return *this;
    }

    Attr& Attr::operator = (Attr&& other) noexcept
    {
        if(this != &other)
        {
            Node::operator = (std::move(other));
            d_element = other.d_element;
            d_index = other.d_index;
        }
        return *this;
    }

    NodeType Attr::nodeType() const
    {
        return NodeType::Attribute;
    }

    std::u32string Attr::nodeName() const
    {
        return name();
    }

    std::optional<std::u32string> Attr::nodeValue() const
    {
        return value();
    }

    void Attr::nodeValue(const std::u32string& value)
    {
        this->value(value);
    }

    std::u32string Attr::name() const
    {
        sgml::DocumentAttribute* attribute = this->attribute();
        return attribute == nullptr ? std::u32string{} : attribute->Name;
    }

    std::u32string Attr::value() const
    {
        sgml::DocumentAttribute* attribute = this->attribute();
        return attribute == nullptr ? std::u32string{} : attribute->Value;
    }

    void Attr::value(const std::u32string& value)
    {
        sgml::DocumentAttribute* attribute = this->attribute();
        if(attribute == nullptr) throw Serious("html DOM: Attr view is no longer valid");
        attribute->Value = value;
    }

    bool Attr::specified() const
    {
        return attribute() != nullptr;
    }

    Element* Attr::ownerElement() const
    {
        return d_element;
    }

    std::vector<sgml::Node>* Attr::childStorage()
    {
        return nullptr;
    }

    const std::vector<sgml::Node>* Attr::childStorage() const
    {
        return nullptr;
    }

    sgml::DocumentAttribute* Attr::attribute() const
    {
        if(d_element == nullptr) return nullptr;
        sgml::Element* element = d_element->elementStorage();
        if(element == nullptr || d_index >= element->Attributes.size()) return nullptr;
        return &element->Attributes[d_index];
    }

}}} //qor::data::html
