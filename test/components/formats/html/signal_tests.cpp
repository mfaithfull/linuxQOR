// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/framework/event/signals/signal.h"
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

    class SignalProbe : public qor::SlotBase
    {
    public:
        int clicks = 0;
        int focuses = 0;
        int blurs = 0;
        int inputs = 0;
        int changes = 0;
        int loads = 0;
        qor::SignalBase* lastSender = nullptr;

        void onClick()
        {
            ++clicks;
            lastSender = sender();
        }

        void onFocus()
        {
            ++focuses;
            lastSender = sender();
        }

        void onBlur()
        {
            ++blurs;
            lastSender = sender();
        }

        void onInput()
        {
            ++inputs;
            lastSender = sender();
        }

        void onChange()
        {
            ++changes;
            lastSender = sender();
        }

        void onLoad()
        {
            ++loads;
            lastSender = sender();
        }
    };
}

qor_pp_test_case(htmlHTMLElementSignalsFire)
{
    auto doc = Document::parse(U"<html><body><div id=\"main\">x</div></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    HTMLElement* div = dynamic_cast<HTMLElement*>(firstElementByTag(body, U"div"));
    qor_pp_assert_that(div != nullptr).isTrue();
    if(div == nullptr) return;

    SignalProbe probe;
    qor::connect(*div, &HTMLElement::click, probe, &SignalProbe::onClick);
    qor::connect(*div, &HTMLElement::focus, probe, &SignalProbe::onFocus);
    qor::connect(*div, &HTMLElement::blur, probe, &SignalProbe::onBlur);

    div->click();
    div->focus();
    div->blur();

    qor_pp_assert_that(probe.clicks == 1).isTrue();
    qor_pp_assert_that(probe.focuses == 1).isTrue();
    qor_pp_assert_that(probe.blurs == 1).isTrue();
    qor_pp_assert_that(probe.lastSender == static_cast<qor::SignalBase*>(div)).isTrue();
}

qor_pp_test_case(htmlFormControlSignalsFire)
{
    auto doc = Document::parse(U"<html><body><input name=\"q\" value=\"x\"></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    HTMLInputElement* input = dynamic_cast<HTMLInputElement*>(firstElementByTag(body, U"input"));
    qor_pp_assert_that(input != nullptr).isTrue();
    if(input == nullptr) return;

    SignalProbe probe;
    qor::connect(*input, &HTMLInputElement::input, probe, &SignalProbe::onInput);
    qor::connect(*input, &HTMLInputElement::change, probe, &SignalProbe::onChange);

    input->input();
    input->change();

    qor_pp_assert_that(probe.inputs == 1).isTrue();
    qor_pp_assert_that(probe.changes == 1).isTrue();
    qor_pp_assert_that(probe.lastSender == static_cast<qor::SignalBase*>(input)).isTrue();
}

qor_pp_test_case(htmlLoadableElementSignalFires)
{
    auto doc = Document::parse(U"<html><body><img src=\"x.png\" alt=\"x\"></body></html>");
    Element* body = bodyOf(doc.get());
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;

    HTMLImageElement* img = dynamic_cast<HTMLImageElement*>(firstElementByTag(body, U"img"));
    qor_pp_assert_that(img != nullptr).isTrue();
    if(img == nullptr) return;

    SignalProbe probe;
    qor::connect(*img, &HTMLImageElement::load, probe, &SignalProbe::onLoad);

    img->load();

    qor_pp_assert_that(probe.loads == 1).isTrue();
    qor_pp_assert_that(probe.lastSender == static_cast<qor::SignalBase*>(img)).isTrue();
}
