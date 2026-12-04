// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/text.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_TEXT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_TEXT

#include "src/configuration/configuration.h"

#include <string>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) Text : public Node
    {
    public:
        Text(Document* owner, Node* parent, std::size_t index)
            : Node(owner, parent)
        {
            d_index = index;
            d_detached = false;
        }

        Text(Document* owner, const sgml::Node& node)
            : Node(owner, nullptr)
        {
            d_detachedNode = node;
            d_detached = true;
        }

        NodeType nodeType() const override { return NodeType::Text; }

        std::u32string data() const
        {
            const sgml::Node* node = constSgmlNode();
            return node == nullptr ? std::u32string{} : node->Text;
        }

        void data(const std::u32string& value)
        {
            sgml::Node* node = mutableSgmlNode();
            if(node != nullptr) node->Text = value;
        }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_TEXT
