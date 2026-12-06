// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/head.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HEAD
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HEAD

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLBaseElement : public HTMLElement
    {
    public:
        HTMLBaseElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(href, "href")
        QOR_HTML_REFLECT_STRING(target, "target")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLMetaElement : public HTMLElement
    {
    public:
        HTMLMetaElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_STRING(content, "content")
        QOR_HTML_REFLECT_STRING(httpEquiv, "http-equiv")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLLinkElement : public HTMLElement
    {
    public:
        HTMLLinkElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(href, "href")
        QOR_HTML_REFLECT_STRING(rel, "rel")
        QOR_HTML_REFLECT_STRING(media, "media")
        QOR_HTML_REFLECT_STRING(hreflang, "hreflang")
        QOR_HTML_REFLECT_STRING(type, "type")
        QOR_HTML_REFLECT_STRING(integrity, "integrity")
        QOR_HTML_REFLECT_STRING(crossOrigin, "crossorigin")
        qor_pp_signal_func load()
        {
            qor_pp_signal(load);
            Event event(U"load", false, false);
            dispatchEvent(event);
        }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTitleElement : public HTMLElement
    {
    public:
        HTMLTitleElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        std::u32string text() const { return detail::textOf(*this); }
        void text(const std::u32string& value) { detail::setText(*this, value); }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLStyleElement : public HTMLElement
    {
    public:
        HTMLStyleElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(media, "media")
        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        qor_pp_signal_func load()
        {
            qor_pp_signal(load);
            Event event(U"load", false, false);
            dispatchEvent(event);
        }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HEAD
