// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/table.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/reflect.h"
#include "src/components/data/formats/html/elements/table.h"

namespace qor { namespace data { namespace html {

    HTMLTableElement::HTMLTableElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    Element* HTMLTableElement::caption() const
    {
        for(Node* child : childNodesSnapshot())
        {
            if(child->nodeType() != NodeType::Element) continue;
            Element* candidate = static_cast<Element*>(child);
            if(detail::lowerAscii(candidate->nodeName()) == U"caption") return candidate;
        }
        return nullptr;
    }

    //D98: first-pass empty body.
    void HTMLTableElement::createTBody()
    {
    }

    //D98: first-pass empty body.
    void HTMLTableElement::deleteRow()
    {
    }

}}} //qor::data::html
