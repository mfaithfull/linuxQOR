// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/select.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_SELECT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_SELECT

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLSelectElement : public HTMLElement
    {
    public:
        HTMLSelectElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_BOOL(disabled, "disabled")
        QOR_HTML_REFLECT_BOOL(required, "required")
        QOR_HTML_REFLECT_BOOL(multiple, "multiple")
        QOR_HTML_REFLECT_BOOL(autofocus, "autofocus")
        QOR_HTML_REFLECT_INT(size, "size", 0)

        std::u32string type() const;
        long long length() const;
        std::u32string value() const;
        void value(const std::u32string& value);

        qor_pp_signal_func input();
        qor_pp_signal_func change();
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_SELECT
