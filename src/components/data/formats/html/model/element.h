// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/element.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ELEMENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ELEMENT

#include "src/configuration/configuration.h"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "src/components/data/formats/html/collections/nodelist.h"
#include "src/components/data/formats/html/model/attr.h"
#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class HTMLCollection;
    class NamedNodeMap;

    class qor_pp_module_interface(QOR_HTML) Element : public Node
    {
    public:
        Element(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        NodeType nodeType() const override;
        std::u32string nodeName() const override;
        std::optional<std::u32string> nodeValue() const override;
        void nodeValue(const std::u32string& value) override;

        std::optional<std::u32string> getAttribute(const std::u32string& name) const;
        void setAttribute(const std::u32string& name, const std::u32string& value);
        void removeAttribute(const std::u32string& name);
        bool hasAttribute(const std::u32string& name) const;
        NamedNodeMap attributes() const;
        HTMLCollection getElementsByTagName(const std::u32string& name) const;
        HTMLCollection getElementsByClassName(const std::u32string& name) const;

        std::u32string innerHTML() const;
        void innerHTML(const std::u32string& markup);
        std::u32string outerHTML() const;

        Element* querySelector(const std::u32string& selector) const;
        NodeList querySelectorAll(const std::u32string& selector) const;
        bool matches(const std::u32string& selector) const;

    protected:
        std::vector<sgml::Node>* childStorage() override;
        const std::vector<sgml::Node>* childStorage() const override;

    private:
        friend class Attr;
        friend class NamedNodeMap;

        std::size_t findAttributeIndex(const std::u32string& name) const;
        sgml::Element* elementStorage() const;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ELEMENT
