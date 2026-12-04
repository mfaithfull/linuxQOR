// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/form.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/form.h"

namespace qor { namespace data { namespace html {

    HTMLFormElement::HTMLFormElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    long long HTMLFormElement::length() const
    {
        return 0;
    }

    void HTMLFormElement::submit()
    {
    }

    void HTMLFormElement::reset()
    {
    }

}}} //qor::data::html
