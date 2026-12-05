// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/events/eventlistener.md

#include "src/configuration/configuration.h"

#include "src/components/data/formats/html/events/eventlistener.h"

namespace qor { namespace data { namespace html {

    void EventListener::onSlot(Event& event)
    {
        if(event.immediatePropagationStopped()) return;

        const EventPhase phase = event.eventPhase();
        const bool runs = d_capture ? (phase == EventPhase::Capturing || phase == EventPhase::AtTarget)
                                    : (phase == EventPhase::AtTarget || phase == EventPhase::Bubbling);
        if(!runs) return;

        handleEvent(event);
    }

}}} //qor::data::html
