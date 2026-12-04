// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/lists.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_LISTS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_LISTS

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLDListElement : public HTMLElement
    {
    public:
        HTMLDListElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLUListElement : public HTMLElement
    {
    public:
        HTMLUListElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLOListElement : public HTMLElement
    {
    public:
        HTMLOListElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_BOOL(reversed, "reversed")
        QOR_HTML_REFLECT_INT(start, "start", 1)
    };

    class qor_pp_module_interface(QOR_HTML) HTMLLIElement : public HTMLElement
    {
    public:
        HTMLLIElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_INT(value, "value", 0)
    };

    class qor_pp_module_interface(QOR_HTML) HTMLMenuElement : public HTMLElement
    {
    public:
        HTMLMenuElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(label, "label")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLDirectoryElement : public HTMLElement
    {
    public:
        HTMLDirectoryElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_LISTS
