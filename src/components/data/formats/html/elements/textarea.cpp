// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/textarea.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/reflect.h"
#include "src/components/data/formats/html/elements/textarea.h"

namespace qor { namespace data { namespace html {

    HTMLTextAreaElement::HTMLTextAreaElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    std::u32string HTMLTextAreaElement::value() const
    {
        return detail::textOf(*this);
    }

    void HTMLTextAreaElement::value(const std::u32string& value)
    {
        detail::setText(*this, value);
    }

    std::u32string HTMLTextAreaElement::defaultValue() const
    {
        return detail::textOf(*this);
    }

    qor_pp_signal_func HTMLTextAreaElement::input()
    {
        qor_pp_signal(input);
        Event event(U"input", true, true);
        dispatchEvent(event);
    }

    qor_pp_signal_func HTMLTextAreaElement::change()
    {
        qor_pp_signal(change);
        Event event(U"change", true, true);
        dispatchEvent(event);
    }

}}} //qor::data::html
