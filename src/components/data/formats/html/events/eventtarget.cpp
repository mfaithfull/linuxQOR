// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/events/eventtarget.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/events/eventtarget.h"

namespace qor { namespace data { namespace html {

    EventSignal* EventTarget::signalFor(const std::u32string& type)
    {
        auto it = d_signals.find(type);
        if(it != d_signals.end()) return it->second.get();
        auto holder = std::make_unique<EventSignal>();
        EventSignal* raw = holder.get();
        d_signals.emplace(type, std::move(holder));
        return raw;
    }

    EventSignal* EventTarget::findSignal(const std::u32string& type) const
    {
        auto it = d_signals.find(type);
        return it == d_signals.end() ? nullptr : it->second.get();
    }

    void EventTarget::RegistrationSlot::onSlot(Event& event)
    {
        if(event.immediatePropagationStopped()) return;

        const EventPhase phase = event.eventPhase();
        const bool runs = d_capture ? (phase == EventPhase::Capturing || phase == EventPhase::AtTarget)
                                    : (phase == EventPhase::AtTarget || phase == EventPhase::Bubbling);
        if(!runs) return;

        d_listener->handleEvent(event);
    }

    void EventTarget::addEventListener(const std::u32string& type, EventListener* listener, bool capture)
    {
        if(listener == nullptr) throw Serious("html DOM: addEventListener requires a listener");
        if(type.empty()) throw Serious("html DOM: addEventListener requires an event type");

        for(const Registration& registration : d_registrations)
        {
            if(registration.listener == listener && registration.type == type && registration.capture == capture)
            {
                return;
            }
        }

        auto slot = std::make_unique<RegistrationSlot>(listener, capture);
        RegistrationSlot* slotRaw = slot.get();
        EventSignal* holder = signalFor(type);
        qor::connect(*holder, &EventSignal::fire, *slotRaw, &RegistrationSlot::onSlot);
        d_registrations.push_back(Registration{ listener, type, capture, std::move(slot) });
    }

    void EventTarget::removeEventListener(const std::u32string& type, EventListener* listener, bool capture)
    {
        if(listener == nullptr) return;

        for(auto it = d_registrations.begin(); it != d_registrations.end(); ++it)
        {
            if(it->listener == listener && it->type == type && it->capture == capture)
            {
                if(EventSignal* holder = findSignal(type))
                {
                    qor::disconnect(*holder, &EventSignal::fire, *it->slot, &RegistrationSlot::onSlot);
                }
                d_registrations.erase(it);
                return;
            }
        }
    }

    bool EventTarget::dispatchEvent(Event& event)
    {
        event.setTarget(this);
        event.setCurrentTarget(this);
        event.setPhase(EventPhase::AtTarget);

        if(EventSignal* holder = findSignal(event.type()))
        {
            qor::activate(*holder, &EventSignal::fire, event);
        }

        return !event.defaultPrevented();
    }

}}} //qor::data::html
