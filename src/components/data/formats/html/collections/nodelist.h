// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/nodelist.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_NODELIST
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_NODELIST

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class Document;

    enum class NodeListKind
    {
        Children,
        Selector
    };

    class qor_pp_module_interface(QOR_HTML) NodeList
    {
    public:
        NodeList();
        NodeList(Document* owner, Node* anchor);

        std::size_t length() const;
        Node* item(std::size_t index) const;
        Node* operator[] (std::size_t index) const;

    private:
        friend class Document;
        friend class Node;
        friend class Element;
        friend class DocumentFragment;

        NodeList(Document* owner, Node* anchor, NodeListKind kind, const std::u32string& query);

        Document* d_owner;
        Node* d_anchor;
        NodeListKind d_kind;
        std::u32string d_query;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_NODELIST
