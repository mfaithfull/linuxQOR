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
    Element* bodyOf(Document* doc)
    {
        Element* root = doc->documentElement();
        if(root == nullptr) return nullptr;
        for(Node* child : root->childNodes())
        {
            if(child->nodeType() == NodeType::Element && static_cast<Element*>(child)->nodeName() == U"body")
            {
                return static_cast<Element*>(child);
            }
        }
        return nullptr;
    }
}

qor_pp_test_case(htmlCreateAndAppend)
{
    auto doc = Document::parse(U"<html><body></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* div = doc->createElement(U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    Text* text = doc->createTextNode(U"hello");
    div->appendChild(text);
    body->appendChild(div);

    qor_pp_assert_that(div->parentNode() == body).isTrue();
    qor_pp_assert_that(div->parentElement() == body).isTrue();
    qor_pp_assert_that(body->childNodes().size() == 1).isTrue();
    qor_pp_assert_that(div->childNodes().size() == 1).isTrue();
}

qor_pp_test_case(htmlWrapperIdentity)
{
    auto doc = Document::parse(U"<html><body><p>x</p></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Node* first = body->childNodes().front();
    Node* again = body->childNodes().front();
    qor_pp_assert_that(first == again).isTrue();
}

qor_pp_test_case(htmlInsertRemoveReplace)
{
    auto doc = Document::parse(U"<html><body><a>1</a><c>3</c></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Element* b = doc->createElement(U"b");
    body->insertBefore(b, nullptr);
    qor_pp_assert_that(body->childNodes().size() == 3).isTrue();

    Node* removed = body->removeChild(b);
    qor_pp_assert_that(removed == b).isTrue();
    qor_pp_assert_that(b->parentNode() == nullptr).isTrue();
    qor_pp_assert_that(body->childNodes().size() == 2).isTrue();

    Element* d = doc->createElement(U"d");
    Node* c = body->childNodes().back();
    Node* replaced = body->replaceChild(d, c);
    qor_pp_assert_that(replaced == c).isTrue();
    qor_pp_assert_that(body->childNodes().back() == d).isTrue();
}

qor_pp_test_case(htmlSiblingNavigation)
{
    auto doc = Document::parse(U"<html><body><a>1</a><b>2</b><c>3</c></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    auto kids = body->childNodes();
    qor_pp_assert_that(kids.size() == 3).isTrue();
    if(kids.size() != 3) return;
    qor_pp_assert_that(kids[1]->previousSibling() == kids[0]).isTrue();
    qor_pp_assert_that(kids[1]->nextSibling() == kids[2]).isTrue();
    qor_pp_assert_that(kids[0]->previousSibling() == nullptr).isTrue();
    qor_pp_assert_that(kids[2]->nextSibling() == nullptr).isTrue();
}

qor_pp_test_case(htmlCloneIndependence)
{
    auto doc = Document::parse(U"<html><body><div><p>x</p></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;
    Element* div = static_cast<Element*>(body->childNodes().front());

    Node* shallow = div->cloneNode(false);
    qor_pp_assert_that(shallow != nullptr).isTrue();
    if(shallow != nullptr)
    {
        qor_pp_assert_that(shallow->childNodes().empty()).isTrue();
    }

    Node* deep = div->cloneNode(true);
    qor_pp_assert_that(deep != nullptr).isTrue();
    if(deep != nullptr)
    {
        qor_pp_assert_that(deep->childNodes().size() == 1).isTrue();
        qor_pp_assert_that(deep != div).isTrue();
    }
}

qor_pp_test_case(htmlFragmentSplice)
{
    auto doc = Document::parse(U"<html><body></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    DocumentFragment* frag = doc->createDocumentFragment();
    frag->appendChild(doc->createElement(U"p"));
    frag->appendChild(doc->createElement(U"span"));
    body->appendChild(frag);

    qor_pp_assert_that(body->childNodes().size() == 2).isTrue();
    qor_pp_assert_that(frag->childNodes().empty()).isTrue();
}

qor_pp_test_case(htmlDetachedReattach)
{
    auto doc = Document::parse(U"<html><body><div><p>x</p></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    Node* first = body->childNodes().front();
    Element* div = static_cast<Element*>(body->removeChild(first));
    qor_pp_assert_that(div->parentNode() == nullptr).isTrue();
    qor_pp_assert_that(div->childNodes().size() == 1).isTrue();

    body->appendChild(div);
    qor_pp_assert_that(div->parentNode() == body).isTrue();
    qor_pp_assert_that(div->childNodes().size() == 1).isTrue();
}

qor_pp_test_case(htmlCrossDocumentAppendThrows)
{
    auto docA = Document::parse(U"<html><body><p>x</p></body></html>");
    auto docB = Document::parse(U"<html><body></body></html>");
    Element* bodyA = bodyOf(docA.get());
    Element* bodyB = bodyOf(docB.get());
    qor_pp_assert_that(bodyA != nullptr && bodyB != nullptr).isTrue();
    if(bodyA == nullptr || bodyB == nullptr) return;

    Node* p = bodyA->childNodes().front();

    bool thrown = false;
    try
    {
        bodyB->appendChild(p);
    }
    catch(const qor::Serious&)
    {
        thrown = true;
    }
    qor_pp_assert_that(thrown).isTrue();
}
