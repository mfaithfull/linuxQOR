// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/traversal/nodeiterator.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_NODEITERATOR
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_NODEITERATOR

#include "src/configuration/configuration.h"

#include <cstdint>

#include "src/components/data/formats/html/traversal/nodefilter.h"

namespace qor { namespace data { namespace html {

    class Document;
    class Node;

    class qor_pp_module_interface(QOR_HTML) NodeIterator
    {
    public:
        NodeIterator();
        NodeIterator(Document* owner, Node* root, std::uint32_t whatToShow = nodeFilterShowAll(), NodeFilter* filter = nullptr);

        Node* nextNode();
        Node* previousNode();
        void detach();

    private:
        Document* d_owner;
        Node* d_root;
        std::uint32_t d_whatToShow;
        NodeFilter* d_filter;
        Node* d_reference;
        bool d_beforeReference;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_NODEITERATOR
