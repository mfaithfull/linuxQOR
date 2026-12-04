// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/script.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_SCRIPT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_SCRIPT

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLScriptElement : public HTMLElement
    {
    public:
        HTMLScriptElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_STRING(type, "type")
        QOR_HTML_REFLECT_BOOL(defer, "defer")
        QOR_HTML_REFLECT_BOOL(async, "async")

        std::u32string text() const;
        void text(const std::u32string& value);

        qor_pp_signal_func load();
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_SCRIPT
