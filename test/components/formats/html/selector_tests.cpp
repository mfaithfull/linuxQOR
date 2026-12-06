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
    std::u32string lowerName(const Node* node)
    {
        std::u32string result = node->nodeName();
        for(char32_t& c : result)
        {
            if(c >= U'A' && c <= U'Z') c += 32;
        }
        return result;
    }
}

qor_pp_test_case(htmlSelectorTagIdClass)
{
    auto doc = Document::parse(U"<html><body><div id=\"main\" class=\"a b\"><p data-x=\"hello world\">1</p><p>2</p><span class=\"b\">3</span></div><div class=\"c\"><em>4</em></div></body></html>");
    qor_pp_assert_that(doc->querySelector(U"p") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"P") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"#main") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"#missing") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U".c") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div.a.b") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div.a.c") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"*") != nullptr).isTrue();
}

qor_pp_test_case(htmlSelectorAttributes)
{
    auto doc = Document::parse(U"<html><body><div id=\"main\" class=\"a b\"><p data-x=\"hello world\">1</p><p>2</p><span class=\"b\">3</span></div><div class=\"c\"><em>4</em></div></body></html>");
    qor_pp_assert_that(doc->querySelector(U"[data-x]") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[data-x=\"hello\"]") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[data-x~=\"hello\"]") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[data-x^=\"hello\"]") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[data-x$=\"world\"]") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[data-x*=\"lo wo\"]") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[data-x~=\"HELLO\" i]") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[data-x~=\"HELLO\"]") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"[id|=\"main\"]") != nullptr).isTrue();
}

qor_pp_test_case(htmlSelectorCombinators)
{
    auto doc = Document::parse(U"<html><body><div id=\"main\" class=\"a b\"><p data-x=\"hello world\">1</p><p>2</p><span class=\"b\">3</span></div><div class=\"c\"><em>4</em></div></body></html>");
    qor_pp_assert_that(doc->querySelector(U"div p") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div > p") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"body > p") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p + span") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p + em") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div ~ div") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div.c em") != nullptr).isTrue();
}

qor_pp_test_case(htmlSelectorStructural)
{
    auto doc = Document::parse(U"<html><body><div id=\"main\" class=\"a b\"><p data-x=\"hello world\">1</p><p>2</p><span class=\"b\">3</span></div><div class=\"c\"><em>4</em></div></body></html>");
    Element* root = doc->querySelector(U":root");
    qor_pp_assert_that(root != nullptr && lowerName(root) == U"html").isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:first-child") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"span:last-child") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"em:only-of-type") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:nth-child(2)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:nth-of-type(2)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:nth-of-type(3)") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:not(.c)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:is(.c, .a)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p::before") == nullptr).isTrue();
}

qor_pp_test_case(htmlSelectorHas)
{
    //D144: :has with descendant and leading-combinator relative selectors.
    auto doc = Document::parse(U"<html><body><div id=\"main\"><p class=\"x\">1</p><p>2</p><span>3</span></div><div class=\"c\"><em>4</em></div></body></html>");
    qor_pp_assert_that(doc->querySelector(U"div:has(p)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:has(> p)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:has(> em)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:has(> span)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:has(> q)") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"body:has(.x)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:has(+ span)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:has(~ span)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:has(+ em)") == nullptr).isTrue();
}

qor_pp_test_case(htmlSelectorNthOf)
{
    //D144: :nth-*(an+b of S) indexes among the siblings matching S.
    auto doc = Document::parse(U"<html><body><div><p class=\"x\" data-n=\"1\">1</p><p data-n=\"2\">2</p><p class=\"x\" data-n=\"3\">3</p></div></body></html>");
    Element* second = doc->querySelector(U"p:nth-child(2 of .x)");
    qor_pp_assert_that(second != nullptr).isTrue();
    if(second != nullptr)
    {
        auto n = second->getAttribute(U"data-n");
        qor_pp_assert_that(n.has_value() && n.value() == U"3").isTrue();
    }
    qor_pp_assert_that(doc->querySelector(U"p:nth-child(1 of .x)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"p:nth-child(3 of .x)") == nullptr).isTrue();
    Element* last = doc->querySelector(U"p:nth-last-child(1 of .x)");
    qor_pp_assert_that(last != nullptr).isTrue();
    if(last != nullptr)
    {
        auto n = last->getAttribute(U"data-n");
        qor_pp_assert_that(n.has_value() && n.value() == U"3").isTrue();
    }
}

qor_pp_test_case(htmlSelectorStatePseudoClasses)
{
    //D144: the state-backed named pseudo-classes map to attributes and
    //element kinds.
    auto doc = Document::parse(U"<html><body><a href=\"x\">l</a><a>n</a>"
        U"<input type=\"checkbox\" checked><input type=\"text\" disabled><input type=\"text\">"
        U"<textarea readonly></textarea><textarea></textarea>"
        U"<select required></select><select><option selected>o</option></select></body></html>");
    qor_pp_assert_that(doc->querySelector(U"a:any-link") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"a:link") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"input:checked") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"option:default") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"input:disabled") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"input:enabled") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"textarea:read-only") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"textarea:read-write") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"select:required") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"select:optional") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:enabled") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:disabled") == nullptr).isTrue();
}

qor_pp_test_case(htmlSelectorNeverMatchAndWhere)
{
    //D144: stateless pseudos parse but never match; :where/:matches match
    //like :is.
    auto doc = Document::parse(U"<html><body><div class=\"c\"><p>1</p></div></body></html>");
    qor_pp_assert_that(doc->querySelector(U"p:hover") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"a:visited") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U":focus") == nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:where(.c, .a)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:matches(.c)") != nullptr).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div:where(.a)") == nullptr).isTrue();
}

qor_pp_test_case(htmlQuerySelectorAllSnapshot)
{
    //A13/B6: querySelectorAll returns a static snapshot; later DOM changes
    //are not reflected (Selectors spec: the list is not live).
    auto doc = Document::parse(U"<html><body><div id=\"main\"><p>1</p><p>2</p></div></body></html>");
    NodeList ps = doc->querySelectorAll(U"p");
    qor_pp_assert_that(ps.length() == 2).isTrue();
    qor_pp_assert_that(ps.item(0) != nullptr && ps.item(2) == nullptr).isTrue();

    Element* div = doc->querySelector(U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;
    div->appendChild(doc->createElement(U"p"));
    qor_pp_assert_that(ps.length() == 2).isTrue();
    qor_pp_assert_that(ps.item(2) == nullptr).isTrue();
}

qor_pp_test_case(htmlElementMatchesAndScopedQuery)
{
    auto doc = Document::parse(U"<html><body><div id=\"main\"><p data-x=\"v\">1</p></div><div class=\"c\"><p>2</p></div></body></html>");
    Element* first = doc->querySelector(U"div#main");
    qor_pp_assert_that(first != nullptr).isTrue();
    if(first == nullptr) return;
    Element* p = first->querySelector(U"p");
    qor_pp_assert_that(p != nullptr).isTrue();
    if(p == nullptr) return;
    qor_pp_assert_that(p->matches(U"div > p[data-x]")).isTrue();
    qor_pp_assert_that(!p->matches(U"span")).isTrue();
    qor_pp_assert_that(first->querySelectorAll(U"p").length() == 1).isTrue();
    qor_pp_assert_that(doc->querySelector(U"div.c p") != nullptr).isTrue();
}

qor_pp_test_case(htmlBadSelectorThrows)
{
    auto doc = Document::parse(U"<html><body><p>1</p></body></html>");
    bool thrown = false;
    try
    {
        doc->querySelector(U"p[");
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}
