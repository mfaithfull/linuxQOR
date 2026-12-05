// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/framework/event/signals/signal.h"
#include "src/components/data/formats/html/html.h"
#include "src/components/data/formats/html/events/event.h"
#include "src/components/data/formats/html/events/eventlistener.h"

using namespace qor::data::html;

namespace
{
    class Probe : public EventListener
    {
    public:
        Probe(std::vector<std::u32string>& log, const std::u32string& label)
            : d_log(log), d_label(label)
        {
        }

        void handleEvent(Event& event) override
        {
            d_log.push_back(d_label + U":" + event.type() + U":" +
                std::u32string(event.currentTarget() != nullptr ?
                    static_cast<Node*>(event.currentTarget())->nodeName() : U""));
            if(d_stopImmediate) event.stopImmediatePropagation();
            if(d_stop) event.stopPropagation();
            if(d_prevent) event.preventDefault();
        }

        bool d_stop = false;
        bool d_stopImmediate = false;
        bool d_prevent = false;

    private:
        std::vector<std::u32string>& d_log;
        std::u32string d_label;
    };

    Element* firstElementByTag(Node* node, const std::u32string& tag)
    {
        if(node == nullptr) return nullptr;
        for(Node* child : node->childNodesSnapshot())
        {
            if(child->nodeType() == NodeType::Element)
            {
                Element* element = static_cast<Element*>(child);
                if(element->nodeName() == tag) return element;
                if(Element* nested = firstElementByTag(child, tag)) return nested;
            }
        }
        return nullptr;
    }
}

qor_pp_test_case(htmlEventCaptureAtTargetBubbleOrder)
{
    auto doc = Document::parse(U"<html><body><div><span>x</span></div></body></html>");
    Element* div = doc->querySelector(U"div");
    Element* span = doc->querySelector(U"span");
    qor_pp_assert_that(div != nullptr && span != nullptr).isTrue();
    if(div == nullptr || span == nullptr) return;

    std::vector<std::u32string> log;
    Probe divCapture(log, U"cap");
    Probe divBubble(log, U"bub");
    Probe spanAt(log, U"at");

    div->addEventListener(U"test", &divCapture, true);
    div->addEventListener(U"test", &divBubble, false);
    span->addEventListener(U"test", &spanAt, false);

    Event event(U"test", true, false);
    bool handled = span->dispatchEvent(event);

    qor_pp_assert_that(handled).isTrue();
    qor_pp_assert_that(log.size() == 3).isTrue();
    if(log.size() != 3) return;
    qor_pp_assert_that(log[0] == U"cap:test:div").isTrue();
    qor_pp_assert_that(log[1] == U"at:test:span").isTrue();
    qor_pp_assert_that(log[2] == U"bub:test:div").isTrue();
}

qor_pp_test_case(htmlEventStopPropagation)
{
    auto doc = Document::parse(U"<html><body><div><span>x</span></div></body></html>");
    Element* body = doc->querySelector(U"body");
    Element* span = doc->querySelector(U"span");
    qor_pp_assert_that(body != nullptr && span != nullptr).isTrue();
    if(body == nullptr || span == nullptr) return;

    std::vector<std::u32string> log;
    Probe bodyCapture(log, U"cap");
    bodyCapture.d_stop = true;
    Probe spanAt(log, U"at");

    body->addEventListener(U"test", &bodyCapture, true);
    span->addEventListener(U"test", &spanAt, false);

    Event event(U"test", true, false);
    span->dispatchEvent(event);

    qor_pp_assert_that(log.size() == 1).isTrue();
    if(log.size() != 1) return;
    qor_pp_assert_that(log[0] == U"cap:test:body").isTrue();
}

qor_pp_test_case(htmlEventStopImmediatePropagation)
{
    auto doc = Document::parse(U"<html><body><div>x</div></body></html>");
    Element* div = doc->querySelector(U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    std::vector<std::u32string> log;
    Probe first(log, U"one");
    first.d_stopImmediate = true;
    Probe second(log, U"two");

    div->addEventListener(U"test", &first, false);
    div->addEventListener(U"test", &second, false);

    Event event(U"test", true, false);
    div->dispatchEvent(event);

    qor_pp_assert_that(log.size() == 1).isTrue();
    if(log.size() != 1) return;
    qor_pp_assert_that(log[0] == U"one:test:div").isTrue();
}

qor_pp_test_case(htmlEventPreventDefault)
{
    auto doc = Document::parse(U"<html><body><div>x</div></body></html>");
    Element* div = doc->querySelector(U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    std::vector<std::u32string> log;
    Probe preventer(log, U"p");
    preventer.d_prevent = true;
    div->addEventListener(U"test", &preventer, false);

    Event cancelable(U"test", false, true);
    qor_pp_assert_that(div->dispatchEvent(cancelable) == false).isTrue();
    qor_pp_assert_that(cancelable.defaultPrevented()).isTrue();

    Event notCancelable(U"test", false, false);
    notCancelable.preventDefault();
    qor_pp_assert_that(notCancelable.defaultPrevented() == false).isTrue();
}

qor_pp_test_case(htmlEventRemoveAndDedup)
{
    auto doc = Document::parse(U"<html><body><div>x</div></body></html>");
    Element* div = doc->querySelector(U"div");
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    std::vector<std::u32string> log;
    Probe probe(log, U"one");

    div->addEventListener(U"test", &probe, false);
    div->addEventListener(U"test", &probe, false);

    Event first(U"test", false, false);
    div->dispatchEvent(first);
    qor_pp_assert_that(log.size() == 1).isTrue();

    div->removeEventListener(U"test", &probe, false);
    Event second(U"test", false, false);
    div->dispatchEvent(second);
    qor_pp_assert_that(log.size() == 1).isTrue();

    div->removeEventListener(U"other", &probe, false);
}

qor_pp_test_case(htmlNamedMemberRunsDispatch)
{
    auto doc = Document::parse(U"<html><body><div id=\"main\">x</div></body></html>");
    HTMLElement* div = dynamic_cast<HTMLElement*>(doc->querySelector(U"div"));
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    struct DirectProbe : public qor::SlotBase
    {
        int clicks = 0;
        void onClick() { ++clicks; }
    };

    DirectProbe direct;
    qor::connect(*div, &HTMLElement::click, direct, &DirectProbe::onClick);

    std::vector<std::u32string> log;
    Probe listener(log, U"lis");
    div->addEventListener(U"click", &listener, false);

    div->click();

    qor_pp_assert_that(direct.clicks == 1).isTrue();
    qor_pp_assert_that(log.size() == 1).isTrue();
    if(log.size() != 1) return;
    qor_pp_assert_that(log[0] == U"lis:click:div").isTrue();
}
