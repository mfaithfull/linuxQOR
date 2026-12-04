// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/option.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_OPTION
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_OPTION

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLOptionElement : public HTMLElement
    {
    public:
        HTMLOptionElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        QOR_HTML_REFLECT_BOOL(selected, "selected")
        QOR_HTML_REFLECT_BOOL(defaultSelected, "selected")

        std::u32string label() const;
        std::u32string value() const;
        void value(const std::u32string& value);
        std::u32string text() const;
        void text(const std::u32string& value);

        qor_pp_signal_func input();
        qor_pp_signal_func change();
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_OPTION
