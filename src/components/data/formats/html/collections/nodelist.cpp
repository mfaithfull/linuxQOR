// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/nodelist.md

#include "src/configuration/configuration.h"

#include <utility>
#include <vector>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/css/cssparse.h"
#include "src/components/data/formats/html/collections/nodelist.h"
#include "src/components/data/formats/html/model/document.h"
#include "src/components/data/formats/html/selectors/matcher.h"

namespace qor { namespace data { namespace html {

    NodeList::NodeList()
        : d_owner(nullptr),
          d_anchor(nullptr),
          d_kind(NodeListKind::Children),
          d_selectors(),
          d_collected(false)
    {
    }

    NodeList::NodeList(Document* owner, Node* anchor)
        : d_owner(owner),
          d_anchor(anchor),
          d_kind(NodeListKind::Children),
          d_selectors(),
          d_collected(false)
    {
    }

    NodeList::NodeList(Document* owner, Node* anchor, NodeListKind kind, const std::u32string& query)
        : d_owner(owner),
          d_anchor(anchor),
          d_kind(kind),
          d_selectors(std::make_shared<model::css::SelectorList>(css::parseSelector(query))),
          d_collected(false)
    {
    }

    void NodeList::collect() const
    {
        if(d_collected) return;
        d_collected = true;
        if(d_owner == nullptr || d_anchor == nullptr || d_kind != NodeListKind::Selector) return;
        detail::collectMatches(*d_anchor, *d_selectors, d_matches);
    }

    std::size_t NodeList::length() const
    {
        if(d_owner == nullptr || d_anchor == nullptr) return 0;
        if(d_kind == NodeListKind::Selector)
        {
            collect();
            return d_matches.size();
        }
        return d_anchor->childStorageSize();
    }

    Node* NodeList::item(std::size_t index) const
    {
        if(d_owner == nullptr || d_anchor == nullptr) return nullptr;
        if(d_kind == NodeListKind::Selector)
        {
            collect();
            if(index >= d_matches.size()) return nullptr;
            return d_matches[index];
        }
        const auto* storage = d_anchor->childStorage();
        if(storage == nullptr || index >= storage->size()) return nullptr;
        return d_owner->wrapSgmlNode((*storage)[index], d_anchor, index);
    }

    Node* NodeList::operator[] (std::size_t index) const
    {
        return item(index);
    }

}}} //qor::data::html