// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/media.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/media.h"

namespace qor { namespace data { namespace html {

    HTMLMediaElement::HTMLMediaElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
        : HTMLElement(owner, std::move(element), parent)
    {
    }

    bool HTMLMediaElement::paused() const
    {
        return true;
    }

    void HTMLMediaElement::play()
    {
    }

    void HTMLMediaElement::pause()
    {
    }

    qor_pp_signal_func HTMLMediaElement::load()
    {
        qor_pp_signal(load);
        Event event(U"load", false, false);
        dispatchEvent(event);
    }

}}} //qor::data::html
