// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/textarea.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TEXTAREA
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TEXTAREA

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLTextAreaElement : public HTMLElement
    {
    public:
        HTMLTextAreaElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_INT(rows, "rows", 2)
        QOR_HTML_REFLECT_INT(cols, "cols", 20)
        QOR_HTML_REFLECT_INT(maxLength, "maxlength", -1)
        QOR_HTML_REFLECT_ENUM(wrap, "wrap", "soft", "soft", "hard", "off")
        QOR_HTML_REFLECT_STRING(placeholder, "placeholder")
        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        QOR_HTML_REFLECT_BOOL(readonly, "readonly")
        QOR_HTML_REFLECT_BOOL(required, "required")
        QOR_HTML_REFLECT_BOOL(autofocus, "autofocus")

        std::u32string value() const;
        void value(const std::u32string& value);
        std::u32string defaultValue() const;

        qor_pp_signal_func input();
        qor_pp_signal_func change();
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TEXTAREA
