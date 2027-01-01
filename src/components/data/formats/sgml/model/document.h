// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/model/document.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_MODEL_DOCUMENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_MODEL_DOCUMENT

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/dtd/dtdmodel.h"

namespace qor { namespace data { namespace sgml {

    enum class NodeKind
    {
        Element, Text, PI, Comment, Doctype
    };

    struct DocumentAttribute
    {
        std::u32string Name;
        std::u32string Value;
        std::u32string RawSpan;
    };

    struct Element;

    using ElementPtr = std::shared_ptr<Element>;

    struct Node
    {
        NodeKind Kind{ NodeKind::Text };
        std::u32string Text;
        ElementPtr Element;
        std::shared_ptr<DoctypeDecl> Doctype;
    };

    struct Element
    {
        std::u32string GI;
        std::vector<DocumentAttribute> Attributes;
        std::vector<Node> Children;
    };

    struct XmlDeclaration
    {
        std::u32string Version;
        std::u32string Encoding;
        std::u32string Standalone;
    };

    using DtdPtr = std::shared_ptr<Dtd>;

    struct Document
    {
        bool HasDeclaration{ false };
        XmlDeclaration Declaration;
        std::vector<Node> Children;
        DtdPtr Dtd;

        const Element* Root() const
        {
            for(const Node& node : Children)
            {
                if(node.Kind == NodeKind::Element) return node.Element.get();
            }
            return nullptr;
        }
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_MODEL_DOCUMENT
