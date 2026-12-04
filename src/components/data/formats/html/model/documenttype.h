// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/documenttype.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTTYPE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTTYPE

#include "src/configuration/configuration.h"

#include <string>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) DocumentType : public Node
    {
    public:
        DocumentType(Document* owner, Node* parent, std::size_t index)
            : Node(owner, parent)
        {
            d_index = index;
            d_detached = false;
        }

        DocumentType(Document* owner, const sgml::Node& node)
            : Node(owner, nullptr)
        {
            d_detachedNode = node;
            d_detached = true;
        }

        NodeType nodeType() const override { return NodeType::DocumentType; }

        std::u32string nodeName() const override { return name(); }

        std::u32string name() const
        {
            const sgml::DoctypeDecl* decl = payload();
            return decl == nullptr ? std::u32string{} : decl->Name;
        }

        std::u32string publicId() const
        {
            const sgml::DoctypeDecl* decl = payload();
            return (decl != nullptr && decl->External.IsPublic) ? decl->External.PublicId : std::u32string{};
        }

        std::u32string systemId() const
        {
            const sgml::DoctypeDecl* decl = payload();
            return decl == nullptr ? std::u32string{} : decl->External.SystemId;
        }

    private:
        const sgml::DoctypeDecl* payload() const
        {
            const sgml::Node* node = constSgmlNode();
            return (node != nullptr && node->Doctype != nullptr) ? node->Doctype.get() : nullptr;
        }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTTYPE
