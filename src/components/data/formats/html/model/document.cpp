// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/document.md

#include "src/configuration/configuration.h"

#include <algorithm>
#include <limits>
#include <memory>
#include <utility>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/elements/elementfactory.h"
#include "src/components/data/formats/html/model/comment.h"
#include "src/components/data/formats/html/model/document.h"
#include "src/components/data/formats/html/model/documentfragment.h"
#include "src/components/data/formats/html/model/documenttype.h"
#include "src/components/data/formats/html/model/element.h"
#include "src/components/data/formats/html/model/processinginstruction.h"
#include "src/components/data/formats/html/model/text.h"
#include "src/components/data/formats/sgml/sgml.h"
#include "src/components/data/formats/sgml/text/utf8.h"

namespace qor { namespace data { namespace html {

    std::unique_ptr<Document> Document::parse(const std::u32string& source)
    {
        sgml::Diagnostic diagnostic;
        auto parsed = sgml::parse(source, sgml::HTML_PROFILE, &diagnostic);
        if(!parsed.has_value())
        {
            throw Serious("html DOM: parse failed at offset " + std::to_string(diagnostic.Offset)
                + ": " + diagnostic.Message);
        }
        return std::make_unique<Document>(std::move(*parsed));
    }

    Document::Document(sgml::Document&& document)
        : Node(this, nullptr),
          d_sgmlDoc(std::move(document))
    {
    }

    Document::~Document() = default;

    NodeType Document::nodeType() const
    {
        return NodeType::Document;
    }

    std::u32string Document::nodeName() const
    {
        return U"#document";
    }

    Document* Document::ownerDocument() const
    {
        return nullptr;
    }

    std::vector<sgml::Node>* Document::childStorage()
    {
        return &d_sgmlDoc.Children;
    }

    const std::vector<sgml::Node>* Document::childStorage() const
    {
        return &d_sgmlDoc.Children;
    }

    Element* Document::documentElement() const
    {
        for(std::size_t i = 0; i < d_sgmlDoc.Children.size(); ++i)
        {
            const sgml::Node& node = d_sgmlDoc.Children[i];
            if(node.Kind == sgml::NodeKind::Element)
            {
                return wrapElement(node.Element, const_cast<Document*>(this));
            }
        }
        return nullptr;
    }

    Node* Document::doctype() const
    {
        for(std::size_t i = 0; i < d_sgmlDoc.Children.size(); ++i)
        {
            const sgml::Node& node = d_sgmlDoc.Children[i];
            if(node.Kind == sgml::NodeKind::Doctype)
            {
                return wrapLeaf(node, const_cast<Document*>(this), i);
            }
        }
        return nullptr;
    }

    Element* Document::createElement(const std::u32string& name) const
    {
        if(name.empty()) throw Serious("html DOM: createElement requires a non-empty GI");
        auto element = std::make_shared<sgml::Element>();
        element->GI = name;
        return wrapElement(element, nullptr);
    }

    Text* Document::createTextNode(const std::u32string& data) const
    {
        sgml::Node node;
        node.Kind = sgml::NodeKind::Text;
        node.Text = data;
        auto wrapper = std::make_unique<Text>(const_cast<Document*>(this), node);
        Text* raw = wrapper.get();
        d_detachedLeaves.push_back(std::move(wrapper));
        return raw;
    }

    Comment* Document::createComment(const std::u32string& data) const
    {
        sgml::Node node;
        node.Kind = sgml::NodeKind::Comment;
        node.Text = data;
        auto wrapper = std::make_unique<Comment>(const_cast<Document*>(this), node);
        Comment* raw = wrapper.get();
        d_detachedLeaves.push_back(std::move(wrapper));
        return raw;
    }

    ProcessingInstruction* Document::createProcessingInstruction(
        const std::u32string& target,
        const std::u32string& data) const
    {
        if(target.empty()) throw Serious("html DOM: createProcessingInstruction requires a target");
        sgml::Node node;
        node.Kind = sgml::NodeKind::PI;
        node.Text = target + (data.empty() ? std::u32string{} : U" " + data);
        auto wrapper = std::make_unique<ProcessingInstruction>(const_cast<Document*>(this), node);
        ProcessingInstruction* raw = wrapper.get();
        d_detachedLeaves.push_back(std::move(wrapper));
        return raw;
    }

    DocumentType* Document::createDocumentType(
        const std::u32string& name,
        const std::u32string& publicId,
        const std::u32string& systemId) const
    {
        if(name.empty()) throw Serious("html DOM: createDocumentType requires a name");
        auto decl = std::make_shared<sgml::DoctypeDecl>();
        decl->Name = name;
        decl->External.IsPublic = !publicId.empty();
        decl->External.PublicId = publicId;
        decl->External.SystemId = systemId;

        sgml::Node node;
        node.Kind = sgml::NodeKind::Doctype;
        node.Doctype = decl;
        auto wrapper = std::make_unique<DocumentType>(const_cast<Document*>(this), node);
        DocumentType* raw = wrapper.get();
        d_detachedLeaves.push_back(std::move(wrapper));
        return raw;
    }

    DocumentFragment* Document::createDocumentFragment() const
    {
        auto fragment = std::make_unique<DocumentFragment>(const_cast<Document*>(this));
        DocumentFragment* raw = fragment.get();
        d_fragments.push_back(std::move(fragment));
        return raw;
    }

    std::u32string Document::serialize(const sgml::EmitOptions& options) const
    {
        sgml::Diagnostic diagnostic;
        auto bytes = sgml::emit(d_sgmlDoc, sgml::HTML_PROFILE, options, &diagnostic);
        if(!bytes.has_value())
        {
            throw Serious("html DOM: serialize failed at offset " + std::to_string(diagnostic.Offset)
                + ": " + diagnostic.Message);
        }
        return sgml::DecodeUtf8(*bytes);
    }

    Node* Document::wrapSgmlNode(const sgml::Node& node, Node* parent, std::size_t index) const
    {
        if(node.Kind == sgml::NodeKind::Element) return wrapElement(node.Element, parent);
        return wrapLeaf(node, parent, index);
    }

    Element* Document::wrapElement(const std::shared_ptr<sgml::Element>& element, Node* parent) const
    {
        if(element == nullptr) throw Serious("html DOM: Element wrapper requires sgml storage");
        auto it = d_elementCache.find(element.get());
        if(it != d_elementCache.end())
        {
            it->second->d_parent = parent;
            return it->second.get();
        }
        auto wrapper = ElementFactory::create(element, const_cast<Document*>(this), parent);
        Element* raw = wrapper.get();
        d_elementCache[element.get()] = std::move(wrapper);
        return raw;
    }

    Node* Document::wrapLeaf(const sgml::Node& node, Node* parent, std::size_t index) const
    {
        const LeafKey key{ parent, index };
        auto it = d_leafCache.find(key);
        if(it != d_leafCache.end()) return it->second.get();

        std::unique_ptr<Node> wrapper;
        switch(node.Kind)
        {
        case sgml::NodeKind::Text:
            wrapper = std::make_unique<Text>(const_cast<Document*>(this), parent, index);
            break;
        case sgml::NodeKind::Comment:
            wrapper = std::make_unique<Comment>(const_cast<Document*>(this), parent, index);
            break;
        case sgml::NodeKind::PI:
            wrapper = std::make_unique<ProcessingInstruction>(const_cast<Document*>(this), parent, index);
            break;
        case sgml::NodeKind::Doctype:
            wrapper = std::make_unique<DocumentType>(const_cast<Document*>(this), parent, index);
            break;
        default:
            throw Serious("html DOM: unsupported sgml leaf node kind");
        }

        Node* raw = wrapper.get();
        d_leafCache.emplace(key, std::move(wrapper));
        return raw;
    }

    void Document::adjustLeafIndices(Node* parent, std::size_t pos, int delta) const
    {
        if(parent == nullptr || delta == 0) return;

        std::vector<std::pair<LeafKey, std::unique_ptr<Node>>> moved;
        for(auto it = d_leafCache.begin(); it != d_leafCache.end();)
        {
            if(it->first.parent == parent && it->first.index >= pos)
            {
                moved.emplace_back(it->first, std::move(it->second));
                it = d_leafCache.erase(it);
            }
            else
            {
                ++it;
            }
        }

        for(auto& entry : moved)
        {
            const std::ptrdiff_t newIndex = static_cast<std::ptrdiff_t>(entry.first.index) + delta;
            if(newIndex < 0) throw Serious("html DOM: leaf index underflow during re-key");
            entry.second->d_index = static_cast<std::size_t>(newIndex);
            d_leafCache.emplace(LeafKey{ parent, static_cast<std::size_t>(newIndex) }, std::move(entry.second));
        }
    }

    void Document::removeLeafWrapperAt(Node* parent, std::size_t index) const
    {
        const LeafKey key{ parent, index };
        auto it = d_leafCache.find(key);
        if(it == d_leafCache.end()) throw Serious("html DOM: leaf wrapper is not cached");

        std::unique_ptr<Node> wrapper = std::move(it->second);
        d_leafCache.erase(it);
        wrapper->d_detached = true;
        wrapper->d_parent = nullptr;
        wrapper->d_index = std::numeric_limits<std::size_t>::max();
        d_detachedLeaves.push_back(std::move(wrapper));

        if(index != std::numeric_limits<std::size_t>::max())
        {
            adjustLeafIndices(parent, index + 1, -1);
        }
    }

    void Document::attachDetachedLeaf(Node* leaf, Node* parent, std::size_t index) const
    {
        if(leaf == nullptr || parent == nullptr) throw Serious("html DOM: attachDetachedLeaf requires a leaf and parent");
        if(leaf->nodeType() == NodeType::Element ||
           leaf->nodeType() == NodeType::Document ||
           leaf->nodeType() == NodeType::DocumentFragment ||
           leaf->nodeType() == NodeType::Attribute)
        {
            throw Serious("html DOM: attachDetachedLeaf requires a character-data or doctype leaf");
        }

        auto it = std::find_if(d_detachedLeaves.begin(), d_detachedLeaves.end(),
            [leaf](const std::unique_ptr<Node>& wrapper) { return wrapper.get() == leaf; });
        if(it == d_detachedLeaves.end()) throw Serious("html DOM: detached leaf wrapper was not found");

        std::unique_ptr<Node> wrapper = std::move(*it);
        d_detachedLeaves.erase(it);

        auto* storage = parent->childStorage();
        if(storage == nullptr) throw Serious("html DOM: parent cannot accept leaf children");
        if(index > storage->size()) throw Serious("html DOM: leaf insertion index is out of range");

        adjustLeafIndices(parent, index, +1);
        storage->insert(storage->begin() + static_cast<std::ptrdiff_t>(index), std::move(wrapper->d_detachedNode));
        wrapper->d_detached = false;
        wrapper->d_parent = parent;
        wrapper->d_index = index;
        d_leafCache[LeafKey{ parent, index }] = std::move(wrapper);
    }

    void Document::insertElementWrapper(Element* element, Node* parent, std::size_t index) const
    {
        if(element == nullptr || element->d_element == nullptr)
        {
            throw Serious("html DOM: insertElementWrapper requires an Element wrapper");
        }
        auto* storage = parent->childStorage();
        if(storage == nullptr) throw Serious("html DOM: parent cannot accept element children");
        if(index > storage->size()) throw Serious("html DOM: element insertion index is out of range");

        adjustLeafIndices(parent, index, +1);
        sgml::Node node;
        node.Kind = sgml::NodeKind::Element;
        node.Element = element->d_element;
        storage->insert(storage->begin() + static_cast<std::ptrdiff_t>(index), std::move(node));
        element->d_parent = parent;
    }

    void Document::removeElementAt(Node* parent, std::size_t index, Element* element) const
    {
        if(element == nullptr) throw Serious("html DOM: removeElementAt requires an Element wrapper");
        auto* storage = parent->childStorage();
        if(storage == nullptr || index >= storage->size())
        {
            throw Serious("html DOM: element removal index is out of range");
        }

        storage->erase(storage->begin() + static_cast<std::ptrdiff_t>(index));
        adjustLeafIndices(parent, index + 1, -1);
        element->d_parent = nullptr;
    }

    void Document::insertFragmentBefore(Node* target, DocumentFragment* fragment, Node* reference) const
    {
        if(target == nullptr || fragment == nullptr) throw Serious("html DOM: insertFragmentBefore requires target and fragment");
        if(target == fragment) throw Serious("html DOM: cannot insert a fragment into itself");
        if(fragment->d_parent != nullptr) throw Serious("html DOM: fragment must be detached before insertion");

        auto* storage = target->childStorage();
        if(storage == nullptr) throw Serious("html DOM: target cannot accept fragment children");

        std::size_t pos = storage->size();
        if(reference != nullptr)
        {
            if(reference->d_parent != target) throw Serious("html DOM: fragment insertion reference is not a child");
            const auto refIndex = target->indexOfChild(reference);
            if(!refIndex.has_value()) throw Serious("html DOM: fragment insertion reference index is invalid");
            pos = *refIndex;
        }

        auto nodes = std::move(fragment->d_children);
        for(std::size_t i = 0; i < nodes.size(); ++i)
        {
            Node* wrapper = wrapSgmlNode(nodes[i], fragment, i);
            if(wrapper->nodeType() == NodeType::Element)
            {
                insertElementWrapper(static_cast<Element*>(wrapper), target, pos);
            }
            else
            {
                if(pos > storage->size()) throw Serious("html DOM: fragment insertion index is out of range");
                adjustLeafIndices(target, pos, +1);
                storage->insert(storage->begin() + static_cast<std::ptrdiff_t>(pos), std::move(nodes[i]));

                const LeafKey oldKey{ fragment, i };
                auto it = d_leafCache.find(oldKey);
                if(it != d_leafCache.end())
                {
                    std::unique_ptr<Node> leafWrapper = std::move(it->second);
                    d_leafCache.erase(it);
                    leafWrapper->d_parent = target;
                    leafWrapper->d_index = pos;
                    d_leafCache[LeafKey{ target, pos }] = std::move(leafWrapper);
                }
            }
            ++pos;
        }

        removeLeafWrappersFor(fragment);
    }

    void Document::removeLeafWrappersFor(Node* parent) const
    {
        for(auto it = d_leafCache.begin(); it != d_leafCache.end();)
        {
            if(it->first.parent == parent) it = d_leafCache.erase(it);
            else ++it;
        }
    }

    Node* Document::createDetachedLeafCopy(const sgml::Node& node) const
    {
        std::unique_ptr<Node> wrapper;
        switch(node.Kind)
        {
        case sgml::NodeKind::Text:
            wrapper = std::make_unique<Text>(const_cast<Document*>(this), node);
            break;
        case sgml::NodeKind::Comment:
            wrapper = std::make_unique<Comment>(const_cast<Document*>(this), node);
            break;
        case sgml::NodeKind::PI:
            wrapper = std::make_unique<ProcessingInstruction>(const_cast<Document*>(this), node);
            break;
        case sgml::NodeKind::Doctype:
            wrapper = std::make_unique<DocumentType>(const_cast<Document*>(this), node);
            break;
        default:
            throw Serious("html DOM: cannot clone this sgml leaf node kind");
        }

        Node* raw = wrapper.get();
        d_detachedLeaves.push_back(std::move(wrapper));
        return raw;
    }

    Node* Document::cloneNodeFor(const Node* node, bool deep) const
    {
        if(node == nullptr) throw Serious("html DOM: cloneNodeFor requires a node");

        switch(node->nodeType())
        {
        case NodeType::Element:
        {
            const Element* element = static_cast<const Element*>(node);
            if(element->d_element == nullptr) throw Serious("html DOM: Element clone requires storage");
            auto clone = cloneSgmlElement(*element->d_element, deep);
            return wrapElement(clone, nullptr);
        }
        case NodeType::Text:
        case NodeType::Comment:
        case NodeType::ProcessingInstruction:
        case NodeType::DocumentType:
        {
            const sgml::Node* sgmlNode = node->constSgmlNode();
            if(sgmlNode == nullptr) throw Serious("html DOM: leaf clone requires storage");
            return createDetachedLeafCopy(*sgmlNode);
        }
        case NodeType::DocumentFragment:
        {
            const DocumentFragment* fragment = static_cast<const DocumentFragment*>(node);
            DocumentFragment* clone = createDocumentFragment();
            if(deep)
            {
                for(const sgml::Node& child : fragment->d_children)
                {
                    if(child.Kind == sgml::NodeKind::Element && child.Element != nullptr)
                    {
                        sgml::Node nodeCopy;
                        nodeCopy.Kind = sgml::NodeKind::Element;
                        nodeCopy.Element = cloneSgmlElement(*child.Element, true);
                        clone->d_children.push_back(std::move(nodeCopy));
                    }
                    else
                    {
                        clone->d_children.push_back(child);
                    }
                }
            }
            return clone;
        }
        default:
            throw Serious("html DOM: cannot clone this node type");
        }
    }

    std::shared_ptr<sgml::Element> Document::cloneSgmlElement(const sgml::Element& source, bool deep) const
    {
        auto clone = std::make_shared<sgml::Element>();
        clone->GI = source.GI;
        clone->Attributes = source.Attributes;
        if(deep)
        {
            for(const sgml::Node& child : source.Children)
            {
                if(child.Kind == sgml::NodeKind::Element)
                {
                    if(child.Element != nullptr)
                    {
                        sgml::Node nodeCopy;
                        nodeCopy.Kind = sgml::NodeKind::Element;
                        nodeCopy.Element = cloneSgmlElement(*child.Element, true);
                        clone->Children.push_back(std::move(nodeCopy));
                    }
                }
                else
                {
                    sgml::Node nodeCopy;
                    nodeCopy.Kind = child.Kind;
                    nodeCopy.Text = child.Text;
                    if(child.Doctype != nullptr)
                    {
                        nodeCopy.Doctype = std::make_shared<sgml::DoctypeDecl>(*child.Doctype);
                    }
                    clone->Children.push_back(std::move(nodeCopy));
                }
            }
        }
        return clone;
    }

}}} //qor::data::html
