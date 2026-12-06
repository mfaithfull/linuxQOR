// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/traversal/nodeiterator.md

#include "src/configuration/configuration.h"

#include "src/components/data/formats/html/model/node.h"
#include "src/components/data/formats/html/traversal/nodeiterator.h"
#include "src/components/data/formats/html/traversal/traversaldetail.h"

namespace qor { namespace data { namespace html {

    NodeIterator::NodeIterator()
        : d_owner(nullptr),
          d_root(nullptr),
          d_whatToShow(nodeFilterShowAll()),
          d_filter(nullptr),
          d_reference(nullptr),
          d_beforeReference(true)
    {
    }

    NodeIterator::NodeIterator(Document* owner, Node* root, std::uint32_t whatToShow, NodeFilter* filter)
        : d_owner(owner),
          d_root(root),
          d_whatToShow(whatToShow),
          d_filter(filter),
          d_reference(nullptr),
          d_beforeReference(true)
    {
    }

    Node* NodeIterator::nextNode()
    {
        if(d_root == nullptr) return nullptr;
        Node* candidate;
        if(d_reference == nullptr) candidate = d_root;
        else if(d_beforeReference) candidate = d_reference;
        else candidate = detail::nextInDocumentOrder(d_reference, d_root);
        while(candidate != nullptr)
        {
            if(detail::filterNode(candidate, d_whatToShow, d_filter) == NodeFilter::FilterResult::Accept)
            {
                d_reference = candidate;
                d_beforeReference = false;
                return candidate;
            }
            candidate = detail::nextInDocumentOrder(candidate, d_root);
        }
        return nullptr;
    }

    Node* NodeIterator::previousNode()
    {
        if(d_root == nullptr) return nullptr;
        Node* candidate;
        if(d_reference == nullptr) candidate = detail::lastDescendantOf(d_root);
        else if(d_beforeReference) candidate = detail::previousInDocumentOrder(d_reference, d_root);
        else candidate = d_reference;
        while(candidate != nullptr)
        {
            if(detail::filterNode(candidate, d_whatToShow, d_filter) == NodeFilter::FilterResult::Accept)
            {
                d_reference = candidate;
                d_beforeReference = true;
                return candidate;
            }
            candidate = detail::previousInDocumentOrder(candidate, d_root);
        }
        return nullptr;
    }

    void NodeIterator::detach()
    {
    }

}}} //qor::data::html
