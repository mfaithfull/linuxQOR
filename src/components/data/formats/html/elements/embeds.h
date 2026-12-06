// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/embeds.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_EMBEDS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_EMBEDS

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLEmbedElement : public HTMLElement
    {
    public:
        HTMLEmbedElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_STRING(type, "type")
        QOR_HTML_REFLECT_INT(width, "width", 0)
        QOR_HTML_REFLECT_INT(height, "height", 0)
        qor_pp_signal_func load()
        {
            qor_pp_signal(load);
            Event event(U"load", false, false);
            dispatchEvent(event);
        }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLObjectElement : public HTMLElement
    {
    public:
        HTMLObjectElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(data, "data")
        QOR_HTML_REFLECT_STRING(type, "type")
        QOR_HTML_REFLECT_INT(width, "width", 0)
        QOR_HTML_REFLECT_INT(height, "height", 0)
        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_STRING(useMap, "usemap")
        qor_pp_signal_func load()
        {
            qor_pp_signal(load);
            Event event(U"load", false, false);
            dispatchEvent(event);
        }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLIFrameElement : public HTMLElement
    {
    public:
        HTMLIFrameElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_STRING(srcdoc, "srcdoc")
        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_STRING(width, "width")
        QOR_HTML_REFLECT_STRING(height, "height")
        QOR_HTML_REFLECT_STRING(sandbox, "sandbox")
        QOR_HTML_REFLECT_STRING(allow, "allow")
        QOR_HTML_REFLECT_BOOL(allowFullscreen, "allowfullscreen")
        qor_pp_signal_func load()
        {
            qor_pp_signal(load);
            Event event(U"load", false, false);
            dispatchEvent(event);
        }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLMapElement : public HTMLElement
    {
    public:
        HTMLMapElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(name, "name")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLAreaElement : public HTMLElement
    {
    public:
        HTMLAreaElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(href, "href")
        QOR_HTML_REFLECT_STRING(alt, "alt")
        QOR_HTML_REFLECT_STRING(coords, "coords")
        QOR_HTML_REFLECT_ENUM(shape, "shape", "rect", "rect", "circle", "poly", "default")
        QOR_HTML_REFLECT_STRING(target, "target")
        QOR_HTML_REFLECT_STRING(rel, "rel")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLDetailsElement : public HTMLElement
    {
    public:
        HTMLDetailsElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_BOOL(open_, "open")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLDialogElement : public HTMLElement
    {
    public:
        HTMLDialogElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_BOOL(open_, "open")
        const std::u32string& returnValue() const { return d_returnValue; }
        void returnValue(const std::u32string& value) { d_returnValue = value; }
        //D98: first-pass empty body.
        void showModal() { }
        //D98: first-pass empty body.
        void close() { }

    private:
        std::u32string d_returnValue;
    };

    class qor_pp_module_interface(QOR_HTML) HTMLSlotElement : public HTMLElement
    {
    public:
        HTMLSlotElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(name, "name")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTemplateElement : public HTMLElement
    {
    public:
        HTMLTemplateElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLMarqueeElement : public HTMLElement
    {
    public:
        HTMLMarqueeElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_EMBEDS
