// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/document.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENT

#include "src/configuration/configuration.h"

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "src/components/data/formats/html/collections/nodelist.h"
#include "src/components/data/formats/html/collections/stylesheetlist.h"
#include "src/components/data/formats/html/model/node.h"
#include "src/components/data/formats/html/ranges/selection.h"
#include "src/components/data/formats/sgml/emit/emitoptions.h"
#include "src/components/data/formats/sgml/model/document.h"

namespace qor { namespace data { namespace html {

    class Comment;
    class CSSStyleSheet;
    class DocumentFragment;
    class HTMLCollection;
    class DocumentType;
    class Element;
    class ProcessingInstruction;
    class Range;
    class StyleSheetList;
    class Text;

    struct LeafKey
    {
        const Node* parent;
        std::size_t index;

        bool operator == (const LeafKey& other) const
        {
            return parent == other.parent && index == other.index;
        }
    };

    struct LeafKeyHash
    {
        std::size_t operator()(const LeafKey& key) const
        {
            const std::size_t h1 = std::hash<const void*>()(key.parent);
            const std::size_t h2 = std::hash<std::size_t>()(key.index);
            return h1 ^ (h2 + 0x9e3779b97f4a7c15ull + (h1 << 6) + (h1 >> 2));
        }
    };

    class qor_pp_module_interface(QOR_HTML) Document : public Node
    {
    public:
        static std::unique_ptr<Document> parse(const std::u32string& source);

        explicit Document(sgml::Document&& document);
        ~Document() override;

        Document(const Document&) = delete;
        Document(Document&&) = delete;
        Document& operator = (const Document&) = delete;
        Document& operator = (Document&&) = delete;

        NodeType nodeType() const override;
        std::u32string nodeName() const override;
        Document* ownerDocument() const override;

        Element* documentElement() const;
        Node* doctype() const;

        Element* createElement(const std::u32string& name) const;
        Text* createTextNode(const std::u32string& data) const;
        Comment* createComment(const std::u32string& data) const;
        ProcessingInstruction* createProcessingInstruction(
            const std::u32string& target,
            const std::u32string& data) const;
        DocumentType* createDocumentType(
            const std::u32string& name,
            const std::u32string& publicId,
            const std::u32string& systemId) const;
        DocumentFragment* createDocumentFragment() const;
        DocumentFragment* parseFragment(const std::u32string& markup) const;

        Range* createRange();
        Selection& getSelection();

        HTMLCollection getElementsByTagName(const std::u32string& name) const;
        HTMLCollection getElementsByClassName(const std::u32string& name) const;

        //D145: live view over the <style> elements in document order.
        StyleSheetList styleSheets() const;

        Element* querySelector(const std::u32string& selector) const;
        NodeList querySelectorAll(const std::u32string& selector) const;

        std::u32string serialize(const sgml::EmitOptions& options = sgml::EmitOptions{}) const;

    protected:
        std::vector<sgml::Node>* childStorage() override;
        const std::vector<sgml::Node>* childStorage() const override;

    private:
        friend class Node;
        friend class NodeList;
        friend class HTMLCollection;
        friend class StyleSheetList;
        friend class Element;
        friend class DocumentFragment;
        friend class Range;

        std::u32string serializeSubtree(const std::vector<sgml::Node>& nodes) const;

        Node* wrapSgmlNode(const sgml::Node& node, Node* parent, std::size_t index) const;
        Element* wrapElement(const std::shared_ptr<sgml::Element>& element, Node* parent) const;
        Node* wrapLeaf(const sgml::Node& node, Node* parent, std::size_t index) const;

        //D145 identity cache: one CSSStyleSheet wrapper per <style> element.
        CSSStyleSheet* styleSheetFor(Element* element) const;

        void adjustLeafIndices(Node* parent, std::size_t pos, int delta) const;
        void removeLeafWrapperAt(Node* parent, std::size_t index) const;
        void attachDetachedLeaf(Node* leaf, Node* parent, std::size_t index) const;
        void insertElementWrapper(Element* element, Node* parent, std::size_t index) const;
        void removeElementAt(Node* parent, std::size_t index, Element* element) const;
        void insertFragmentBefore(Node* target, DocumentFragment* fragment, Node* reference) const;
        void removeLeafWrappersFor(Node* parent) const;

        Node* createDetachedLeafCopy(const sgml::Node& node) const;
        Node* cloneNodeFor(const Node* node, bool deep) const;
        std::shared_ptr<sgml::Element> cloneSgmlElement(const sgml::Element& source, bool deep) const;

        std::vector<sgml::Node>* childStorageOf(Node* node) const;
        sgml::Node sgmlCopyOf(const Node* node) const;
        sgml::Node deepCopyOf(const Node* node) const;
        std::vector<sgml::Node>& fragmentChildrenOf(DocumentFragment* fragment) const;

        sgml::Document d_sgmlDoc;
        mutable std::unordered_map<const sgml::Element*, std::unique_ptr<Element>> d_elementCache;
        mutable std::unordered_map<const sgml::Element*, std::unique_ptr<CSSStyleSheet>> d_styleSheetCache;
        mutable std::unordered_map<LeafKey, std::unique_ptr<Node>, LeafKeyHash> d_leafCache;
        mutable std::vector<std::unique_ptr<Node>> d_detachedLeaves;
        mutable std::vector<std::unique_ptr<DocumentFragment>> d_fragments;
        std::vector<std::unique_ptr<Range>> d_ranges;
        Selection d_selection;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENT
