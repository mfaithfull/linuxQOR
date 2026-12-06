// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/input.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/input.h"

namespace qor { namespace data { namespace html {

    HTMLInputElement::HTMLInputElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    //D98: first-pass empty body.
    void HTMLInputElement::select()
    {
    }

    //D98: first-pass stub; validity is not checked, always true.
    bool HTMLInputElement::checkValidity()
    {
        return true;
    }

}}} //qor::data::html
