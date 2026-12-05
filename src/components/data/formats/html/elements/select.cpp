// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/select.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/reflect.h"
#include "src/components/data/formats/html/elements/select.h"

namespace qor { namespace data { namespace html {

    HTMLSelectElement::HTMLSelectElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    std::u32string HTMLSelectElement::type() const
    {
        return multiple() ? U"select-multiple" : U"select-one";
    }

    long long HTMLSelectElement::length() const
    {
        return 0;
    }

    std::u32string HTMLSelectElement::value() const
    {
        for(Node* child : childNodesSnapshot())
        {
            if(child->nodeType() != NodeType::Element) continue;
            Element* option = static_cast<Element*>(child);
            std::u32string name = detail::lowerAscii(option->nodeName());
            if(name != U"option") continue;
            const auto attribute = option->getAttribute(U"value");
            if(attribute.has_value()) return *attribute;
            return detail::textOf(*option);
        }
        return std::u32string{};
    }

    void HTMLSelectElement::value(const std::u32string& /*value*/)
    {
    }

    qor_pp_signal_func HTMLSelectElement::input()
    {
        qor_pp_signal(input);
        Event event(U"input", true, true);
        dispatchEvent(event);
    }

    qor_pp_signal_func HTMLSelectElement::change()
    {
        qor_pp_signal(change);
        Event event(U"change", true, true);
        dispatchEvent(event);
    }

}}} //qor::data::html
