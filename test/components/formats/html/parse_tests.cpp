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
    const std::u32string kDoc =
        U"<!DOCTYPE html>\n"
        U"<html lang=\"en\">\n"
        U"  <head><title>Hi &amp; bye</title></head>\n"
        U"  <body>\n"
        U"    <div id=\"main\" class=\"a b\"><p>text</p><img src=\"x.png\" alt=\"x\"></div>\n"
        U"    <script>if (1 < 2 && 3 > 2) { }</script>\n"
        U"  </body>\n"
        U"</html>\n";

    Element* firstElementChild(Node* node)
    {
        for(Node* child : node->childNodesSnapshot())
        {
            if(child->nodeType() == NodeType::Element) return static_cast<Element*>(child);
        }
        return nullptr;
    }
}

qor_pp_test_case(htmlParseDocumentShape)
{
    auto doc = Document::parse(kDoc);
    qor_pp_assert_that(doc != nullptr).isTrue();

    Element* root = doc->documentElement();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->nodeName() == U"html").isTrue();
    }

    Node* dt = doc->doctype();
    qor_pp_assert_that(dt != nullptr).isTrue();
    if(dt != nullptr)
    {
        qor_pp_assert_that(dt->nodeType() == NodeType::DocumentType).isTrue();
        qor_pp_assert_that(static_cast<DocumentType*>(dt)->name() == U"html").isTrue();
    }

    qor_pp_assert_that(doc->childNodes().length() >= 2).isTrue();
}

qor_pp_test_case(htmlParseRawTextScript)
{
    auto doc = Document::parse(kDoc);
    Element* root = doc->documentElement();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root == nullptr) return;

    Element* body = nullptr;
    for(Node* child : root->childNodesSnapshot())
    {
        if(child->nodeType() == NodeType::Element && static_cast<Element*>(child)->nodeName() == U"body")
        {
            body = static_cast<Element*>(child);
            break;
        }
    }
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* script = nullptr;
    for(Node* child : body->childNodesSnapshot())
    {
        if(child->nodeType() == NodeType::Element && static_cast<Element*>(child)->nodeName() == U"script")
        {
            script = static_cast<Element*>(child);
            break;
        }
    }
    qor_pp_assert_that(script != nullptr).isTrue();
    if(script == nullptr) return;

    std::u32string text;
    for(Node* child : script->childNodesSnapshot())
    {
        if(child->nodeType() == NodeType::Text)
        {
            const auto value = child->nodeValue();
            if(value.has_value()) text += *value;
        }
    }
    qor_pp_assert_that(text.find(U'<') != std::u32string::npos).isTrue();
    qor_pp_assert_that(text.find(U"&&") != std::u32string::npos).isTrue();
}

qor_pp_test_case(htmlDOMParserMimeType)
{
    DOMParser parser;
    auto doc = parser.parseFromString(kDoc, U"text/html");
    qor_pp_assert_that(doc != nullptr).isTrue();

    bool thrown = false;
    try
    {
        parser.parseFromString(kDoc, U"application/xml");
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(htmlParseMalformedThrows)
{
    bool thrown = false;
    try
    {
        Document::parse(U"<div>hello</nope>");
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(htmlRoundTripShape)
{
    auto doc = Document::parse(kDoc);
    const std::u32string emitted = doc->serialize();

    auto reparsed = Document::parse(emitted);
    qor_pp_assert_that(reparsed != nullptr).isTrue();
    if(reparsed == nullptr) return;

    Element* root = reparsed->documentElement();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->nodeName() == U"html").isTrue();
        const auto lang = root->getAttribute(U"lang");
        qor_pp_assert_that(lang.has_value() && *lang == U"en").isTrue();
    }

    Node* dt = reparsed->doctype();
    qor_pp_assert_that(dt != nullptr).isTrue();
    if(dt != nullptr)
    {
        qor_pp_assert_that(static_cast<DocumentType*>(dt)->name() == U"html").isTrue();
    }
}
