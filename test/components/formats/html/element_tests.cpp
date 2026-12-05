// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/html.h"

using namespace qor::data::html;

namespace
{
    std::u32string lowerAscii(const std::u32string& text)
    {
        std::u32string result = text;
        for(char32_t& c : result)
        {
            if(c >= U'A' && c <= U'Z') c += 32;
        }
        return result;
    }

    Element* firstElementByTag(Node* node, const std::u32string& tag)
    {
        if(node == nullptr) return nullptr;
        for(Node* child : node->childNodesSnapshot())
        {
            if(child->nodeType() == NodeType::Element)
            {
                Element* element = static_cast<Element*>(child);
                if(lowerAscii(element->nodeName()) == tag) return element;
                if(Element* nested = firstElementByTag(child, tag)) return nested;
            }
        }
        return nullptr;
    }

    Element* bodyOf(Document* doc)
    {
        return firstElementByTag(doc->documentElement(), U"body");
    }
}

qor_pp_test_case(htmlAttributeCaseInsensitiveAndAbsent)
{
    auto doc = Document::parse(U"<html><body><div ID=\"main\" CLASS=\"a b\"></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* div = firstElementByTag(body, U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    const auto id = div->getAttribute(U"id");
    qor_pp_assert_that(id.has_value() && *id == U"main").isTrue();

    const auto mixed = div->getAttribute(U"ID");
    qor_pp_assert_that(mixed.has_value() && *mixed == U"main").isTrue();

    const auto absent = div->getAttribute(U"data-missing");
    qor_pp_assert_that(!absent.has_value()).isTrue();
    qor_pp_assert_that(!div->hasAttribute(U"data-missing")).isTrue();
}

qor_pp_test_case(htmlAttributesSnapshotAndAttrAccessors)
{
    auto doc = Document::parse(U"<html><body><input name=\"q\" value=\"x\"></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* input = firstElementByTag(body, U"input");
    qor_pp_assert_that(input != nullptr).isTrue();
    if(input == nullptr) return;

    NamedNodeMap attrs = input->attributes();
    qor_pp_assert_that(attrs.length() == 2).isTrue();
    if(attrs.length() != 2) return;

    bool foundName = false;
    bool foundValue = false;
    for(std::size_t i = 0; i < attrs.length(); ++i)
    {
        Attr attr = attrs[i];
        qor_pp_assert_that(attr.nodeType() == NodeType::Attribute).isTrue();
        qor_pp_assert_that(attr.ownerElement() == input).isTrue();
        qor_pp_assert_that(attr.specified()).isTrue();

        if(lowerAscii(attr.name()) == U"name")
        {
            foundName = true;
            qor_pp_assert_that(attr.value() == U"q").isTrue();
        }
        else if(lowerAscii(attr.name()) == U"value")
        {
            foundValue = true;
            qor_pp_assert_that(attr.value() == U"x").isTrue();
        }
    }

    qor_pp_assert_that(foundName).isTrue();
    qor_pp_assert_that(foundValue).isTrue();
}

qor_pp_test_case(htmlFactoryMappingForKnownAndUnknownTags)
{
    auto doc = Document::parse(U"<html><body></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* div = doc->createElement(U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    qor_pp_assert_that(dynamic_cast<HTMLDivElement*>(div) != nullptr).isTrue();

    Element* section = doc->createElement(U"section");
    qor_pp_assert_that(section != nullptr).isTrue();
    qor_pp_assert_that(dynamic_cast<HTMLElement*>(section) != nullptr).isTrue();
    qor_pp_assert_that(dynamic_cast<HTMLDivElement*>(section) == nullptr).isTrue();

    Element* custom = doc->createElement(U"my-widget");
    qor_pp_assert_that(custom != nullptr).isTrue();
    qor_pp_assert_that(dynamic_cast<HTMLUnknownElement*>(custom) != nullptr).isTrue();
}

qor_pp_test_case(htmlParsedMixedCaseUsesFactory)
{
    auto doc = Document::parse(U"<html><body><DiV class=\"x\"></DiV></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* div = firstElementByTag(body, U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    qor_pp_assert_that(div->nodeName() == U"div").isTrue();
    qor_pp_assert_that(dynamic_cast<HTMLDivElement*>(div) != nullptr).isTrue();
}

qor_pp_test_case(htmlReflectionSpotChecks)
{
    auto doc = Document::parse(
        U"<html><body>"
        U"<label for=\"q\">Q</label>"
        U"<div hidden>box</div>"
        U"<table><tr><td rowspan=\"3\">cell</td></tr></table>"
        U"<input type=\"CHECKBOX\">"
        U"</body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* label = firstElementByTag(body, U"label");
    qor_pp_assert_that(label != nullptr).isTrue();
    if(label != nullptr)
    {
        HTMLLabelElement* labelElement = dynamic_cast<HTMLLabelElement*>(label);
        qor_pp_assert_that(labelElement != nullptr).isTrue();
        if(labelElement != nullptr)
        {
            qor_pp_assert_that(labelElement->htmlFor() == U"q").isTrue();
            labelElement->htmlFor(U"other");
            qor_pp_assert_that(label->getAttribute(U"for").value_or(std::u32string{}) == U"other").isTrue();
        }
    }

    Element* div = firstElementByTag(body, U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div != nullptr)
    {
        HTMLElement* divElement = dynamic_cast<HTMLElement*>(div);
        qor_pp_assert_that(divElement != nullptr).isTrue();
        if(divElement != nullptr)
        {
            qor_pp_assert_that(divElement->className() == U"").isTrue();
            divElement->className(U"wrapped");
            qor_pp_assert_that(div->getAttribute(U"class").value_or(std::u32string{}) == U"wrapped").isTrue();
            qor_pp_assert_that(divElement->hidden()).isTrue();
            divElement->hidden(false);
            qor_pp_assert_that(!divElement->hidden()).isTrue();
            qor_pp_assert_that(!div->hasAttribute(U"hidden")).isTrue();
        }
    }

    Element* td = firstElementByTag(body, U"td");
    qor_pp_assert_that(td != nullptr).isTrue();
    if(td != nullptr)
    {
        HTMLTableCellElement* cell = dynamic_cast<HTMLTableCellElement*>(td);
        qor_pp_assert_that(cell != nullptr).isTrue();
        if(cell != nullptr)
        {
            qor_pp_assert_that(cell->rowSpan() == 3).isTrue();
            cell->rowSpan(2);
            qor_pp_assert_that(td->getAttribute(U"rowspan").value_or(std::u32string{}) == U"2").isTrue();
        }
    }

    Element* input = firstElementByTag(body, U"input");
    qor_pp_assert_that(input != nullptr).isTrue();
    if(input != nullptr)
    {
        HTMLInputElement* inputElement = dynamic_cast<HTMLInputElement*>(input);
        qor_pp_assert_that(inputElement != nullptr).isTrue();
        if(inputElement != nullptr)
        {
            qor_pp_assert_that(inputElement->type() == U"checkbox").isTrue();
            inputElement->type(U"bogus");
            qor_pp_assert_that(inputElement->type() == U"text").isTrue();
        }
    }
}
