// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/tableParts.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TABLEPARTS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TABLEPARTS

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"
#include "src/components/data/formats/html/elements/reflect.h"
#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    namespace detail {

        inline long long elementIndexOf(Node* self)
        {
            if(self == nullptr) return -1;
            Node* parent = self->parentNode();
            if(parent == nullptr) return -1;
            long long index = 0;
            bool found = false;
            for(Node* child : parent->childNodesSnapshot())
            {
                if(child->nodeType() != NodeType::Element) continue;
                if(child == self) { found = true; break; }
                ++index;
            }
            return found ? index : -1;
        }

    } //detail

    class qor_pp_module_interface(QOR_HTML) HTMLTableCaptionElement : public HTMLElement
    {
    public:
        HTMLTableCaptionElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTableColElement : public HTMLElement
    {
    public:
        HTMLTableColElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_INT(span, "span", 1)
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTableSectionElement : public HTMLElement
    {
    public:
        HTMLTableSectionElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTableRowElement : public HTMLElement
    {
    public:
        HTMLTableRowElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }

        long long rowIndex() const { return detail::elementIndexOf(const_cast<HTMLTableRowElement*>(this)); }
        long long sectionRowIndex() const { return detail::elementIndexOf(const_cast<HTMLTableRowElement*>(this)); }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTableCellElement : public HTMLElement
    {
    public:
        HTMLTableCellElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_INT(colSpan, "colspan", 1)
        QOR_HTML_REFLECT_INT(rowSpan, "rowspan", 1)
        QOR_HTML_REFLECT_STRING(headers, "headers")
        QOR_HTML_REFLECT_STRING(scope, "scope")
        QOR_HTML_REFLECT_STRING(abbr, "abbr")

        long long cellIndex() const
        {
            return detail::elementIndexOf(const_cast<HTMLTableCellElement*>(this));
        }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TABLEPARTS
