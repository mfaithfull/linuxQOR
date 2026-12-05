// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/node.md

#include "src/configuration/configuration.h"

#include <limits>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/collections/nodelist.h"
#include "src/components/data/formats/html/model/document.h"
#include "src/components/data/formats/html/model/documentfragment.h"
#include "src/components/data/formats/html/model/element.h"
#include "src/components/data/formats/html/model/node.h"
#include "src/components/data/formats/html/model/text.h"

namespace qor { namespace data { namespace html {

    Node::Node(Document* owner, Node* parent)
        : d_owner(owner),
          d_parent(parent),
          d_element(nullptr),
          d_index(std::numeric_limits<std::size_t>::max()),
          d_detached(false)
    {
    }

    Node::Node(const Node& other)
        : d_owner(other.d_owner),
          d_parent(other.d_parent),
          d_element(other.d_element),
          d_index(other.d_index),
          d_detached(other.d_detached),
          d_detachedNode(other.d_detachedNode)
    {
    }

    Node::Node(Node&& other) noexcept
        : d_owner(other.d_owner),
          d_parent(other.d_parent),
          d_element(std::move(other.d_element)),
          d_index(other.d_index),
          d_detached(other.d_detached),
          d_detachedNode(std::move(other.d_detachedNode))
    {
    }

    Node& Node::operator = (const Node& other)
    {
        if(this != &other)
        {
            d_owner = other.d_owner;
            d_parent = other.d_parent;
            d_element = other.d_element;
            d_index = other.d_index;
            d_detached = other.d_detached;
            d_detachedNode = other.d_detachedNode;
        }
        return *this;
    }

    Node& Node::operator = (Node&& other) noexcept
    {
        if(this != &other)
        {
            d_owner = other.d_owner;
            d_parent = other.d_parent;
            d_element = std::move(other.d_element);
            d_index = other.d_index;
            d_detached = other.d_detached;
            d_detachedNode = std::move(other.d_detachedNode);
        }
        return *this;
    }

    Node::~Node() = default;

    std::u32string Node::nodeName() const
    {
        switch(nodeType())
        {
        case NodeType::Text:
            return U"#text";
        case NodeType::Comment:
            return U"#comment";
        case NodeType::ProcessingInstruction:
            if(const sgml::Node* node = constSgmlNode())
            {
                return detail::splitProcessingInstruction(node->Text).first;
            }
            return U"";
        case NodeType::Document:
            return U"#document";
        case NodeType::DocumentType:
            return U"";
        case NodeType::DocumentFragment:
            return U"#document-fragment";
        default:
            return U"";
        }
    }

    std::optional<std::u32string> Node::nodeValue() const
    {
        switch(nodeType())
        {
        case NodeType::Text:
        case NodeType::Comment:
            if(const sgml::Node* node = constSgmlNode()) return node->Text;
            break;
        case NodeType::ProcessingInstruction:
            if(const sgml::Node* node = constSgmlNode())
            {
                return detail::splitProcessingInstruction(node->Text).second;
            }
            break;
        default:
            break;
        }
        return std::nullopt;
    }

    void Node::nodeValue(const std::u32string& value)
    {
        switch(nodeType())
        {
        case NodeType::Text:
        case NodeType::Comment:
            if(sgml::Node* node = mutableSgmlNode()) node->Text = value;
            return;
        case NodeType::ProcessingInstruction:
            if(sgml::Node* node = mutableSgmlNode())
            {
                const std::u32string target = detail::splitProcessingInstruction(node->Text).first;
                node->Text = target + (value.empty() ? std::u32string{} : U" " + value);
            }
            return;
        default:
            throw Serious("html DOM: nodeValue is not settable for this node type");
        }
    }

    namespace {

        void appendDescendantText(const std::vector<sgml::Node>& nodes, std::u32string& result)
        {
            for(const sgml::Node& node : nodes)
            {
                if(node.Kind == sgml::NodeKind::Text) result += node.Text;
                else if(node.Kind == sgml::NodeKind::Element && node.Element != nullptr)
                {
                    appendDescendantText(node.Element->Children, result);
                }
            }
        }

    }

    std::u32string Node::textContent() const
    {
        switch(nodeType())
        {
        case NodeType::Text:
        case NodeType::Comment:
        case NodeType::ProcessingInstruction:
            {
                const auto value = nodeValue();
                return value.has_value() ? *value : std::u32string{};
            }
        case NodeType::Element:
        case NodeType::Document:
        case NodeType::DocumentFragment:
            {
                std::u32string result;
                const auto* storage = childStorage();
                if(storage != nullptr) appendDescendantText(*storage, result);
                return result;
            }
        default:
            return std::u32string{};
        }
    }

    void Node::textContent(const std::u32string& text)
    {
        switch(nodeType())
        {
        case NodeType::Text:
        case NodeType::Comment:
        case NodeType::ProcessingInstruction:
            nodeValue(text);
            return;
        case NodeType::Element:
        case NodeType::DocumentFragment:
            {
                for(Node* child : childNodesSnapshot()) removeChild(child);
                if(!text.empty() && d_owner != nullptr) appendChild(d_owner->createTextNode(text));
                return;
            }
        default:
            throw Serious("html DOM: textContent is not settable for this node type");
        }
    }

    Node* Node::parentNode() const
    {
        return d_parent;
    }

    Element* Node::parentElement() const
    {
        if(d_parent != nullptr && d_parent->nodeType() == NodeType::Element)
        {
            return static_cast<Element*>(d_parent);
        }
        return nullptr;
    }

    Node* Node::previousSibling() const
    {
        if(d_parent == nullptr) return nullptr;
        const auto index = d_parent->indexOfChild(const_cast<Node*>(this));
        if(!index.has_value()) return nullptr;
        const auto* storage = d_parent->childStorage();
        if(storage == nullptr || *index == 0) return nullptr;
        return d_owner->wrapSgmlNode((*storage)[*index - 1], d_parent, *index - 1);
    }

    Node* Node::nextSibling() const
    {
        if(d_parent == nullptr) return nullptr;
        const auto index = d_parent->indexOfChild(const_cast<Node*>(this));
        if(!index.has_value()) return nullptr;
        const auto* storage = d_parent->childStorage();
        if(storage == nullptr || *index + 1 >= storage->size()) return nullptr;
        return d_owner->wrapSgmlNode((*storage)[*index + 1], d_parent, *index + 1);
    }

    NodeList Node::childNodes() const
    {
        return NodeList(d_owner, const_cast<Node*>(this));
    }

    std::vector<Node*> Node::childNodesSnapshot() const
    {
        std::vector<Node*> result;
        const auto* storage = childStorage();
        if(storage == nullptr || d_owner == nullptr) return result;
        result.reserve(storage->size());
        for(std::size_t i = 0; i < storage->size(); ++i)
        {
            result.push_back(d_owner->wrapSgmlNode((*storage)[i], const_cast<Node*>(this), i));
        }
        return result;
    }

    Node* Node::appendChild(Node* child)
    {
        return insertBefore(child, nullptr);
    }

    Node* Node::insertBefore(Node* child, Node* reference)
    {
        if(child == nullptr) throw Serious("html DOM: insertBefore requires a child");
        if(d_owner == nullptr || child->d_owner != d_owner)
        {
            throw Serious("html DOM: insertBefore requires same-document nodes");
        }
        if(child == this || isAncestor(child))
        {
            throw Serious("html DOM: insertBefore would create a cycle");
        }
        if(child->nodeType() == NodeType::Document || child->nodeType() == NodeType::Attribute)
        {
            throw Serious("html DOM: insertBefore cannot insert this node type");
        }

        auto* storage = childStorage();
        if(storage == nullptr) throw Serious("html DOM: insertBefore target cannot have children");

        std::size_t insertPos = storage->size();
        if(reference != nullptr)
        {
            if(reference->d_parent != this) throw Serious("html DOM: insertBefore reference is not a child");
            const auto refIndex = indexOfChild(reference);
            if(!refIndex.has_value()) throw Serious("html DOM: insertBefore reference index is invalid");
            insertPos = *refIndex;
        }

        if(child->nodeType() == NodeType::DocumentFragment)
        {
            if(child->d_parent != nullptr) throw Serious("html DOM: insertBefore fragment must be detached");
            d_owner->insertFragmentBefore(this, static_cast<DocumentFragment*>(child), reference);
            return child;
        }

        if(child->d_parent != nullptr)
        {
            if(child->d_parent == this)
            {
                const auto childIndex = indexOfChild(child);
                if(!childIndex.has_value()) throw Serious("html DOM: insertBefore child index is invalid");
                if(reference != nullptr && *childIndex == insertPos)
                {
                    throw Serious("html DOM: insertBefore cannot insert a child before itself");
                }
                if(reference != nullptr && *childIndex < insertPos) --insertPos;
                removeChild(child);
            }
            else
            {
                child->d_parent->removeChild(child);
            }
        }

        if(child->nodeType() == NodeType::Element)
        {
            d_owner->insertElementWrapper(static_cast<Element*>(child), this, insertPos);
        }
        else
        {
            d_owner->attachDetachedLeaf(child, this, insertPos);
        }
        return child;
    }

    Node* Node::removeChild(Node* child)
    {
        if(child == nullptr || child->d_parent != this)
        {
            throw Serious("html DOM: removeChild requires a child of this node");
        }
        const auto index = indexOfChild(child);
        if(!index.has_value()) throw Serious("html DOM: removeChild child index is invalid");

        auto* storage = childStorage();
        if(storage == nullptr) throw Serious("html DOM: removeChild target cannot have children");

        if(child->nodeType() == NodeType::Element)
        {
            d_owner->removeElementAt(this, *index, static_cast<Element*>(child));
        }
        else if(child->nodeType() == NodeType::Text ||
                child->nodeType() == NodeType::Comment ||
                child->nodeType() == NodeType::ProcessingInstruction ||
                child->nodeType() == NodeType::DocumentType)
        {
            d_owner->removeLeafWrapperAt(this, *index);
            storage->erase(storage->begin() + static_cast<std::ptrdiff_t>(*index));
        }
        else
        {
            throw Serious("html DOM: removeChild cannot remove this node type");
        }
        return child;
    }

    Node* Node::replaceChild(Node* newChild, Node* oldChild)
    {
        if(oldChild == nullptr || oldChild->d_parent != this)
        {
            throw Serious("html DOM: replaceChild requires a child of this node");
        }
        if(newChild == nullptr) throw Serious("html DOM: replaceChild requires a new child");
        if(newChild == oldChild) return oldChild;

        insertBefore(newChild, oldChild);
        removeChild(oldChild);
        return oldChild;
    }

    Node* Node::cloneNode(bool deep) const
    {
        if(d_owner == nullptr) throw Serious("html DOM: cloneNode requires an owner document");
        return d_owner->cloneNodeFor(this, deep);
    }

    Document* Node::ownerDocument() const
    {
        return d_owner;
    }

    std::optional<std::size_t> Node::indexOfChild(Node* child) const
    {
        if(child == nullptr || child->d_parent != this) return std::nullopt;
        const auto* storage = childStorage();
        if(storage == nullptr) return std::nullopt;

        if(child->d_element != nullptr)
        {
            for(std::size_t i = 0; i < storage->size(); ++i)
            {
                const sgml::Node& node = (*storage)[i];
                if(node.Kind == sgml::NodeKind::Element && node.Element != nullptr &&
                   node.Element.get() == child->d_element.get())
                {
                    return i;
                }
            }
            return std::nullopt;
        }

        if(child->d_detached) return std::nullopt;
        if(child->d_index < storage->size()) return child->d_index;
        return std::nullopt;
    }

    std::vector<sgml::Node>* Node::childStorage()
    {
        return nullptr;
    }

    const std::vector<sgml::Node>* Node::childStorage() const
    {
        return nullptr;
    }

    sgml::Node* Node::mutableSgmlNode()
    {
        if(d_detached) return &d_detachedNode;
        if(d_parent == nullptr) return nullptr;
        auto* storage = d_parent->childStorage();
        if(storage == nullptr || d_index >= storage->size()) return nullptr;
        return &(*storage)[d_index];
    }

    const sgml::Node* Node::constSgmlNode() const
    {
        if(d_detached) return &d_detachedNode;
        if(d_parent == nullptr) return nullptr;
        const auto* storage = d_parent->childStorage();
        if(storage == nullptr || d_index >= storage->size()) return nullptr;
        return &(*storage)[d_index];
    }

    std::size_t Node::childStorageSize() const
    {
        const auto* storage = childStorage();
        return storage == nullptr ? 0 : storage->size();
    }

    bool Node::isAncestor(Node* node) const
    {
        for(Node* parent = node == nullptr ? nullptr : node->d_parent;
            parent != nullptr;
            parent = parent->d_parent)
        {
            if(parent == this) return true;
        }
        return false;
    }

    bool Node::dispatchEvent(Event& event)
    {
        std::vector<Node*> path;
        for(Node* current = this; current != nullptr; current = current->parentNode())
        {
            path.push_back(current);
        }

        event.setTarget(this);

        for(std::size_t i = path.size(); i > 1; --i)
        {
            Node* node = path[i - 1];
            event.setCurrentTarget(node);
            event.setPhase(EventPhase::Capturing);
            if(EventSignal* holder = node->findSignal(event.type()))
            {
                qor::activate(*holder, &EventSignal::fire, event);
            }
            if(event.propagationStopped()) return !event.defaultPrevented();
        }

        event.setCurrentTarget(this);
        event.setPhase(EventPhase::AtTarget);
        if(EventSignal* holder = findSignal(event.type()))
        {
            qor::activate(*holder, &EventSignal::fire, event);
        }
        if(event.propagationStopped()) return !event.defaultPrevented();

        if(event.bubbles())
        {
            for(std::size_t i = 1; i < path.size(); ++i)
            {
                Node* node = path[i];
                event.setCurrentTarget(node);
                event.setPhase(EventPhase::Bubbling);
                if(EventSignal* holder = node->findSignal(event.type()))
                {
                    qor::activate(*holder, &EventSignal::fire, event);
                }
                if(event.propagationStopped()) return !event.defaultPrevented();
            }
        }

        return !event.defaultPrevented();
    }

}}} //qor::data::html
