// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/inline.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_INLINE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_INLINE

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLDataElement : public HTMLElement
    {
    public:
        HTMLDataElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(value, "value")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTimeElement : public HTMLElement
    {
    public:
        HTMLTimeElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(dateTime, "datetime")
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_INLINE
