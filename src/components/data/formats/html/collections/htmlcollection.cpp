// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/htmlcollection.md

#include "src/configuration/configuration.h"

#include <vector>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/collections/htmlcollection.h"
#include "src/components/data/formats/html/model/document.h"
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

        bool isAsciiSpace(char32_t c)
        {
            return c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == U'\f';
        }

        std::vector<std::u32string> splitTokens(const std::u32string& text)
        {
            std::vector<std::u32string> tokens;
            std::size_t pos = 0;
            while(pos < text.size())
            {
                while(pos < text.size() && isAsciiSpace(text[pos])) ++pos;
                const std::size_t start = pos;
                while(pos < text.size() && !isAsciiSpace(text[pos])) ++pos;
                if(pos > start) tokens.push_back(text.substr(start, pos - start));
            }
            return tokens;
        }

    }

    HTMLCollection::HTMLCollection()
        : d_owner(nullptr),
          d_root(nullptr),
          d_kind(HTMLCollectionKind::All),
          d_name()
    {
    }

    HTMLCollection::HTMLCollection(Document* owner, Node* root, HTMLCollectionKind kind, const std::u32string& name)
        : d_owner(owner),
          d_root(root),
          d_kind(kind),
          d_name(name)
    {
    }

    bool HTMLCollection::matches(const Element* element) const
    {
        switch(d_kind)
        {
        case HTMLCollectionKind::All:
            return true;
        case HTMLCollectionKind::ByTag:
            if(d_name == U"*") return true;
            return asciiEquals(element->nodeName(), d_name);
        case HTMLCollectionKind::ByClass:
        {
            const auto value = element->getAttribute(U"class");
            if(!value.has_value()) return false;
            for(const std::u32string& token : splitTokens(*value))
            {
                if(token == d_name) return true;
            }
            return false;
        }
        }
        return false;
    }

    std::size_t HTMLCollection::countIn(Node* container) const
    {
        std::size_t count = 0;
        const auto* storage = container->childStorage();
        if(storage == nullptr || d_owner == nullptr) return count;
        for(const sgml::Node& node : *storage)
        {
            if(node.Kind != sgml::NodeKind::Element || node.Element == nullptr) continue;
            Element* child = d_owner->wrapElement(node.Element, container);
            if(matches(child)) ++count;
            count += countIn(child);
        }
        return count;
    }

    Element* HTMLCollection::findNth(Node* container, std::size_t& remaining) const
    {
        const auto* storage = container->childStorage();
        if(storage == nullptr || d_owner == nullptr) return nullptr;
        for(const sgml::Node& node : *storage)
        {
            if(node.Kind != sgml::NodeKind::Element || node.Element == nullptr) continue;
            Element* child = d_owner->wrapElement(node.Element, container);
            if(matches(child))
            {
                if(remaining == 0) return child;
                --remaining;
            }
            if(Element* found = findNth(child, remaining)) return found;
        }
        return nullptr;
    }

    std::size_t HTMLCollection::length() const
    {
        if(d_owner == nullptr || d_root == nullptr) return 0;
        return countIn(d_root);
    }

    Element* HTMLCollection::item(std::size_t index) const
    {
        if(d_owner == nullptr || d_root == nullptr) return nullptr;
        std::size_t remaining = index;
        return findNth(d_root, remaining);
    }

    Element* HTMLCollection::operator[] (std::size_t index) const
    {
        return item(index);
    }

}}} //qor::data::html
