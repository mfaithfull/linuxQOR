// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <string>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/html.h"
#include "src/components/data/formats/html/model/documentfragment.h"
#include "src/components/data/formats/html/model/text.h"
#include "src/components/data/formats/html/ranges/range.h"
#include "src/components/data/formats/html/ranges/selection.h"

using namespace qor::data::html;

namespace
{
    Node* firstText(Node* node)
    {
        for(Node* child : node->childNodesSnapshot())
        {
            if(child->nodeType() == NodeType::Text) return child;
            if(child->nodeType() == NodeType::Element)
            {
                if(Node* nested = firstText(child)) return nested;
            }
        }
        return nullptr;
    }
}

qor_pp_test_case(htmlRangeBoundariesAndOrdering)
{
    auto doc = Document::parse(U"<html><body><div><p>one</p><p>two</p></div></body></html>");
    Element* div = doc->querySelector(U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    Range* r = doc->createRange();
    r->selectNodeContents(div);
    qor_pp_assert_that(r->startContainer() == div).isTrue();
    qor_pp_assert_that(r->startOffset() == 0).isTrue();
    qor_pp_assert_that(r->endContainer() == div).isTrue();
    qor_pp_assert_that(r->endOffset() == 2).isTrue();
    qor_pp_assert_that(!r->collapsed()).isTrue();

    r->setEnd(div, 1);
    qor_pp_assert_that(r->endOffset() == 1).isTrue();

    r->setStart(div, 2);
    qor_pp_assert_that(r->collapsed()).isTrue();
    qor_pp_assert_that(r->endOffset() == 2).isTrue();

    Element* p = doc->querySelector(U"p");
    r->selectNode(p);
    qor_pp_assert_that(r->startContainer() == div && r->startOffset() == 0).isTrue();
    qor_pp_assert_that(r->endContainer() == div && r->endOffset() == 1).isTrue();
}

qor_pp_test_case(htmlRangeCrossDocumentThrows)
{
    auto docA = Document::parse(U"<html><body><p>x</p></body></html>");
    auto docB = Document::parse(U"<html><body><p>y</p></body></html>");
    Element* bodyB = docB->querySelector(U"body");
    qor_pp_assert_that(bodyB != nullptr).isTrue();
    if(bodyB == nullptr) return;

    Range* r = docA->createRange();
    bool thrown = false;
    try
    {
        r->setStart(bodyB, 0);
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(htmlRangeQueries)
{
    auto doc = Document::parse(U"<html><body><div><p>abc</p><span>x</span></div></body></html>");
    Element* div = doc->querySelector(U"div");
    Element* p = doc->querySelector(U"p");
    Element* span = doc->querySelector(U"span");
    qor_pp_assert_that(div != nullptr && p != nullptr && span != nullptr).isTrue();
    if(div == nullptr || p == nullptr || span == nullptr) return;

    Range* r = doc->createRange();
    r->setStart(p, 1);
    r->setEnd(span, 1);
    qor_pp_assert_that(r->commonAncestorContainer() == div).isTrue();
    qor_pp_assert_that(r->comparePoint(p, 0) == -1).isTrue();
    qor_pp_assert_that(r->comparePoint(p, 1) == 0).isTrue();
    qor_pp_assert_that(r->comparePoint(span, 1) == 0).isTrue();
    qor_pp_assert_that(r->comparePoint(div, 2) == 1).isTrue();
    qor_pp_assert_that(r->isPointInRange(p, 1)).isTrue();
    qor_pp_assert_that(r->intersectsNode(p)).isTrue();
    qor_pp_assert_that(r->intersectsNode(span)).isTrue();

    Range* other = doc->createRange();
    other->setStart(p, 1);
    other->setEnd(span, 1);
    qor_pp_assert_that(r->compareBoundaryPoints(Range::CompareHow::StartToStart, *other) == 0).isTrue();
    qor_pp_assert_that(r->compareBoundaryPoints(Range::CompareHow::EndToEnd, *other) == 0).isTrue();
}

qor_pp_test_case(htmlRangeExtractContents)
{
    auto doc = Document::parse(U"<html><body><div><p>hello</p><span>mid</span>tail</div></body></html>");
    Element* div = doc->querySelector(U"div");
    Element* p = doc->querySelector(U"p");
    qor_pp_assert_that(div != nullptr && p != nullptr).isTrue();
    if(div == nullptr || p == nullptr) return;

    Node* pText = firstText(p);
    qor_pp_assert_that(pText != nullptr).isTrue();
    if(pText == nullptr) return;

    Range* r = doc->createRange();
    r->setStart(pText, 2);
    r->setEnd(div, 2);
    DocumentFragment* frag = r->extractContents();
    qor_pp_assert_that(frag->innerHTML() == U"llo<span>mid</span>").isTrue();
    qor_pp_assert_that(r->collapsed()).isTrue();
    qor_pp_assert_that(static_cast<Text*>(pText)->data() == U"he").isTrue();

    Node* tail = div->childNodes().item(1);
    div->insertBefore(frag, tail);
    qor_pp_assert_that(div->innerHTML() == U"<p>he</p>llo<span>mid</span>tail").isTrue();
}

qor_pp_test_case(htmlRangeDeleteContents)
{
    auto doc = Document::parse(U"<html><body><div><p>hello</p><span>mid</span>tail</div></body></html>");
    Element* div = doc->querySelector(U"div");
    Element* p = doc->querySelector(U"p");
    qor_pp_assert_that(div != nullptr && p != nullptr).isTrue();
    if(div == nullptr || p == nullptr) return;

    Node* pText = firstText(p);
    Node* tail = div->childNodes().item(2);
    qor_pp_assert_that(pText != nullptr && tail != nullptr).isTrue();
    if(pText == nullptr || tail == nullptr) return;

    Range* r = doc->createRange();
    r->setStart(pText, 2);
    r->setEnd(tail, 2);
    r->deleteContents();
    qor_pp_assert_that(static_cast<Text*>(pText)->data() == U"he").isTrue();
    qor_pp_assert_that(div->innerHTML() == U"<p>he</p>il").isTrue();
}

qor_pp_test_case(htmlRangeCloneContents)
{
    auto doc = Document::parse(U"<html><body><div><p>hello</p><span>mid</span>tail</div></body></html>");
    Element* div = doc->querySelector(U"div");
    Element* p = doc->querySelector(U"p");
    qor_pp_assert_that(div != nullptr && p != nullptr).isTrue();
    if(div == nullptr || p == nullptr) return;

    Range* r = doc->createRange();
    r->setStart(div, 0);
    r->setEnd(div, 2);
    DocumentFragment* frag = r->cloneContents();
    qor_pp_assert_that(frag->innerHTML() == U"<p>hello</p><span>mid</span>").isTrue();
    qor_pp_assert_that(div->innerHTML() == U"<p>hello</p><span>mid</span>tail").isTrue();

    static_cast<Text*>(firstText(p))->data(U"changed");
    qor_pp_assert_that(frag->innerHTML() == U"<p>hello</p><span>mid</span>").isTrue();
}

qor_pp_test_case(htmlRangeInsertNodeSplit)
{
    auto doc = Document::parse(U"<html><body><div><p>hello</p></div></body></html>");
    Element* p = doc->querySelector(U"p");
    qor_pp_assert_that(p != nullptr).isTrue();
    if(p == nullptr) return;

    Node* pText = firstText(p);
    qor_pp_assert_that(pText != nullptr).isTrue();
    if(pText == nullptr) return;

    Range* r = doc->createRange();
    r->setStart(pText, 2);
    r->insertNode(doc->createTextNode(U"XY"));
    qor_pp_assert_that(p->childNodes().length() == 3).isTrue();
    qor_pp_assert_that(p->textContent() == U"heXYllo").isTrue();
}

qor_pp_test_case(htmlRangeSurroundContents)
{
    auto doc = Document::parse(U"<html><body><div><p>hello</p><span>mid</span></div></body></html>");
    Element* p = doc->querySelector(U"p");
    qor_pp_assert_that(p != nullptr).isTrue();
    if(p == nullptr) return;

    Node* pText = firstText(p);
    qor_pp_assert_that(pText != nullptr).isTrue();
    if(pText == nullptr) return;

    Range* r = doc->createRange();
    r->setStart(pText, 1);
    r->setEnd(pText, 4);
    r->surroundContents(doc->createElement(U"b"));
    qor_pp_assert_that(p->innerHTML() == U"h<b>ell</b>o").isTrue();

    Range* r2 = doc->createRange();
    r2->setStart(p, 0);
    r2->setEnd(doc->querySelector(U"span"), 1);
    bool thrown = false;
    try
    {
        r2->surroundContents(doc->createElement(U"i"));
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(htmlSelectionSingleRange)
{
    auto doc = Document::parse(U"<html><body><div><p>hello</p></div></body></html>");
    Element* p = doc->querySelector(U"p");
    qor_pp_assert_that(p != nullptr).isTrue();
    if(p == nullptr) return;

    Selection& sel = doc->getSelection();
    qor_pp_assert_that(sel.rangeCount() == 0).isTrue();
    qor_pp_assert_that(sel.isCollapsed()).isTrue();

    Range* r = doc->createRange();
    r->selectNodeContents(p);
    sel.addRange(r);
    qor_pp_assert_that(sel.rangeCount() == 1).isTrue();
    qor_pp_assert_that(sel.getRangeAt(0) == r).isTrue();
    qor_pp_assert_that(sel.toString() == U"hello").isTrue();
    qor_pp_assert_that(sel.anchorNode() == p && sel.anchorOffset() == 0).isTrue();
    qor_pp_assert_that(sel.focusNode() == p && sel.focusOffset() == 1).isTrue();

    Range* r2 = doc->createRange();
    sel.addRange(r2);
    qor_pp_assert_that(sel.getRangeAt(0) == r2).isTrue();

    sel.removeAllRanges();
    qor_pp_assert_that(sel.rangeCount() == 0).isTrue();
    bool thrown = false;
    try
    {
        sel.getRangeAt(0);
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}
