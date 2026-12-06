// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/select.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <vector>

#include "src/components/data/formats/html/elements/reflect.h"
#include "src/components/data/formats/html/elements/select.h"

namespace qor { namespace data { namespace html {

    namespace {

        bool isOptionElement(Node* child)
        {
            if(child->nodeType() != NodeType::Element) return false;
            Element* candidate = static_cast<Element*>(child);
            return detail::lowerAscii(candidate->nodeName()) == U"option";
        }

        std::u32string optionValue(const Element& option)
        {
            const auto attribute = option.getAttribute(U"value");
            if(attribute.has_value()) return *attribute;
            return detail::textOf(option);
        }

        std::vector<Element*> optionChildren(const Node& root)
        {
            std::vector<Element*> options;
            for(Node* child : root.childNodesSnapshot())
            {
                if(isOptionElement(child)) options.push_back(static_cast<Element*>(child));
            }
            return options;
        }

    }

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
        return static_cast<long long>(optionChildren(*this).size());
    }

    std::u32string HTMLSelectElement::value() const
    {
        const std::vector<Element*> options = optionChildren(*this);
        Element* first = nullptr;
        for(Element* option : options)
        {
            if(first == nullptr) first = option;
            if(option->hasAttribute(U"selected")) return optionValue(*option);
        }
        if(first != nullptr) return optionValue(*first);
        return std::u32string{};
    }

    void HTMLSelectElement::value(const std::u32string& value)
    {
        const std::vector<Element*> options = optionChildren(*this);
        if(multiple())
        {
            for(Element* option : options)
            {
                if(optionValue(*option) == value) option->setAttribute(U"selected", U"");
                else option->removeAttribute(U"selected");
            }
            return;
        }

        Element* firstMatch = nullptr;
        for(Element* option : options)
        {
            if(optionValue(*option) == value)
            {
                firstMatch = option;
                break;
            }
        }
        for(Element* option : options)
        {
            if(option == firstMatch) option->setAttribute(U"selected", U"");
            else option->removeAttribute(U"selected");
        }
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
