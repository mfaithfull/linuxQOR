// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/documentfragment.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTFRAGMENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTFRAGMENT

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/css/cssparse.h"
#include "src/components/data/formats/html/collections/nodelist.h"
#include "src/components/data/formats/html/model/document.h"
#include "src/components/data/formats/html/model/element.h"
#include "src/components/data/formats/html/model/node.h"
#include "src/components/data/formats/html/selectors/matcher.h"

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

        std::u32string innerHTML() const
        {
            if(ownerDocument() == nullptr) throw Serious("html DOM: DocumentFragment has no owner document");
            return ownerDocument()->serializeSubtree(d_children);
        }

        void innerHTML(const std::u32string& markup)
        {
            if(ownerDocument() == nullptr) throw Serious("html DOM: DocumentFragment has no owner document");
            DocumentFragment* parsed = ownerDocument()->parseFragment(markup);
            for(Node* child : childNodesSnapshot()) removeChild(child);
            ownerDocument()->insertFragmentBefore(this, parsed, nullptr);
        }

        Element* querySelector(const std::u32string& selector) const
        {
            const auto selectors = css::parseSelector(selector);
            std::vector<Node*> found;
            detail::collectMatches(*this, selectors, found);
            return found.empty() ? nullptr : static_cast<Element*>(found.front());
        }

        NodeList querySelectorAll(const std::u32string& selector) const
        {
            //the NodeList constructor parses the selector once (and throws on
            //syntax errors), so no separate validation pass is needed.
            return NodeList(ownerDocument(), const_cast<DocumentFragment*>(this), NodeListKind::Selector, selector);
        }

    protected:
        friend class Document;

        std::vector<sgml::Node>* childStorage() override { return &d_children; }
        const std::vector<sgml::Node>* childStorage() const override { return &d_children; }

    private:
        std::vector<sgml::Node> d_children;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOCUMENTFRAGMENT
