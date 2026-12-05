// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/option.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/option.h"
#include "src/components/data/formats/html/elements/reflect.h"

namespace qor { namespace data { namespace html {

    HTMLOptionElement::HTMLOptionElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    std::u32string HTMLOptionElement::label() const
    {
        const auto attribute = getAttribute(U"label");
        if(attribute.has_value() && !attribute->empty()) return *attribute;
        return detail::textOf(*this);
    }

    std::u32string HTMLOptionElement::value() const
    {
        const auto attribute = getAttribute(U"value");
        if(attribute.has_value()) return *attribute;
        return detail::textOf(*this);
    }

    void HTMLOptionElement::value(const std::u32string& value)
    {
        setAttribute(U"value", value);
    }

    std::u32string HTMLOptionElement::text() const
    {
        return detail::textOf(*this);
    }

    void HTMLOptionElement::text(const std::u32string& value)
    {
        detail::setText(*this, value);
    }

    qor_pp_signal_func HTMLOptionElement::input()
    {
        qor_pp_signal(input);
        Event event(U"input", true, true);
        dispatchEvent(event);
    }

    qor_pp_signal_func HTMLOptionElement::change()
    {
        qor_pp_signal(change);
        Event event(U"change", true, true);
        dispatchEvent(event);
    }

}}} //qor::data::html
