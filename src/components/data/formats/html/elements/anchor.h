// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/anchor.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_ANCHOR
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_ANCHOR

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLAnchorElement : public HTMLElement
    {
    public:
        HTMLAnchorElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        QOR_HTML_REFLECT_STRING(href, "href")
        QOR_HTML_REFLECT_STRING(target, "target")
        QOR_HTML_REFLECT_STRING(download, "download")
        QOR_HTML_REFLECT_STRING(rel, "rel")
        QOR_HTML_REFLECT_STRING(hreflang, "hreflang")
        QOR_HTML_REFLECT_STRING(type, "type")
        QOR_HTML_REFLECT_STRING(referrerPolicy, "referrerpolicy")

        std::u32string text() const;
        void text(const std::u32string& value);

        std::u32string hash() const;
        std::u32string host() const;
        std::u32string hostname() const;
        std::u32string origin() const;
        std::u32string password() const;
        std::u32string pathname() const;
        std::u32string port() const;
        std::u32string protocol() const;
        std::u32string search() const;
        std::u32string username() const;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_ANCHOR
