// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/htmlelement.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HTMLELEMENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HTMLELEMENT

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/collections/domstringmap.h"
#include "src/components/data/formats/html/collections/domtokenlist.h"
#include "src/components/data/formats/html/css/cssstyledeclaration.h"
#include "src/components/data/formats/html/elements/reflect.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    class ElementFactory;

    class qor_pp_module_interface(QOR_HTML) HTMLElement : public Element
    {
    public:
        QOR_HTML_REFLECT_STRING(id, "id")
        QOR_HTML_REFLECT_STRING(className, "class")
        QOR_HTML_REFLECT_STRING(title, "title")
        QOR_HTML_REFLECT_STRING(lang, "lang")
        QOR_HTML_REFLECT_STRING(dir, "dir")
        QOR_HTML_REFLECT_STRING(accessKey, "accesskey")
        QOR_HTML_REFLECT_BOOL(hidden, "hidden")
        QOR_HTML_REFLECT_BOOL(draggable, "draggable")
        QOR_HTML_REFLECT_BOOL(spellcheck, "spellcheck")
        QOR_HTML_REFLECT_BOOL(translate, "translate")
        QOR_HTML_REFLECT_STRING(contentEditable, "contenteditable")

        DOMTokenList classList() const
        {
            return DOMTokenList(const_cast<HTMLElement*>(this));
        }

        DOMStringMap dataset() const
        {
            return DOMStringMap(const_cast<HTMLElement*>(this));
        }

        CSSStyleDeclaration style() const
        {
            return CSSStyleDeclaration(const_cast<HTMLElement*>(this));
        }

        qor_pp_signal_func click()
        {
            qor_pp_signal(click);
            Event event(U"click", true, true);
            dispatchEvent(event);
        }

        qor_pp_signal_func focus()
        {
            qor_pp_signal(focus);
            Event event(U"focus", false, false);
            dispatchEvent(event);
        }

        qor_pp_signal_func blur()
        {
            qor_pp_signal(blur);
            Event event(U"blur", false, false);
            dispatchEvent(event);
        }

    protected:
        HTMLElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

    private:
        friend class ElementFactory;
    };

    class qor_pp_module_interface(QOR_HTML) HTMLUnknownElement : public HTMLElement
    {
    public:
        HTMLUnknownElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HTMLELEMENT
