// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/traversal/traversaldetail.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_TRAVERSALDETAIL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_TRAVERSALDETAIL

#include "src/configuration/configuration.h"

#include <cstdint>
#include <vector>

#include "src/components/data/formats/html/traversal/nodefilter.h"

namespace qor { namespace data { namespace html {

    class Node;

    namespace detail {

        inline NodeFilter::FilterResult filterNode(Node* node, std::uint32_t whatToShow, NodeFilter* filter)
        {
            if((whatToShow & (1u << static_cast<std::uint32_t>(node->nodeType()))) == 0) return NodeFilter::FilterResult::Skip;
            if(filter == nullptr) return NodeFilter::FilterResult::Accept;
            return filter->accept(node);
        }

        inline Node* firstChildOf(Node* node)
        {
            const std::vector<Node*> children = node->childNodesSnapshot();
            return children.empty() ? nullptr : children.front();
        }

        inline Node* lastChildOf(Node* node)
        {
            const std::vector<Node*> children = node->childNodesSnapshot();
            return children.empty() ? nullptr : children.back();
        }

        inline Node* lastDescendantOf(Node* node)
        {
            Node* current = node;
            for(;;)
            {
                Node* child = lastChildOf(current);
                if(child == nullptr) return current;
                current = child;
            }
        }

        inline Node* nextInDocumentOrder(Node* node, Node* root)
        {
            Node* child = firstChildOf(node);
            if(child != nullptr) return child;
            Node* current = node;
            while(current != root)
            {
                Node* sibling = current->nextSibling();
                if(sibling != nullptr) return sibling;
                current = current->parentNode();
                if(current == nullptr) return nullptr;
            }
            return nullptr;
        }

        inline bool isWithinSubtree(Node* node, Node* root)
        {
            for(Node* current = node; current != nullptr; current = current->parentNode())
            {
                if(current == root) return true;
            }
            return false;
        }

        inline Node* previousInDocumentOrder(Node* node, Node* root)
        {
            if(node == root) return nullptr;
            Node* sibling = node->previousSibling();
            if(sibling != nullptr) return lastDescendantOf(sibling);
            Node* parent = node->parentNode();
            if(parent == nullptr || !isWithinSubtree(parent, root)) return nullptr;
            return parent;
        }

    }

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_TRAVERSALDETAIL
