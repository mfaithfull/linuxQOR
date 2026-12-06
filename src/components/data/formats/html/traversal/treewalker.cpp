// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/traversal/treewalker.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/model/node.h"
#include "src/components/data/formats/html/traversal/treewalker.h"
#include "src/components/data/formats/html/traversal/traversaldetail.h"

namespace qor { namespace data { namespace html {

    TreeWalker::TreeWalker()
        : d_owner(nullptr),
          d_root(nullptr),
          d_whatToShow(nodeFilterShowAll()),
          d_filter(nullptr),
          d_current(nullptr)
    {
    }

    TreeWalker::TreeWalker(Document* owner, Node* root, std::uint32_t whatToShow, NodeFilter* filter)
        : d_owner(owner),
          d_root(root),
          d_whatToShow(whatToShow),
          d_filter(filter),
          d_current(root)
    {
    }

    Node* TreeWalker::currentNode() const
    {
        return d_current;
    }

    void TreeWalker::currentNode(Node* node)
    {
        if(node == nullptr) throw Serious("html DOM: TreeWalker currentNode must not be null");
        if(d_root == nullptr || !detail::isWithinSubtree(node, d_root)) throw Serious("html DOM: TreeWalker currentNode is outside the subtree");
        if(filterNode(node) != NodeFilter::FilterResult::Accept) throw Serious("html DOM: TreeWalker currentNode is rejected by the filter");
        d_current = node;
    }

    NodeFilter::FilterResult TreeWalker::filterNode(Node* node) const
    {
        return detail::filterNode(node, d_whatToShow, d_filter);
    }

    Node* TreeWalker::parentWithinRoot(Node* node) const
    {
        if(node == nullptr || node == d_root) return nullptr;
        Node* parent = node->parentNode();
        if(parent == nullptr || !detail::isWithinSubtree(parent, d_root)) return nullptr;
        return parent;
    }

    Node* TreeWalker::firstAcceptedInSubtree(Node* node) const
    {
        for(Node* child = detail::firstChildOf(node); child != nullptr; child = child->nextSibling())
        {
            const NodeFilter::FilterResult result = filterNode(child);
            if(result == NodeFilter::FilterResult::Accept) return child;
            if(result == NodeFilter::FilterResult::Skip)
            {
                Node* inner = firstAcceptedInSubtree(child);
                if(inner != nullptr) return inner;
            }
        }
        return nullptr;
    }

    Node* TreeWalker::lastAcceptedInSubtree(Node* node) const
    {
        for(Node* child = detail::lastChildOf(node); child != nullptr; child = child->previousSibling())
        {
            const NodeFilter::FilterResult result = filterNode(child);
            if(result == NodeFilter::FilterResult::Accept)
            {
                Node* inner = lastAcceptedInSubtree(child);
                return inner != nullptr ? inner : child;
            }
            if(result == NodeFilter::FilterResult::Skip)
            {
                Node* inner = lastAcceptedInSubtree(child);
                if(inner != nullptr) return inner;
            }
        }
        return nullptr;
    }

    Node* TreeWalker::firstChild()
    {
        if(d_current == nullptr) return nullptr;
        for(Node* candidate = detail::firstChildOf(d_current); candidate != nullptr; candidate = candidate->nextSibling())
        {
            if(filterNode(candidate) == NodeFilter::FilterResult::Accept) return candidate;
        }
        return nullptr;
    }

    Node* TreeWalker::lastChild()
    {
        if(d_current == nullptr) return nullptr;
        for(Node* candidate = detail::lastChildOf(d_current); candidate != nullptr; candidate = candidate->previousSibling())
        {
            if(filterNode(candidate) == NodeFilter::FilterResult::Accept) return candidate;
        }
        return nullptr;
    }

    Node* TreeWalker::nextSibling()
    {
        if(d_current == nullptr) return nullptr;
        for(Node* candidate = d_current->nextSibling(); candidate != nullptr; candidate = candidate->nextSibling())
        {
            if(filterNode(candidate) == NodeFilter::FilterResult::Accept) return candidate;
        }
        return nullptr;
    }

    Node* TreeWalker::previousSibling()
    {
        if(d_current == nullptr) return nullptr;
        for(Node* candidate = d_current->previousSibling(); candidate != nullptr; candidate = candidate->previousSibling())
        {
            if(filterNode(candidate) == NodeFilter::FilterResult::Accept) return candidate;
        }
        return nullptr;
    }

    Node* TreeWalker::parentNode()
    {
        Node* parent = parentWithinRoot(d_current);
        if(parent == nullptr) return nullptr;
        return filterNode(parent) == NodeFilter::FilterResult::Accept ? parent : nullptr;
    }

    Node* TreeWalker::nextNode()
    {
        if(d_current == nullptr) return nullptr;
        Node* node = d_current;
        Node* inner = firstAcceptedInSubtree(node);
        if(inner != nullptr) return inner;
        while(node != d_root)
        {
            for(Node* sibling = node->nextSibling(); sibling != nullptr; sibling = sibling->nextSibling())
            {
                const NodeFilter::FilterResult result = filterNode(sibling);
                if(result == NodeFilter::FilterResult::Accept) return sibling;
                if(result == NodeFilter::FilterResult::Skip)
                {
                    inner = firstAcceptedInSubtree(sibling);
                    if(inner != nullptr) return inner;
                }
            }
            node = parentWithinRoot(node);
            if(node == nullptr) return nullptr;
        }
        return nullptr;
    }

    Node* TreeWalker::previousNode()
    {
        if(d_current == nullptr) return nullptr;
        Node* node = d_current;
        for(Node* sibling = node->previousSibling(); sibling != nullptr; sibling = sibling->previousSibling())
        {
            const NodeFilter::FilterResult result = filterNode(sibling);
            if(result == NodeFilter::FilterResult::Accept)
            {
                Node* inner = lastAcceptedInSubtree(sibling);
                return inner != nullptr ? inner : sibling;
            }
            if(result == NodeFilter::FilterResult::Skip)
            {
                Node* inner = lastAcceptedInSubtree(sibling);
                if(inner != nullptr) return inner;
            }
        }
        while(node != d_root)
        {
            node = parentWithinRoot(node);
            if(node == nullptr) return nullptr;
            const NodeFilter::FilterResult result = filterNode(node);
            if(result == NodeFilter::FilterResult::Accept) return node;
            if(result == NodeFilter::FilterResult::Skip)
            {
                Node* inner = lastAcceptedInSubtree(node);
                if(inner != nullptr) return inner;
            }
        }
        return nullptr;
    }

}}} //qor::data::html
