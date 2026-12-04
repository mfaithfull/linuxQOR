// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/table.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TABLE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TABLE

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLTableElement : public HTMLElement
    {
    public:
        HTMLTableElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);

        Element* caption() const;
        void createTBody();
        void deleteRow();
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_TABLE
