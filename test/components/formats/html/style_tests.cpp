// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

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

    HTMLElement* firstHTMLElementByTag(Node* node, const std::u32string& tag)
    {
        Element* element = firstElementByTag(node, tag);
        return element == nullptr ? nullptr : dynamic_cast<HTMLElement*>(element);
    }

    HTMLElement* bodyDiv(Document* doc)
    {
        Element* body = firstElementByTag(doc->documentElement(), U"body");
        return firstHTMLElementByTag(body, U"div");
    }
}

qor_pp_test_case(htmlStyleSetGetPriority)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    HTMLElement* div = bodyDiv(doc.get());
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    CSSStyleDeclaration style = div->style();
    style.setProperty(U"color", U"red");
    style.setProperty(U"margin", U"0", U"important");
    qor_pp_assert_that(style.getPropertyValue(U"color") == U"red").isTrue();
    qor_pp_assert_that(style.getPropertyPriority(U"color") == U"").isTrue();
    qor_pp_assert_that(style.getPropertyPriority(U"margin") == U"important").isTrue();
    qor_pp_assert_that(style.length() == 2).isTrue();
    qor_pp_assert_that(style.item(0) == U"color").isTrue();
    qor_pp_assert_that(style.item(1) == U"margin").isTrue();
    qor_pp_assert_that(style.item(2) == U"").isTrue();
    qor_pp_assert_that(style.getPropertyValue(U"missing") == U"").isTrue();
}

qor_pp_test_case(htmlStyleRemoveProperty)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    HTMLElement* div = bodyDiv(doc.get());
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    CSSStyleDeclaration style = div->style();
    style.setProperty(U"color", U"red");
    style.setProperty(U"margin", U"0");
    qor_pp_assert_that(style.removeProperty(U"color") == U"red").isTrue();
    qor_pp_assert_that(style.removeProperty(U"color") == U"").isTrue();
    qor_pp_assert_that(style.length() == 1).isTrue();
    qor_pp_assert_that(style.item(0) == U"margin").isTrue();
    style.removeProperty(U"margin");
    qor_pp_assert_that(!div->hasAttribute(U"style")).isTrue();
}

qor_pp_test_case(htmlStyleCssTextRoundTrip)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    HTMLElement* div = bodyDiv(doc.get());
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    CSSStyleDeclaration style = div->style();
    style.cssText(U"color: red; margin: 0");
    qor_pp_assert_that(style.length() == 2).isTrue();
    qor_pp_assert_that(style.getPropertyValue(U"margin") == U"0").isTrue();
    const std::u32string text = style.cssText();
    qor_pp_assert_that(div->getAttribute(U"style").value_or(std::u32string{}) == text).isTrue();
    style.cssText(text);
    qor_pp_assert_that(style.cssText() == text).isTrue();
    style.cssText(U"");
    qor_pp_assert_that(style.length() == 0).isTrue();
    qor_pp_assert_that(!div->hasAttribute(U"style")).isTrue();
}

qor_pp_test_case(htmlStyleCamelDashedAndFloat)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    HTMLElement* div = bodyDiv(doc.get());
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    CSSStyleDeclaration style = div->style();
    style.setProperty(U"backgroundColor", U"red");
    qor_pp_assert_that(style.getPropertyValue(U"background-color") == U"red").isTrue();
    qor_pp_assert_that(style.getPropertyValue(U"backgroundColor") == U"red").isTrue();
    qor_pp_assert_that(div->getAttribute(U"style").value_or(std::u32string{}).find(U"background-color") != std::u32string::npos).isTrue();
    style.setProperty(U"cssFloat", U"left");
    qor_pp_assert_that(style.getPropertyValue(U"float") == U"left").isTrue();
    qor_pp_assert_that(style.item(1) == U"float").isTrue();
}

qor_pp_test_case(htmlStyleLiveBothDirections)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    HTMLElement* div = bodyDiv(doc.get());
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    CSSStyleDeclaration style = div->style();
    style.setProperty(U"width", U"10px");
    qor_pp_assert_that(div->getAttribute(U"style").value_or(std::u32string{}).find(U"width:10px") != std::u32string::npos).isTrue();

    div->setAttribute(U"style", U"color: blue");
    qor_pp_assert_that(style.length() == 1).isTrue();
    qor_pp_assert_that(style.getPropertyValue(U"color") == U"blue").isTrue();
    qor_pp_assert_that(style.getPropertyValue(U"width") == U"").isTrue();
}

qor_pp_test_case(htmlStyleEmptyValueRemoves)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    HTMLElement* div = bodyDiv(doc.get());
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    CSSStyleDeclaration style = div->style();
    style.setProperty(U"color", U"red");
    style.setProperty(U"color", U"");
    qor_pp_assert_that(style.length() == 0).isTrue();
    qor_pp_assert_that(!div->hasAttribute(U"style")).isTrue();
    style.setProperty(U"missing", U"");
    qor_pp_assert_that(!div->hasAttribute(U"style")).isTrue();
}

qor_pp_test_case(htmlStyleMisuseThrows)
{
    auto doc = Document::parse(U"<html><body><div></div></body></html>");
    HTMLElement* div = bodyDiv(doc.get());
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    CSSStyleDeclaration style = div->style();

    bool thrownEmpty = false;
    try
    {
        style.setProperty(U"", U"x");
    }
    catch(const qor::Serious&)
    {
        thrownEmpty = true;
    }
    qor_pp_assert_that(thrownEmpty).isTrue();

    bool thrownSpace = false;
    try
    {
        style.setProperty(U"a b", U"x");
    }
    catch(const qor::Serious&)
    {
        thrownSpace = true;
    }
    qor_pp_assert_that(thrownSpace).isTrue();

    bool thrownColon = false;
    try
    {
        style.getPropertyValue(U"a:b");
    }
    catch(const qor::Serious&)
    {
        thrownColon = true;
    }
    qor_pp_assert_that(thrownColon).isTrue();

    bool thrownBang = false;
    try
    {
        style.removeProperty(U"a!");
    }
    catch(const qor::Serious&)
    {
        thrownBang = true;
    }
    qor_pp_assert_that(thrownBang).isTrue();
}

qor_pp_test_case(htmlStyleSheetListLengthAndItem)
{
    //D145: live collection over <style> elements in document order.
    auto doc = Document::parse(U"<html><head><style>p { color: red }</style></head>"
        U"<body><div></div><style>q { size: 1 }</style></body></html>");
    StyleSheetList sheets = doc->styleSheets();
    qor_pp_assert_that(sheets.length() == 2).isTrue();

    CSSStyleSheet* first = sheets.item(0);
    qor_pp_assert_that(first != nullptr).isTrue();
    if(first == nullptr) return;
    qor_pp_assert_that(lowerAscii(first->ownerNode()->nodeName()) == U"style").isTrue();
    qor_pp_assert_that(first->cssRules().size() == 1).isTrue();
    qor_pp_assert_that(sheets.item(1)->cssRules().size() == 1).isTrue();
    qor_pp_assert_that(sheets[1] == sheets.item(1)).isTrue();
    qor_pp_assert_that(sheets.item(2) == nullptr).isTrue();

    //identity cache: the same wrapper for the same element.
    qor_pp_assert_that(sheets.item(0) == first).isTrue();
}

qor_pp_test_case(htmlStyleSheetInsertDeleteWriteBack)
{
    auto doc = Document::parse(U"<html><head><style>p { color: red }</style></head><body></body></html>");
    StyleSheetList sheets = doc->styleSheets();
    CSSStyleSheet* sheet = sheets.item(0);
    qor_pp_assert_that(sheet != nullptr).isTrue();
    if(sheet == nullptr) return;

    sheet->insertRule(U"a { x: 1 }", 0);
    qor_pp_assert_that(sheet->cssRules().size() == 2).isTrue();
    const std::u32string afterInsert = sheet->ownerNode()->textContent();
    qor_pp_assert_that(afterInsert.find(U"a") != std::u32string::npos).isTrue();
    qor_pp_assert_that(afterInsert.find(U"p") != std::u32string::npos).isTrue();

    sheet->deleteRule(0);
    qor_pp_assert_that(sheet->cssRules().size() == 1).isTrue();
    const std::u32string afterDelete = sheet->ownerNode()->textContent();
    qor_pp_assert_that(afterDelete.find(U"a") == std::u32string::npos).isTrue();

    bool thrown = false;
    try
    {
        sheet->deleteRule(5);
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(htmlStyleSheetExternalTextEditReparse)
{
    auto doc = Document::parse(U"<html><head><style>p { color: red }</style></head><body></body></html>");
    StyleSheetList sheets = doc->styleSheets();
    CSSStyleSheet* sheet = sheets.item(0);
    qor_pp_assert_that(sheet != nullptr).isTrue();
    if(sheet == nullptr) return;
    qor_pp_assert_that(sheet->cssRules().size() == 1).isTrue();

    sheet->ownerNode()->textContent(U"b { y: 2 } c { z: 3 }");
    qor_pp_assert_that(sheet->cssRules().size() == 2).isTrue();
}
