// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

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

qor_pp_test_case(htmlNodeListLiveView)
{
    auto doc = Document::parse(U"<html><body><a>1</a></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    NodeList kids = body->childNodes();
    qor_pp_assert_that(kids.length() == 1).isTrue();

    Element* b = doc->createElement(U"b");
    body->appendChild(b);
    qor_pp_assert_that(kids.length() == 2).isTrue();
    qor_pp_assert_that(kids[1] == b).isTrue();

    body->removeChild(b);
    qor_pp_assert_that(kids.length() == 1).isTrue();
    qor_pp_assert_that(kids.item(1) == nullptr).isTrue();
    qor_pp_assert_that(kids[0] != nullptr).isTrue();
}

qor_pp_test_case(htmlGetElementsByTagNameLive)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    HTMLCollection ps = doc->getElementsByTagName(U"p");
    qor_pp_assert_that(ps.length() == 1).isTrue();

    Element* div = doc->getElementsByTagName(U"div").item(0);
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    div->appendChild(doc->createElement(U"P"));
    qor_pp_assert_that(ps.length() == 2).isTrue();
    qor_pp_assert_that(ps.item(1) != nullptr).isTrue();

    qor_pp_assert_that(doc->getElementsByTagName(U"*").length() == 5).isTrue();
    qor_pp_assert_that(div->getElementsByTagName(U"div").length() == 0).isTrue();
}

qor_pp_test_case(htmlGetElementsByClassName)
{
    auto doc = Document::parse(U"<html><body><div class=\"a b\"><span class=\"b\">x</span></div></body></html>");
    qor_pp_assert_that(doc->getElementsByClassName(U"b").length() == 2).isTrue();
    qor_pp_assert_that(doc->getElementsByClassName(U"a").length() == 1).isTrue();
    qor_pp_assert_that(doc->getElementsByClassName(U"c").length() == 0).isTrue();
    qor_pp_assert_that(doc->getElementsByClassName(U"c").item(0) == nullptr).isTrue();
}

qor_pp_test_case(htmlNamedNodeMapLive)
{
    auto doc = Document::parse(U"<html><body><input name=\"q\"></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;
    Element* input = firstElementByTag(body, U"input");
    qor_pp_assert_that(input != nullptr).isTrue();
    if(input == nullptr) return;

    NamedNodeMap attrs = input->attributes();
    qor_pp_assert_that(attrs.length() == 1).isTrue();

    input->setAttribute(U"value", U"x");
    qor_pp_assert_that(attrs.length() == 2).isTrue();

    const auto found = attrs.getNamedItem(U"NAME");
    qor_pp_assert_that(found.has_value() && found->value() == U"q").isTrue();
    qor_pp_assert_that(!attrs.getNamedItem(U"missing").has_value()).isTrue();

    Attr miss = attrs[5];
    qor_pp_assert_that(miss.ownerElement() == nullptr).isTrue();

    input->removeAttribute(U"name");
    qor_pp_assert_that(attrs.length() == 1).isTrue();
}

qor_pp_test_case(htmlClassListRoundTrip)
{
    auto doc = Document::parse(U"<html><body><div class=\"a b\"></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;
    Element* div = firstElementByTag(body, U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;
    HTMLElement* divElement = dynamic_cast<HTMLElement*>(div);
    qor_pp_assert_that(divElement != nullptr).isTrue();
    if(divElement == nullptr) return;

    DOMTokenList classes = divElement->classList();
    qor_pp_assert_that(classes.length() == 2).isTrue();
    qor_pp_assert_that(classes.item(0) == U"a").isTrue();
    qor_pp_assert_that(classes.contains(U"b")).isTrue();
    qor_pp_assert_that(!classes.contains(U"c")).isTrue();

    classes.add(U"c");
    qor_pp_assert_that(divElement->className() == U"a b c").isTrue();
    classes.add(U"c");
    qor_pp_assert_that(divElement->className() == U"a b c").isTrue();

    classes.remove(U"a");
    qor_pp_assert_that(divElement->className() == U"b c").isTrue();

    qor_pp_assert_that(classes.toggle(U"d")).isTrue();
    qor_pp_assert_that(divElement->className() == U"b c d").isTrue();
    qor_pp_assert_that(!classes.toggle(U"d")).isTrue();
    qor_pp_assert_that(divElement->className() == U"b c").isTrue();

    qor_pp_assert_that(classes.toggle(U"e", true)).isTrue();
    qor_pp_assert_that(classes.toggle(U"e", true)).isTrue();
    qor_pp_assert_that(divElement->className() == U"b c e").isTrue();
    qor_pp_assert_that(!classes.toggle(U"e", false)).isTrue();
    qor_pp_assert_that(divElement->className() == U"b c").isTrue();

    qor_pp_assert_that(classes.replace(U"b", U"z")).isTrue();
    qor_pp_assert_that(!classes.replace(U"b", U"y")).isTrue();
    qor_pp_assert_that(classes.contains(U"z")).isTrue();
    qor_pp_assert_that(!classes.contains(U"b")).isTrue();
    qor_pp_assert_that(divElement->className() == U"z c").isTrue();
}

qor_pp_test_case(htmlClassListMisuseThrows)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;
    Element* div = firstElementByTag(body, U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;
    HTMLElement* divElement = dynamic_cast<HTMLElement*>(div);
    qor_pp_assert_that(divElement != nullptr).isTrue();
    if(divElement == nullptr) return;

    DOMTokenList classes = divElement->classList();

    bool thrownEmpty = false;
    try
    {
        classes.add(U"");
    }
    catch(const qor::Serious&)
    {
        thrownEmpty = true;
    }
    qor_pp_assert_that(thrownEmpty).isTrue();

    bool thrownSpace = false;
    try
    {
        classes.contains(U"a b");
    }
    catch(const qor::Serious&)
    {
        thrownSpace = true;
    }
    qor_pp_assert_that(thrownSpace).isTrue();
}

qor_pp_test_case(htmlDatasetCamelKebabMapping)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;
    Element* div = firstElementByTag(body, U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;
    HTMLElement* divElement = dynamic_cast<HTMLElement*>(div);
    qor_pp_assert_that(divElement != nullptr).isTrue();
    if(divElement == nullptr) return;

    DOMStringMap data = divElement->dataset();
    data.set(U"fooBar", U"1");
    qor_pp_assert_that(div->getAttribute(U"data-foo-bar").value_or(std::u32string{}) == U"1").isTrue();
    qor_pp_assert_that(data.get(U"fooBar").value_or(std::u32string{}) == U"1").isTrue();
    qor_pp_assert_that(data.has(U"fooBar")).isTrue();

    data.set(U"_private", U"p");
    qor_pp_assert_that(div->getAttribute(U"data-_private").value_or(std::u32string{}) == U"p").isTrue();

    data.remove(U"fooBar");
    qor_pp_assert_that(!data.has(U"fooBar")).isTrue();
    qor_pp_assert_that(!data.get(U"fooBar").has_value()).isTrue();
}

qor_pp_test_case(htmlDatasetInvalidNameThrows)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;
    Element* div = firstElementByTag(body, U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;
    HTMLElement* divElement = dynamic_cast<HTMLElement*>(div);
    qor_pp_assert_that(divElement != nullptr).isTrue();
    if(divElement == nullptr) return;

    DOMStringMap data = divElement->dataset();

    bool thrown = false;
    try
    {
        data.set(U"", U"x");
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}
