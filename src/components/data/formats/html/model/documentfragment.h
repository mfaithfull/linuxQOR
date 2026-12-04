// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/documentfragment.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTFRAGMENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTFRAGMENT

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) DocumentFragment : public Node
    {
    public:
        explicit DocumentFragment(Document* owner)
            : Node(owner, nullptr)
        {
        }

        NodeType nodeType() const override { return NodeType::DocumentFragment; }

        std::u32string nodeName() const override { return U"#document-fragment"; }

    protected:
        friend class Document;

        std::vector<sgml::Node>* childStorage() override { return &d_children; }
        const std::vector<sgml::Node>* childStorage() const override { return &d_children; }

    private:
        std::vector<sgml::Node> d_children;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTFRAGMENT
