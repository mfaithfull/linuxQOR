// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/node.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_NODE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_NODE

#include "src/configuration/configuration.h"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "src/components/data/formats/html/events/eventtarget.h"
#include "src/components/data/formats/sgml/model/document.h"

namespace qor { namespace data { namespace html {

    class Document;
    class Element;
    class HTMLCollection;
    class NodeList;

    enum class NodeType
    {
        Element = 1,
        Attribute = 2,
        Text = 3,
        Comment = 8,
        Document = 9,
        DocumentType = 10,
        DocumentFragment = 11,
        ProcessingInstruction = 7
    };

    namespace detail {

        inline bool isProcessingInstructionSpace(char32_t c)
        {
            return c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == U'\f';
        }

        inline std::pair<std::u32string, std::u32string> splitProcessingInstruction(const std::u32string& text)
        {
            std::size_t pos = 0;
            while(pos < text.size() && isProcessingInstructionSpace(text[pos])) ++pos;
            const std::size_t targetStart = pos;
            while(pos < text.size() && !isProcessingInstructionSpace(text[pos])) ++pos;
            const std::u32string target = text.substr(targetStart, pos - targetStart);
            while(pos < text.size() && isProcessingInstructionSpace(text[pos])) ++pos;
            return { target, text.substr(pos) };
        }

    }

    class qor_pp_module_interface(QOR_HTML) Node : public EventTarget
    {
    public:
        virtual ~Node();

        virtual NodeType nodeType() const = 0;
        virtual std::u32string nodeName() const;
        virtual std::optional<std::u32string> nodeValue() const;
        virtual void nodeValue(const std::u32string& value);

        std::u32string textContent() const;
        void textContent(const std::u32string& text);

        Node* parentNode() const;
        Element* parentElement() const;
        Node* previousSibling() const;
        Node* nextSibling() const;
        NodeList childNodes() const;
        std::vector<Node*> childNodesSnapshot() const;

        Node* appendChild(Node* child);
        Node* insertBefore(Node* child, Node* reference);
        Node* removeChild(Node* child);
        Node* replaceChild(Node* newChild, Node* oldChild);
        Node* cloneNode(bool deep) const;

        virtual Document* ownerDocument() const;
        std::optional<std::size_t> indexOfChild(Node* child) const;

        bool dispatchEvent(Event& event) override;

    protected:
        friend class Document;
        friend class NodeList;
        friend class HTMLCollection;
        friend class StyleSheetList;

        Node(Document* owner, Node* parent);
        Node(const Node& other);
        Node(Node&& other) noexcept;
        Node& operator = (const Node& other);
        Node& operator = (Node&& other) noexcept;

        virtual std::vector<sgml::Node>* childStorage();
        virtual const std::vector<sgml::Node>* childStorage() const;

        sgml::Node* mutableSgmlNode();
        const sgml::Node* constSgmlNode() const;
        std::size_t childStorageSize() const;
        bool isAncestor(Node* node) const;

        Document* d_owner;
        Node* d_parent;
        std::shared_ptr<sgml::Element> d_element;
        std::size_t d_index;
        bool d_detached;
        sgml::Node d_detachedNode;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_NODE
