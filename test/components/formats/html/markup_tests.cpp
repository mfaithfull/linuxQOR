// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstddef>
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

    bool sameShape(const Node* a, const Node* b);

    bool sameChildren(const Node* a, const Node* b)
    {
        const auto childrenA = a->childNodesSnapshot();
        const auto childrenB = b->childNodesSnapshot();
        if(childrenA.size() != childrenB.size()) return false;
        for(std::size_t i = 0; i < childrenA.size(); ++i)
        {
            if(!sameShape(childrenA[i], childrenB[i])) return false;
        }
        return true;
    }

    bool sameShape(const Node* a, const Node* b)
    {
        if(a == nullptr || b == nullptr) return a == b;
        if(a->nodeType() != b->nodeType()) return false;
        switch(a->nodeType())
        {
        case NodeType::Element:
            {
                const Element* ea = static_cast<const Element*>(a);
                const Element* eb = static_cast<const Element*>(b);
                if(lowerAscii(ea->nodeName()) != lowerAscii(eb->nodeName())) return false;
                NamedNodeMap attrsA = ea->attributes();
                NamedNodeMap attrsB = eb->attributes();
                if(attrsA.length() != attrsB.length()) return false;
                for(std::size_t i = 0; i < attrsA.length(); ++i)
                {
                    if(lowerAscii(attrsA[i].name()) != lowerAscii(attrsB[i].name())) return false;
                    if(attrsA[i].value() != attrsB[i].value()) return false;
                }
                break;
            }
        case NodeType::Text:
        case NodeType::Comment:
            if(a->textContent() != b->textContent()) return false;
            break;
        default:
            break;
        }
        return sameChildren(a, b);
    }
}

qor_pp_test_case(htmlTextContentGet)
{
    auto doc = Document::parse(U"<html><body><p>Hello <b>world</b>!</p><!--c--></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    qor_pp_assert_that(body->textContent() == U"Hello world!").isTrue();
    qor_pp_assert_that(doc->textContent() == U"Hello world!").isTrue();

    Element* p = firstElementByTag(body, U"p");
    qor_pp_assert_that(p != nullptr).isTrue();
    if(p != nullptr) qor_pp_assert_that(p->textContent() == U"Hello world!").isTrue();

    Node* comment = nullptr;
    for(Node* child : body->childNodesSnapshot())
    {
        if(child->nodeType() == NodeType::Comment) comment = child;
    }
    qor_pp_assert_that(comment != nullptr).isTrue();
    if(comment != nullptr) qor_pp_assert_that(comment->textContent() == U"c").isTrue();
}

qor_pp_test_case(htmlTextContentSet)
{
    auto doc = Document::parse(U"<html><body><p>a<b>B</b>c</p></body></html>");
    Element* p = firstElementByTag(bodyOf(doc.get()), U"p");
    qor_pp_assert_that(p != nullptr).isTrue();
    if(p == nullptr) return;

    p->textContent(U"X");
    qor_pp_assert_that(p->childNodes().length() == 1).isTrue();
    qor_pp_assert_that(p->textContent() == U"X").isTrue();
    qor_pp_assert_that(p->childNodes()[0]->nodeType() == NodeType::Text).isTrue();

    p->textContent(U"");
    qor_pp_assert_that(p->childNodes().length() == 0).isTrue();

    bool threw = false;
    try { doc->textContent(U"no"); }
    catch(const qor::Serious&) { threw = true; }
    qor_pp_assert_that(threw).isTrue();
}

qor_pp_test_case(htmlParseFragment)
{
    auto doc = Document::parse(U"<html><body></body></html>");
    DocumentFragment* frag = doc->parseFragment(U"<p>a</p><span>b</span>");
    qor_pp_assert_that(frag != nullptr).isTrue();
    if(frag == nullptr) return;

    qor_pp_assert_that(frag->childNodes().length() == 2).isTrue();
    qor_pp_assert_that(frag->textContent() == U"ab").isTrue();
    qor_pp_assert_that(sameChildren(frag, doc->parseFragment(frag->innerHTML()))).isTrue();

    DocumentFragment* closed = doc->parseFragment(U"<b>oops");
    qor_pp_assert_that(closed != nullptr).isTrue();
    if(closed != nullptr)
    {
        qor_pp_assert_that(closed->childNodes().length() == 1).isTrue();
        qor_pp_assert_that(closed->textContent() == U"oops").isTrue();
    }

    bool threw = false;
    try { doc->parseFragment(U"<b attr=\"oops>"); }
    catch(const qor::Serious&) { threw = true; }
    qor_pp_assert_that(threw).isTrue();
}

qor_pp_test_case(htmlInnerHtmlSet)
{
    auto doc = Document::parse(U"<html><body><div>old</div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    body->innerHTML(U"<ul><li>1</li><li>2</li></ul>");
    qor_pp_assert_that(body->childNodes().length() == 1).isTrue();
    qor_pp_assert_that(doc->getElementsByTagName(U"li").length() == 2).isTrue();
    qor_pp_assert_that(doc->getElementsByTagName(U"div").length() == 0).isTrue();
    qor_pp_assert_that(body->textContent() == U"12").isTrue();

    auto reparsed = Document::parse(doc->serialize());
    qor_pp_assert_that(sameShape(bodyOf(reparsed.get()), body)).isTrue();
}

qor_pp_test_case(htmlInnerHtmlGetRoundTrip)
{
    auto doc = Document::parse(U"<html><body><div class=\"x\"><p>one <em>two</em></p>tail</div></body></html>");
    Element* div = firstElementByTag(bodyOf(doc.get()), U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    DocumentFragment* frag = doc->parseFragment(div->innerHTML());
    qor_pp_assert_that(frag != nullptr).isTrue();
    if(frag == nullptr) return;
    qor_pp_assert_that(sameChildren(div, frag)).isTrue();

    frag->innerHTML(U"<i>z</i>");
    qor_pp_assert_that(frag->childNodes().length() == 1).isTrue();
    qor_pp_assert_that(frag->textContent() == U"z").isTrue();
}

qor_pp_test_case(htmlOuterHtmlRoundTrip)
{
    auto doc = Document::parse(U"<html><body><div id=\"d1\">a<b>1</b></div></body></html>");
    Element* div = firstElementByTag(bodyOf(doc.get()), U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    auto reparsed = Document::parse(div->outerHTML());
    qor_pp_assert_that(reparsed->documentElement() != nullptr).isTrue();
    qor_pp_assert_that(sameShape(div, reparsed->documentElement())).isTrue();
}

qor_pp_test_case(htmlRawTextRoundTrip)
{
    auto doc = Document::parse(U"<html><body><script>if (a < b) { x(); }</script></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* script = firstElementByTag(body, U"script");
    qor_pp_assert_that(script != nullptr).isTrue();
    if(script == nullptr) return;
    qor_pp_assert_that(script->textContent() == U"if (a < b) { x(); }").isTrue();

    DocumentFragment* frag = doc->parseFragment(script->outerHTML());
    qor_pp_assert_that(frag != nullptr).isTrue();
    if(frag != nullptr)
    {
        qor_pp_assert_that(frag->childNodes().length() == 1).isTrue();
        qor_pp_assert_that(sameShape(frag->childNodes()[0], script)).isTrue();
    }

    body->innerHTML(U"<style>a > b { c < d }</style>");
    auto reparsed = Document::parse(doc->serialize());
    Element* style = firstElementByTag(bodyOf(reparsed.get()), U"style");
    qor_pp_assert_that(style != nullptr).isTrue();
    if(style != nullptr) qor_pp_assert_that(style->textContent() == U"a > b { c < d }").isTrue();
}
