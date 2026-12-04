// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/structural.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_STRUCTURAL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_STRUCTURAL

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLHtmlElement : public HTMLElement
    {
    public:
        HTMLHtmlElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(manifest, "manifest")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLHeadElement : public HTMLElement
    {
    public:
        HTMLHeadElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLBodyElement : public HTMLElement
    {
    public:
        HTMLBodyElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLDivElement : public HTMLElement
    {
    public:
        HTMLDivElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLSpanElement : public HTMLElement
    {
    public:
        HTMLSpanElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLParagraphElement : public HTMLElement
    {
    public:
        HTMLParagraphElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLHeadingElement : public HTMLElement
    {
    public:
        HTMLHeadingElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLBRElement : public HTMLElement
    {
    public:
        HTMLBRElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLHRElement : public HTMLElement
    {
    public:
        HTMLHRElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLPreElement : public HTMLElement
    {
    public:
        HTMLPreElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLQuoteElement : public HTMLElement
    {
    public:
        HTMLQuoteElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(cite, "cite")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLModElement : public HTMLElement
    {
    public:
        HTMLModElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(cite, "cite")
        QOR_HTML_REFLECT_STRING(dateTime, "datetime")
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_STRUCTURAL
