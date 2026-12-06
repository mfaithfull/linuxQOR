// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/traversal/treewalker.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_TREEWALKER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_TREEWALKER

#include "src/configuration/configuration.h"

#include <cstdint>

#include "src/components/data/formats/html/traversal/nodefilter.h"

namespace qor { namespace data { namespace html {

    class Document;
    class Node;

    class qor_pp_module_interface(QOR_HTML) TreeWalker
    {
    public:
        TreeWalker();
        TreeWalker(Document* owner, Node* root, std::uint32_t whatToShow = nodeFilterShowAll(), NodeFilter* filter = nullptr);

        Node* currentNode() const;
        void currentNode(Node* node);

        Node* firstChild();
        Node* lastChild();
        Node* nextSibling();
        Node* previousSibling();
        Node* parentNode();
        Node* nextNode();
        Node* previousNode();

    private:
        NodeFilter::FilterResult filterNode(Node* node) const;
        Node* parentWithinRoot(Node* node) const;
        Node* firstAcceptedInSubtree(Node* node) const;
        Node* lastAcceptedInSubtree(Node* node) const;

        Document* d_owner;
        Node* d_root;
        std::uint32_t d_whatToShow;
        NodeFilter* d_filter;
        Node* d_current;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_TREEWALKER
