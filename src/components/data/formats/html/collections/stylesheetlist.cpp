// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/stylesheetlist.md

#include "src/configuration/configuration.h"

#include "src/components/data/formats/html/collections/stylesheetlist.h"
#include "src/components/data/formats/html/css/cssstylesheet.h"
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

    }

    StyleSheetList::StyleSheetList()
        : d_owner(nullptr)
    {
    }

    StyleSheetList::StyleSheetList(Document* owner)
        : d_owner(owner)
    {
    }

    bool StyleSheetList::isStyleElement(const Element* element) const
    {
        return element != nullptr && asciiEquals(element->nodeName(), U"style");
    }

    std::size_t StyleSheetList::countIn(Node* container) const
    {
        std::size_t count = 0;
        const auto* storage = container->childStorage();
        if(storage == nullptr || d_owner == nullptr) return count;
        for(const sgml::Node& node : *storage)
        {
            if(node.Kind != sgml::NodeKind::Element || node.Element == nullptr) continue;
            Element* child = d_owner->wrapElement(node.Element, container);
            if(isStyleElement(child)) ++count;
            count += countIn(child);
        }
        return count;
    }

    CSSStyleSheet* StyleSheetList::findNth(Node* container, std::size_t& remaining) const
    {
        const auto* storage = container->childStorage();
        if(storage == nullptr || d_owner == nullptr) return nullptr;
        for(const sgml::Node& node : *storage)
        {
            if(node.Kind != sgml::NodeKind::Element || node.Element == nullptr) continue;
            Element* child = d_owner->wrapElement(node.Element, container);
            if(isStyleElement(child))
            {
                if(remaining == 0) return d_owner->styleSheetFor(child);
                --remaining;
            }
            if(CSSStyleSheet* found = findNth(child, remaining)) return found;
        }
        return nullptr;
    }

    std::size_t StyleSheetList::length() const
    {
        if(d_owner == nullptr) return 0;
        return countIn(d_owner);
    }

    CSSStyleSheet* StyleSheetList::item(std::size_t index) const
    {
        if(d_owner == nullptr) return nullptr;
        std::size_t remaining = index;
        return findNth(d_owner, remaining);
    }

    CSSStyleSheet* StyleSheetList::operator[] (std::size_t index) const
    {
        return item(index);
    }

}}} //qor::data::html
