// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/script.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/reflect.h"
#include "src/components/data/formats/html/elements/script.h"

namespace qor { namespace data { namespace html {

    HTMLScriptElement::HTMLScriptElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    std::u32string HTMLScriptElement::text() const
    {
        return detail::textOf(*this);
    }

    void HTMLScriptElement::text(const std::u32string& value)
    {
        detail::setText(*this, value);
    }

    qor_pp_signal_func HTMLScriptElement::load()
    {
        qor_pp_signal(load);
        Event event(U"load", false, false);
        dispatchEvent(event);
    }

}}} //qor::data::html
