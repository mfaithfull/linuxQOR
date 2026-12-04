// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/htmlelement.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    HTMLElement::HTMLElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : Element(owner, std::move(element), parent)
    {
    }

    HTMLUnknownElement::HTMLUnknownElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

}}} //qor::data::html
