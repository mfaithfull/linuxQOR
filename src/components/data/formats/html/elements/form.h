// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/form.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_FORM
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_FORM

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLFormElement : public HTMLElement
    {
    public:
        HTMLFormElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_STRING(acceptCharset, "accept-charset")
        QOR_HTML_REFLECT_STRING(action, "action")
        QOR_HTML_REFLECT_STRING(enctype, "enctype")
        QOR_HTML_REFLECT_STRING(method, "method")
        QOR_HTML_REFLECT_STRING(target, "target")
        QOR_HTML_REFLECT_BOOL(noValidate, "novalidate")

        long long length() const;
        void submit();
        void reset();
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_FORM
