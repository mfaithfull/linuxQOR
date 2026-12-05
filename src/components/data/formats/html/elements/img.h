// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/img.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_IMG
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_IMG

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLImageElement : public HTMLElement
    {
    public:
        HTMLImageElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_STRING(alt, "alt")
        QOR_HTML_REFLECT_STRING(srcset, "srcset")
        QOR_HTML_REFLECT_STRING(sizes, "sizes")
        QOR_HTML_REFLECT_STRING(crossOrigin, "crossorigin")
        QOR_HTML_REFLECT_ENUM(loading, "loading", "auto", "lazy", "eager", "auto")
        QOR_HTML_REFLECT_STRING(name, "name")
        QOR_HTML_REFLECT_STRING(referrerPolicy, "referrerpolicy")
        QOR_HTML_REFLECT_ENUM(decoding, "decoding", "auto", "sync", "async", "auto")
        QOR_HTML_REFLECT_INT(width, "width", 0)
        QOR_HTML_REFLECT_INT(height, "height", 0)

        qor_pp_signal_func load()
        {
            qor_pp_signal(load);
            Event event(U"load", false, false);
            dispatchEvent(event);
        }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_IMG
