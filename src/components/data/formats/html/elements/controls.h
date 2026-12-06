// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/controls.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_CONTROLS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_CONTROLS

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLButtonElement : public HTMLElement
    {
    public:
        HTMLButtonElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_STRING(value, "value")
        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        QOR_HTML_REFLECT_BOOL(autofocus, "autofocus")
        QOR_HTML_REFLECT_ENUM(type, "type", "submit", "submit", "reset", "button")
        QOR_HTML_REFLECT_STRING(formTarget, "formtarget")
        QOR_HTML_REFLECT_STRING(formMethod, "formmethod")
        QOR_HTML_REFLECT_STRING(formAction, "formaction")
        qor_pp_signal_func input()
        {
            qor_pp_signal(input);
            Event event(U"input", true, true);
            dispatchEvent(event);
        }
        qor_pp_signal_func change()
        {
            qor_pp_signal(change);
            Event event(U"change", true, true);
            dispatchEvent(event);
        }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLOptGroupElement : public HTMLElement
    {
    public:
        HTMLOptGroupElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        QOR_HTML_REFLECT_STRING(label, "label")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLLabelElement : public HTMLElement
    {
    public:
        HTMLLabelElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(htmlFor, "for")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLLegendElement : public HTMLElement
    {
    public:
        HTMLLegendElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLFieldSetElement : public HTMLElement
    {
    public:
        HTMLFieldSetElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        QOR_HTML_REFLECT_STRING(name, "name")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLOutputElement : public HTMLElement
    {
    public:
        HTMLOutputElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(name, "name")
        std::u32string value() const { return detail::textOf(*this); }
        void value(const std::u32string& text) { detail::setText(*this, text); }
        std::u32string defaultValue() const { return detail::textOf(*this); }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLDataListElement : public HTMLElement
    {
    public:
        HTMLDataListElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLMeterElement : public HTMLElement
    {
    public:
        HTMLMeterElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_DOUBLE(value, "value", 0.0)
        QOR_HTML_REFLECT_DOUBLE(min, "min", 0.0)
        QOR_HTML_REFLECT_DOUBLE(max, "max", 1.0)
        QOR_HTML_REFLECT_DOUBLE(low, "low", 0.0)
        QOR_HTML_REFLECT_DOUBLE(high, "high", 1.0)
        QOR_HTML_REFLECT_DOUBLE(optimum, "optimum", 0.0)
    };

    class qor_pp_module_interface(QOR_HTML) HTMLProgressElement : public HTMLElement
    {
    public:
        HTMLProgressElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_DOUBLE(value, "value", 0.0)
        QOR_HTML_REFLECT_DOUBLE(max, "max", 1.0)
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_CONTROLS
