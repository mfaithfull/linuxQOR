// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/input.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_INPUT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_INPUT

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLInputElement : public HTMLElement
    {
    public:
        HTMLInputElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        QOR_HTML_REFLECT_ENUM(type, "type", "text",
            "text", "search", "tel", "url", "email", "password", "number", "date", "month",
            "week", "time", "datetime-local", "range", "color", "submit", "image", "reset",
            "button", "hidden", "file", "checkbox", "radio")
        QOR_HTML_REFLECT_STRING(value, "value")
        QOR_HTML_REFLECT_STRING(defaultValue, "value")
        QOR_HTML_REFLECT_BOOL(checked, "checked")
        QOR_HTML_REFLECT_BOOL(defaultChecked, "checked")
        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        QOR_HTML_REFLECT_BOOL(required, "required")
        QOR_HTML_REFLECT_BOOL(readonly, "readonly")
        QOR_HTML_REFLECT_STRING(placeholder, "placeholder")
        QOR_HTML_REFLECT_STRING(alt, "alt")
        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_STRING(accept, "accept")
        QOR_HTML_REFLECT_STRING(pattern, "pattern")
        QOR_HTML_REFLECT_STRING(autocomplete, "autocomplete")
        QOR_HTML_REFLECT_BOOL(multiple, "multiple")
        QOR_HTML_REFLECT_BOOL(autofocus, "autofocus")
        QOR_HTML_REFLECT_INT(size, "size", 0)
        QOR_HTML_REFLECT_INT(maxLength, "maxlength", -1)
        QOR_HTML_REFLECT_INT(minLength, "minlength", -1)
        QOR_HTML_REFLECT_INT(width, "width", 0)
        QOR_HTML_REFLECT_INT(height, "height", 0)
        QOR_HTML_REFLECT_STRING(step, "step")
        QOR_HTML_REFLECT_STRING(min, "min")
        QOR_HTML_REFLECT_STRING(max, "max")

        void select();
        bool checkValidity();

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

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_INPUT
