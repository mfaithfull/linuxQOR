// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/htmlelement.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HTMLELEMENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_HTMLELEMENT

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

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

        qor_pp_signal_func click()
        {
            qor_pp_signal(click);
        }

        qor_pp_signal_func focus()
        {
            qor_pp_signal(focus);
        }

        qor_pp_signal_func blur()
        {
            qor_pp_signal(blur);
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
