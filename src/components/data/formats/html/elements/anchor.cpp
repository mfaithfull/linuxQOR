// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/anchor.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/anchor.h"
#include "src/components/data/formats/html/elements/reflect.h"

namespace qor { namespace data { namespace html {

    HTMLAnchorElement::HTMLAnchorElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    std::u32string HTMLAnchorElement::text() const
    {
        return detail::textOf(*this);
    }

    void HTMLAnchorElement::text(const std::u32string& value)
    {
        detail::setText(*this, value);
    }

    std::u32string HTMLAnchorElement::hash() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::host() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::hostname() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::origin() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::password() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::pathname() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::port() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::protocol() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::search() const { return std::u32string{}; }
    std::u32string HTMLAnchorElement::username() const { return std::u32string{}; }

}}} //qor::data::html
