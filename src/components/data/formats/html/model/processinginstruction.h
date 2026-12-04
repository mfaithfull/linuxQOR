// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/processinginstruction.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_PROCESSINGINSTRUCTION
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_PROCESSINGINSTRUCTION

#include "src/configuration/configuration.h"

#include <optional>
#include <string>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) ProcessingInstruction : public Node
    {
    public:
        ProcessingInstruction(Document* owner, Node* parent, std::size_t index)
            : Node(owner, parent)
        {
            d_index = index;
            d_detached = false;
        }

        ProcessingInstruction(Document* owner, const sgml::Node& node)
            : Node(owner, nullptr)
        {
            d_detachedNode = node;
            d_detached = true;
        }

        NodeType nodeType() const override { return NodeType::ProcessingInstruction; }

        std::u32string nodeName() const override { return target(); }

        std::optional<std::u32string> nodeValue() const override { return data(); }

        void nodeValue(const std::u32string& value) override { data(value); }

        std::u32string target() const
        {
            const sgml::Node* node = constSgmlNode();
            return node == nullptr ? std::u32string{} : detail::splitProcessingInstruction(node->Text).first;
        }

        std::u32string data() const
        {
            const sgml::Node* node = constSgmlNode();
            return node == nullptr ? std::u32string{} : detail::splitProcessingInstruction(node->Text).second;
        }

        void data(const std::u32string& value)
        {
            sgml::Node* node = mutableSgmlNode();
            if(node == nullptr) return;
            const std::u32string target = detail::splitProcessingInstruction(node->Text).first;
            node->Text = target + (value.empty() ? std::u32string{} : U" " + value);
        }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_PROCESSINGINSTRUCTION
