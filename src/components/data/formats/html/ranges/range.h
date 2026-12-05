// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/ranges/range.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_RANGES_RANGE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_RANGES_RANGE

#include "src/configuration/configuration.h"

#include <cstddef>
#include <vector>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class Document;
    class DocumentFragment;

    class qor_pp_module_interface(QOR_HTML) Range
    {
    public:
        enum class CompareHow { StartToStart, StartToEnd, EndToStart, EndToEnd };

        Range(Document* owner, Node* startContainer, std::size_t startOffset,
              Node* endContainer, std::size_t endOffset);

        Node* startContainer() const;
        std::size_t startOffset() const;
        Node* endContainer() const;
        std::size_t endOffset() const;

        void setStart(Node* container, std::size_t offset);
        void setEnd(Node* container, std::size_t offset);
        void selectNode(Node* node);
        void selectNodeContents(Node* node);
        void collapse(bool toStart);

        bool collapsed() const;
        Node* commonAncestorContainer() const;
        int compareBoundaryPoints(CompareHow how, const Range& other) const;
        int comparePoint(Node* node, std::size_t offset) const;
        bool isPointInRange(Node* node, std::size_t offset) const;
        bool intersectsNode(Node* node) const;

        Range* cloneRange() const;
        void detach();

        void deleteContents();
        DocumentFragment* extractContents();
        DocumentFragment* cloneContents();
        void insertNode(Node* node);
        void surroundContents(Node* newParent);

    private:
        struct Point
        {
            Node* container;
            std::size_t offset;
        };

        void validatePoint(const Point& point) const;
        int comparePoints(Node* a, std::size_t ao, Node* b, std::size_t bo) const;
        Node* commonAncestorOf(Node* a, Node* b) const;
        static std::vector<Node*> ancestorChain(Node* node);
        static Node* branchUnder(Node* ancestor, Node* node);
        static bool isCharacterData(Node* node);
        static sgml::NodeKind kindOf(Node* node);

        Document* d_owner;
        Point d_start;
        Point d_end;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_RANGES_RANGE
