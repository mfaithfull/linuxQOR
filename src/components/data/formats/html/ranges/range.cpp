// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/ranges/range.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/model/comment.h"
#include "src/components/data/formats/html/model/document.h"
#include "src/components/data/formats/html/model/documentfragment.h"
#include "src/components/data/formats/html/model/processinginstruction.h"
#include "src/components/data/formats/html/model/text.h"
#include "src/components/data/formats/html/ranges/range.h"

namespace qor { namespace data { namespace html {

    Range::Range(Document* owner, Node* startContainer, std::size_t startOffset,
                 Node* endContainer, std::size_t endOffset)
        : d_owner(owner),
          d_start{ startContainer, startOffset },
          d_end{ endContainer, endOffset }
    {
        if(d_owner == nullptr) throw Serious("html DOM: Range requires an owner document");
        validatePoint(d_start);
        validatePoint(d_end);
        if(comparePoints(d_end.container, d_end.offset, d_start.container, d_start.offset) < 0) d_start = d_end;
    }

    bool Range::isCharacterData(Node* node)
    {
        return node != nullptr && (node->nodeType() == NodeType::Text ||
                                   node->nodeType() == NodeType::Comment ||
                                   node->nodeType() == NodeType::ProcessingInstruction);
    }

    sgml::NodeKind Range::kindOf(Node* node)
    {
        switch(node->nodeType())
        {
        case NodeType::Text: return sgml::NodeKind::Text;
        case NodeType::Comment: return sgml::NodeKind::Comment;
        case NodeType::ProcessingInstruction: return sgml::NodeKind::PI;
        case NodeType::DocumentType: return sgml::NodeKind::Doctype;
        default: throw Serious("html DOM: not a character-data node");
        }
    }

    void Range::validatePoint(const Point& point) const
    {
        if(point.container == nullptr) throw Serious("html DOM: Range point requires a container");
        if(point.container != d_owner && point.container->ownerDocument() != d_owner)
        {
            throw Serious("html DOM: Range point is in a different document");
        }
        if(isCharacterData(point.container))
        {
            const auto value = point.container->nodeValue();
            const std::size_t length = value.has_value() ? value->size() : 0;
            if(point.offset > length) throw Serious("html DOM: Range offset is out of range");
        }
        else
        {
            auto* storage = d_owner->childStorageOf(point.container);
            if(storage == nullptr) throw Serious("html DOM: Range container cannot have children");
            if(point.offset > storage->size()) throw Serious("html DOM: Range offset is out of range");
        }
    }

    std::vector<Node*> Range::ancestorChain(Node* node)
    {
        std::vector<Node*> chain;
        for(Node* current = node; current != nullptr; current = current->parentNode())
        {
            chain.push_back(current);
        }
        return chain;
    }

    Node* Range::branchUnder(Node* ancestor, Node* node)
    {
        for(Node* current = node; current != nullptr; current = current->parentNode())
        {
            if(current->parentNode() == ancestor) return current;
        }
        return nullptr;
    }

    Node* Range::commonAncestorOf(Node* a, Node* b) const
    {
        const std::vector<Node*> chainA = ancestorChain(a);
        const std::vector<Node*> chainB = ancestorChain(b);
        std::size_t i = chainA.size();
        std::size_t j = chainB.size();
        Node* common = nullptr;
        while(i > 0 && j > 0 && chainA[i - 1] == chainB[j - 1])
        {
            common = chainA[i - 1];
            --i;
            --j;
        }
        return common;
    }

    int Range::comparePoints(Node* a, std::size_t ao, Node* b, std::size_t bo) const
    {
        if(a == b) return ao < bo ? -1 : (ao > bo ? 1 : 0);
        Node* common = commonAncestorOf(a, b);
        if(common == nullptr) throw Serious("html DOM: Range points are in different trees");
        if(common == a)
        {
            Node* branch = branchUnder(common, b);
            const auto index = common->indexOfChild(branch);
            if(!index.has_value()) throw Serious("html DOM: Range point branch is invalid");
            if(ao < *index) return -1;
            if(ao > *index) return 1;
            return (b == branch && bo == 0) ? 0 : -1;
        }
        if(common == b)
        {
            Node* branch = branchUnder(common, a);
            const auto index = common->indexOfChild(branch);
            if(!index.has_value()) throw Serious("html DOM: Range point branch is invalid");
            if(*index < bo) return -1;
            if(*index > bo) return 1;
            return (a == branch && ao == 0) ? 0 : 1;
        }
        const auto indexA = common->indexOfChild(branchUnder(common, a));
        const auto indexB = common->indexOfChild(branchUnder(common, b));
        if(!indexA.has_value() || !indexB.has_value()) throw Serious("html DOM: Range point branches are invalid");
        return *indexA < *indexB ? -1 : (*indexA > *indexB ? 1 : 0);
    }

    Node* Range::startContainer() const { validatePoint(d_start); return d_start.container; }
    std::size_t Range::startOffset() const { validatePoint(d_start); return d_start.offset; }
    Node* Range::endContainer() const { validatePoint(d_end); return d_end.container; }
    std::size_t Range::endOffset() const { validatePoint(d_end); return d_end.offset; }

    void Range::setStart(Node* container, std::size_t offset)
    {
        const Point point{ container, offset };
        validatePoint(point);
        if(comparePoints(point.container, point.offset, d_end.container, d_end.offset) > 0) d_end = point;
        d_start = point;
    }

    void Range::setEnd(Node* container, std::size_t offset)
    {
        const Point point{ container, offset };
        validatePoint(point);
        if(comparePoints(d_start.container, d_start.offset, point.container, point.offset) > 0) d_start = point;
        d_end = point;
    }

    void Range::selectNode(Node* node)
    {
        if(node == nullptr) throw Serious("html DOM: selectNode requires a node");
        Node* parent = node->parentNode();
        if(parent == nullptr) throw Serious("html DOM: selectNode requires a child node");
        const auto index = parent->indexOfChild(node);
        if(!index.has_value()) throw Serious("html DOM: selectNode node index is invalid");
        setStart(parent, *index);
        setEnd(parent, *index + 1);
    }

    void Range::selectNodeContents(Node* node)
    {
        if(node == nullptr) throw Serious("html DOM: selectNodeContents requires a node");
        validatePoint(Point{ node, 0 });
        std::size_t count = 0;
        if(isCharacterData(node))
        {
            const auto value = node->nodeValue();
            count = value.has_value() ? value->size() : 0;
        }
        else
        {
            auto* storage = d_owner->childStorageOf(node);
            count = storage == nullptr ? 0 : storage->size();
        }
        setStart(node, 0);
        setEnd(node, count);
    }

    void Range::collapse(bool toStart)
    {
        if(toStart) d_end = d_start;
        else d_start = d_end;
    }

    bool Range::collapsed() const
    {
        return comparePoints(d_start.container, d_start.offset, d_end.container, d_end.offset) == 0;
    }

    Node* Range::commonAncestorContainer() const
    {
        return commonAncestorOf(d_start.container, d_end.container);
    }

    int Range::compareBoundaryPoints(CompareHow how, const Range& other) const
    {
        if(other.d_owner != d_owner) throw Serious("html DOM: compareBoundaryPoints ranges must share a document");
        const Point* point1;
        const Point* point2;
        switch(how)
        {
        case CompareHow::StartToStart: point1 = &d_start; point2 = &other.d_start; break;
        case CompareHow::StartToEnd: point1 = &other.d_start; point2 = &d_end; break;
        case CompareHow::EndToStart: point1 = &other.d_end; point2 = &d_start; break;
        default: point1 = &d_end; point2 = &other.d_end; break;
        }
        return comparePoints(point1->container, point1->offset, point2->container, point2->offset);
    }

    int Range::comparePoint(Node* node, std::size_t offset) const
    {
        validatePoint(Point{ node, offset });
        if(comparePoints(node, offset, d_start.container, d_start.offset) < 0) return -1;
        if(comparePoints(node, offset, d_end.container, d_end.offset) > 0) return 1;
        return 0;
    }

    bool Range::isPointInRange(Node* node, std::size_t offset) const
    {
        return comparePoint(node, offset) == 0;
    }

    bool Range::intersectsNode(Node* node) const
    {
        if(node == nullptr) throw Serious("html DOM: intersectsNode requires a node");
        if(node != d_owner && node->ownerDocument() != d_owner) return false;
        Node* parent = node->parentNode();
        if(parent == nullptr) return false;
        const auto index = parent->indexOfChild(node);
        if(!index.has_value()) return false;
        if(comparePoints(parent, *index, d_end.container, d_end.offset) > 0) return false;
        if(comparePoints(parent, *index + 1, d_start.container, d_start.offset) < 0) return false;
        return true;
    }

    Range* Range::cloneRange() const
    {
        Range* clone = d_owner->createRange();
        clone->d_start = d_start;
        clone->d_end = d_end;
        return clone;
    }

    void Range::detach()
    {
        d_start = Point{ d_owner, 0 };
        d_end = Point{ d_owner, 0 };

        std::vector<std::unique_ptr<Range>>& ranges = d_owner->d_ranges;
        for(auto it = ranges.begin(); it != ranges.end(); ++it)
        {
            if(it->get() == this)
            {
                ranges.erase(it);
                break;
            }
        }
    }

    namespace {

        std::u32string nodeData(Node* node)
        {
            const auto value = node->nodeValue();
            return value.has_value() ? *value : std::u32string{};
        }

    }

    void Range::deleteContents()
    {
        if(collapsed()) return;

        if(d_start.container == d_end.container)
        {
            Node* container = d_start.container;
            if(isCharacterData(container))
            {
                const std::u32string data = nodeData(container);
                container->nodeValue(data.substr(0, d_start.offset) + data.substr(d_end.offset));
            }
            else
            {
                //snapshot once: removal from the tail keeps the remaining
                //snapshot entries valid (A26).
                const std::vector<Node*> kids = container->childNodesSnapshot();
                for(std::size_t i = d_end.offset; i > d_start.offset; --i)
                {
                    container->removeChild(kids[i - 1]);
                }
            }
            return;
        }

        Node* common = commonAncestorContainer();
        Node* branchStart = d_start.container == common ? nullptr : branchUnder(common, d_start.container);
        Node* branchEnd = d_end.container == common ? nullptr : branchUnder(common, d_end.container);

        if(d_start.container != common)
        {
            if(isCharacterData(d_start.container))
            {
                d_start.container->nodeValue(nodeData(d_start.container).substr(0, d_start.offset));
            }
            else
            {
                auto* storage = d_owner->childStorageOf(d_start.container);
                const std::size_t count = storage == nullptr ? 0 : storage->size();
                const std::vector<Node*> kids = d_start.container->childNodesSnapshot();
                for(std::size_t i = count; i > d_start.offset; --i)
                {
                    d_start.container->removeChild(kids[i - 1]);
                }
            }
        }
        if(d_end.container != common)
        {
            if(isCharacterData(d_end.container))
            {
                d_end.container->nodeValue(nodeData(d_end.container).substr(d_end.offset));
            }
            else
            {
                //snapshot once: removal does not shift snapshot entries (A26).
                const std::vector<Node*> kids = d_end.container->childNodesSnapshot();
                for(std::size_t i = 0; i < d_end.offset && i < kids.size(); ++i)
                {
                    d_end.container->removeChild(kids[i]);
                }
            }
        }

        std::size_t lo = branchStart != nullptr ? *common->indexOfChild(branchStart) + 1 : d_start.offset;
        std::size_t hi = branchEnd != nullptr ? *common->indexOfChild(branchEnd) : d_end.offset;
        const std::vector<Node*> kids = common->childNodesSnapshot();
        for(std::size_t i = hi; i > lo; --i)
        {
            common->removeChild(kids[i - 1]);
        }
    }

    DocumentFragment* Range::extractContents()
    {
        DocumentFragment* fragment = d_owner->createDocumentFragment();
        if(collapsed()) return fragment;
        auto& out = d_owner->fragmentChildrenOf(fragment);

        if(d_start.container == d_end.container)
        {
            Node* container = d_start.container;
            if(isCharacterData(container))
            {
                const std::u32string data = nodeData(container);
                sgml::Node copy;
                copy.Kind = kindOf(container);
                copy.Text = data.substr(d_start.offset, d_end.offset - d_start.offset);
                out.push_back(std::move(copy));
                container->nodeValue(data.substr(0, d_start.offset) + data.substr(d_end.offset));
            }
            else
            {
                //snapshot once: removal does not shift snapshot entries (A26).
                const std::vector<Node*> kids = container->childNodesSnapshot();
                for(std::size_t i = d_start.offset; i < d_end.offset && i < kids.size(); ++i)
                {
                    Node* child = kids[i];
                    out.push_back(d_owner->sgmlCopyOf(child));
                    container->removeChild(child);
                }
            }
            collapse(true);
            return fragment;
        }

        Node* common = commonAncestorContainer();
        Node* branchStart = d_start.container == common ? nullptr : branchUnder(common, d_start.container);
        Node* branchEnd = d_end.container == common ? nullptr : branchUnder(common, d_end.container);

        if(d_start.container != common)
        {
            if(isCharacterData(d_start.container))
            {
                const std::u32string data = nodeData(d_start.container);
                sgml::Node copy;
                copy.Kind = kindOf(d_start.container);
                copy.Text = data.substr(d_start.offset);
                out.push_back(std::move(copy));
                d_start.container->nodeValue(data.substr(0, d_start.offset));
            }
            else
            {
                auto* storage = d_owner->childStorageOf(d_start.container);
                const std::size_t count = storage == nullptr ? 0 : storage->size();
                //snapshot once: removal does not shift snapshot entries (A26).
                const std::vector<Node*> kids = d_start.container->childNodesSnapshot();
                for(std::size_t i = d_start.offset; i < count && i < kids.size(); ++i)
                {
                    Node* child = kids[i];
                    out.push_back(d_owner->sgmlCopyOf(child));
                    d_start.container->removeChild(child);
                }
            }
        }

        std::size_t lo = branchStart != nullptr ? *common->indexOfChild(branchStart) + 1 : d_start.offset;
        std::size_t hi = branchEnd != nullptr ? *common->indexOfChild(branchEnd) : d_end.offset;
        //snapshot once: removal does not shift snapshot entries (A26).
        const std::vector<Node*> kids = common->childNodesSnapshot();
        for(std::size_t i = lo; i < hi && i < kids.size(); ++i)
        {
            Node* child = kids[i];
            out.push_back(d_owner->sgmlCopyOf(child));
            common->removeChild(child);
        }

        if(d_end.container != common)
        {
            if(isCharacterData(d_end.container))
            {
                const std::u32string data = nodeData(d_end.container);
                sgml::Node copy;
                copy.Kind = kindOf(d_end.container);
                copy.Text = data.substr(0, d_end.offset);
                out.push_back(std::move(copy));
                d_end.container->nodeValue(data.substr(d_end.offset));
            }
            else
            {
                //snapshot once: removal does not shift snapshot entries (A26).
                const std::vector<Node*> kids = d_end.container->childNodesSnapshot();
                for(std::size_t i = 0; i < d_end.offset && i < kids.size(); ++i)
                {
                    Node* child = kids[i];
                    out.push_back(d_owner->sgmlCopyOf(child));
                    d_end.container->removeChild(child);
                }
            }
        }

        collapse(true);
        return fragment;
    }

    DocumentFragment* Range::cloneContents()
    {
        DocumentFragment* fragment = d_owner->createDocumentFragment();
        if(collapsed()) return fragment;
        auto& out = d_owner->fragmentChildrenOf(fragment);

        if(d_start.container == d_end.container)
        {
            Node* container = d_start.container;
            if(isCharacterData(container))
            {
                sgml::Node copy;
                copy.Kind = kindOf(container);
                copy.Text = nodeData(container).substr(d_start.offset, d_end.offset - d_start.offset);
                out.push_back(std::move(copy));
            }
            else
            {
                std::vector<Node*> kids = container->childNodesSnapshot();
                for(std::size_t i = d_start.offset; i < d_end.offset && i < kids.size(); ++i)
                {
                    out.push_back(d_owner->deepCopyOf(kids[i]));
                }
            }
            return fragment;
        }

        Node* common = commonAncestorContainer();
        Node* branchStart = d_start.container == common ? nullptr : branchUnder(common, d_start.container);
        Node* branchEnd = d_end.container == common ? nullptr : branchUnder(common, d_end.container);

        if(d_start.container != common)
        {
            if(isCharacterData(d_start.container))
            {
                sgml::Node copy;
                copy.Kind = kindOf(d_start.container);
                copy.Text = nodeData(d_start.container).substr(d_start.offset);
                out.push_back(std::move(copy));
            }
            else
            {
                std::vector<Node*> kids = d_start.container->childNodesSnapshot();
                for(std::size_t i = d_start.offset; i < kids.size(); ++i)
                {
                    out.push_back(d_owner->deepCopyOf(kids[i]));
                }
            }
        }

        std::size_t lo = branchStart != nullptr ? *common->indexOfChild(branchStart) + 1 : d_start.offset;
        std::size_t hi = branchEnd != nullptr ? *common->indexOfChild(branchEnd) : d_end.offset;
        std::vector<Node*> kids = common->childNodesSnapshot();
        for(std::size_t i = lo; i < hi && i < kids.size(); ++i)
        {
            out.push_back(d_owner->deepCopyOf(kids[i]));
        }

        if(d_end.container != common)
        {
            if(isCharacterData(d_end.container))
            {
                sgml::Node copy;
                copy.Kind = kindOf(d_end.container);
                copy.Text = nodeData(d_end.container).substr(0, d_end.offset);
                out.push_back(std::move(copy));
            }
            else
            {
                std::vector<Node*> endKids = d_end.container->childNodesSnapshot();
                for(std::size_t i = 0; i < d_end.offset && i < endKids.size(); ++i)
                {
                    out.push_back(d_owner->deepCopyOf(endKids[i]));
                }
            }
        }

        return fragment;
    }

    void Range::insertNode(Node* node)
    {
        if(node == nullptr) throw Serious("html DOM: insertNode requires a node");
        if(node->nodeType() == NodeType::Document) throw Serious("html DOM: insertNode cannot insert a Document");
        if(node != d_owner && node->ownerDocument() != d_owner)
        {
            throw Serious("html DOM: insertNode requires a node from the range document");
        }
        validatePoint(d_start);

        const bool wasCollapsed = collapsed();

        std::vector<Node*> inserted;
        if(node->nodeType() == NodeType::DocumentFragment) inserted = node->childNodesSnapshot();
        else inserted.push_back(node);

        Node* reference = nullptr;
        Node* parent = nullptr;

        if(isCharacterData(d_start.container))
        {
            Node* container = d_start.container;
            const std::u32string data = nodeData(container);
            const std::u32string tail = data.substr(d_start.offset);
            container->nodeValue(data.substr(0, d_start.offset));

            if(!tail.empty())
            {
                switch(container->nodeType())
                {
                case NodeType::Text:
                    reference = d_owner->createTextNode(tail);
                    break;
                case NodeType::Comment:
                    reference = d_owner->createComment(tail);
                    break;
                default:
                    {
                        const auto split = detail::splitProcessingInstruction(tail);
                        reference = d_owner->createProcessingInstruction(split.first, split.second);
                    }
                    break;
                }
            }

            parent = container->parentNode();
            if(parent == nullptr) throw Serious("html DOM: insertNode container must be attached");

            if(d_end.container == container && d_end.offset > d_start.offset)
            {
                d_end = Point{ reference, d_end.offset - d_start.offset };
            }

            if(reference != nullptr) parent->insertBefore(reference, container->nextSibling());
            parent->insertBefore(node, reference);
        }
        else
        {
            parent = d_start.container;
            std::vector<Node*> kids = parent->childNodesSnapshot();
            reference = d_start.offset < kids.size() ? kids[d_start.offset] : nullptr;
            if(node == reference) reference = node->nextSibling();
            parent->insertBefore(node, reference);
        }

        if(wasCollapsed)
        {
            std::size_t newOffset = parent->childNodesSnapshot().size();
            if(!inserted.empty())
            {
                const auto lastIndex = parent->indexOfChild(inserted.back());
                if(lastIndex.has_value()) newOffset = *lastIndex + 1;
            }
            else if(reference != nullptr)
            {
                const auto refIndex = parent->indexOfChild(reference);
                if(refIndex.has_value()) newOffset = *refIndex;
            }
            d_end = Point{ parent, newOffset };
        }
    }

    void Range::surroundContents(Node* newParent)
    {
        if(newParent == nullptr || newParent->nodeType() != NodeType::Element)
        {
            throw Serious("html DOM: surroundContents requires an Element");
        }
        if(newParent->parentNode() != nullptr)
        {
            throw Serious("html DOM: surroundContents requires a detached new parent");
        }
        if(collapsed())
        {
            insertNode(newParent);
            return;
        }
        Node* common = commonAncestorContainer();
        if(!isCharacterData(d_start.container) && d_start.container != common)
        {
            throw Serious("html DOM: surroundContents partially selects a non-text node");
        }
        if(!isCharacterData(d_end.container) && d_end.container != common)
        {
            throw Serious("html DOM: surroundContents partially selects a non-text node");
        }

        DocumentFragment* fragment = extractContents();
        for(Node* child : fragment->childNodesSnapshot())
        {
            newParent->appendChild(child);
        }
        insertNode(newParent);
    }

}}} //qor::data::html
