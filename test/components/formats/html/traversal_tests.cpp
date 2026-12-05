// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/html.h"
#include "src/components/data/formats/html/traversal/nodeiterator.h"
#include "src/components/data/formats/html/traversal/treewalker.h"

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

    class TagFilter : public NodeFilter
    {
    public:
        explicit TagFilter(const std::u32string& tag) : d_tag(tag)
        {
        }

        FilterResult accept(Node* node) override
        {
            if(node->nodeType() != NodeType::Element) return FilterResult::Skip;
            return lowerAscii(static_cast<Element*>(node)->nodeName()) == d_tag
                ? FilterResult::Accept : FilterResult::Skip;
        }

    private:
        std::u32string d_tag;
    };

    class TagReject : public NodeFilter
    {
    public:
        explicit TagReject(const std::u32string& tag) : d_tag(tag)
        {
        }

        FilterResult accept(Node* node) override
        {
            if(node->nodeType() != NodeType::Element) return FilterResult::Accept;
            return lowerAscii(static_cast<Element*>(node)->nodeName()) == d_tag
                ? FilterResult::Reject : FilterResult::Accept;
        }

    private:
        std::u32string d_tag;
    };
}

qor_pp_test_case(htmlNodeIteratorDocumentOrder)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p><span>2</span>tail</div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    NodeIterator it(doc.get(), body);
    std::vector<std::u32string> names;
    for(Node* n = it.nextNode(); n != nullptr; n = it.nextNode()) names.push_back(n->nodeName());
    qor_pp_assert_that(names.size() == 7).isTrue();
    if(names.size() != 7) return;
    qor_pp_assert_that(names[0] == U"body").isTrue();
    qor_pp_assert_that(names[1] == U"div").isTrue();
    qor_pp_assert_that(names[2] == U"p").isTrue();
    qor_pp_assert_that(names[3] == U"#text").isTrue();
    qor_pp_assert_that(names[4] == U"span").isTrue();
    qor_pp_assert_that(names[6] == U"#text").isTrue();

    Node* prev = it.previousNode();
    qor_pp_assert_that(prev != nullptr && prev->nodeName() == U"#text").isTrue();
    prev = it.previousNode();
    qor_pp_assert_that(prev != nullptr && prev->nodeName() == U"#text").isTrue();
    prev = it.previousNode();
    qor_pp_assert_that(prev != nullptr && prev->nodeName() == U"span").isTrue();
}

qor_pp_test_case(htmlNodeIteratorElementMask)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p><span>2</span>tail</div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    NodeIterator it(doc.get(), body, nodeFilterShow(NodeType::Element));
    std::size_t count = 0;
    for(Node* n = it.nextNode(); n != nullptr; n = it.nextNode()) ++count;
    qor_pp_assert_that(count == 4).isTrue();
}

qor_pp_test_case(htmlNodeIteratorFilter)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p><span>2</span>tail</div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    TagFilter pFilter(U"p");
    NodeIterator it(doc.get(), body, nodeFilterShowAll(), &pFilter);
    Node* n = it.nextNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"p").isTrue();
    qor_pp_assert_that(it.nextNode() == nullptr).isTrue();
}

qor_pp_test_case(htmlTreeWalkerMoves)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p><span>2</span>tail</div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    TreeWalker walker(doc.get(), body);
    qor_pp_assert_that(walker.currentNode() == body).isTrue();

    Node* div = walker.firstChild();
    qor_pp_assert_that(div != nullptr && div->nodeName() == U"div").isTrue();
    walker.currentNode(div);
    Node* p = walker.firstChild();
    qor_pp_assert_that(p != nullptr && p->nodeName() == U"p").isTrue();
    walker.currentNode(p);
    Node* span = walker.nextSibling();
    qor_pp_assert_that(span != nullptr && span->nodeName() == U"span").isTrue();
    walker.currentNode(span);
    qor_pp_assert_that(walker.previousSibling() == p).isTrue();
    qor_pp_assert_that(walker.parentNode() == div).isTrue();
    walker.currentNode(div);
    Node* tail = walker.lastChild();
    qor_pp_assert_that(tail != nullptr && tail->nodeName() == U"#text").isTrue();
}

qor_pp_test_case(htmlTreeWalkerNextPreviousOrder)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p><span>2</span>tail</div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    TreeWalker walker(doc.get(), body);
    walker.currentNode(body);
    Node* n = walker.nextNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"div").isTrue();
    walker.currentNode(n);
    n = walker.nextNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"p").isTrue();
    walker.currentNode(n);
    n = walker.nextNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"#text").isTrue();
    walker.currentNode(n);
    n = walker.nextNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"span").isTrue();
    walker.currentNode(n);
    n = walker.nextNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"#text").isTrue();
    walker.currentNode(n);
    n = walker.nextNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"#text").isTrue();
    walker.currentNode(n);
    qor_pp_assert_that(walker.nextNode() == nullptr).isTrue();

    n = walker.previousNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"#text").isTrue();
    walker.currentNode(n);
    n = walker.previousNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"span").isTrue();
    walker.currentNode(n);
    n = walker.previousNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"#text").isTrue();
    walker.currentNode(n);
    n = walker.previousNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"p").isTrue();
    walker.currentNode(n);
    n = walker.previousNode();
    qor_pp_assert_that(n != nullptr && n->nodeName() == U"div").isTrue();
    walker.currentNode(n);
    n = walker.previousNode();
    qor_pp_assert_that(n == body).isTrue();
    walker.currentNode(body);
    qor_pp_assert_that(walker.previousNode() == nullptr).isTrue();
}

qor_pp_test_case(htmlTreeWalkerRejectPrunesSubtree)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p></div><!--after--></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    TagReject divReject(U"div");
    TreeWalker walker(doc.get(), body, nodeFilterShowAll(), &divReject);
    Node* first = walker.firstChild();
    qor_pp_assert_that(first != nullptr && first->nodeType() == NodeType::Comment).isTrue();
    walker.currentNode(first);
    qor_pp_assert_that(walker.nextNode() == nullptr).isTrue();
}

qor_pp_test_case(htmlTreeWalkerCurrentNodeMisuseThrows)
{
    auto doc = Document::parse(U"<html><body><div><p>1</p></div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    TreeWalker walker(doc.get(), body);
    bool thrownOutside = false;
    try
    {
        walker.currentNode(doc->documentElement());
    }
    catch(const qor::Serious&)
    {
        thrownOutside = true;
    }
    qor_pp_assert_that(thrownOutside).isTrue();

    TagFilter pFilter(U"p");
    TreeWalker filtered(doc.get(), body, nodeFilterShowAll(), &pFilter);
    bool thrownRejected = false;
    try
    {
        filtered.currentNode(body);
    }
    catch(const qor::Serious&)
    {
        thrownRejected = true;
    }
    qor_pp_assert_that(thrownRejected).isTrue();
}
